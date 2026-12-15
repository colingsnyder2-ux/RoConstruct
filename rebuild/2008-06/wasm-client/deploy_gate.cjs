// Banland deploy gate: headless end-to-end checks against a served site (live or a candidate). Read-only; spawns nothing.
// Complements t5/deploy_safe.py (load health per engine): this one adds the 2-client multiplayer join + movement
// replication check and physics/network mode coverage.
//   node deploy_gate.cjs [base=https://banland.dev] [--mp ws://127.0.0.1:19501/mp] [--physmode N] [--netmode N]
//                        [--engine webgl|webgpu] [--fps-min 5] [--skip-solo] [--skip-mp]
// --mp: relay WebSocket the clients join (default: the site's own ?mp=1 = <base>/mp/8796/mp). /players is read from the
// same server. Exit 0 only when every check passes.
'use strict';
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const argv = process.argv.slice(2);
const opt = (k, d) => { const i = argv.indexOf('--' + k); return i >= 0 ? argv[i + 1] : d; };
const VALUED = ['--mp', '--physmode', '--netmode', '--engine', '--fps-min'];
const BASE = (argv.find((a, i) => !a.startsWith('--') && !VALUED.includes(argv[i - 1])) || 'https://banland.dev').replace(/\/$/, '');
const MP = opt('mp', '');
const PLAYERS = MP ? MP.replace(/^ws/, 'http').split('?')[0].replace(/\/mp$/, '') + '/players' : BASE + '/mp/8796/players';
const PHYS = opt('physmode', null), NET = opt('netmode', null), ENGINE = opt('engine', null), FPS_MIN = +opt('fps-min', 5);
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const t00 = Date.now();
const results = [];
const check = (name, ok, info) => { results.push(ok); console.log(`${ok ? 'PASS' : 'FAIL'} ${name}${info ? ' - ' + info : ''} [${Math.round((Date.now() - t00) / 1000)}s]`); return ok; };
const FATAL = /\b(Aborted|RuntimeError|memory access out of bounds|unreachable)\b/;

// One browser process per client, background throttling off: each client's game loop runs like a foreground tab.
const launch = () => chromium.launch({ executablePath: process.env.EDGE_PATH || 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', headless: true,
  args: ['--enable-unsafe-webgpu', '--enable-features=Vulkan', '--disable-features=LocalNetworkAccessChecks,PrivateNetworkAccessChecks',
    '--disable-background-timer-throttling', '--disable-renderer-backgrounding', '--disable-backgrounding-occluded-windows'] });
const browsers = [];
const closeB = (b) => Promise.race([b.close().catch(() => {}), sleep(10000)]);   // GPU teardown can hang
async function tab(name) {
  const browser = await launch(); browsers.push(browser);
  const ctx = await browser.newContext({ viewport: { width: 960, height: 640 } });
  // Fresh profile per tab: modes, engine and a recognisable player name. No visit/name/tix writes on the server.
  await ctx.addInitScript(([name, phys, net, eng]) => {
    if (localStorage['rc2008.gate']) return; localStorage['rc2008.gate'] = 1;
    const s = { __backendV2: 1, __backendV3: 1 };
    if (phys !== null) s.physics = +phys; if (net !== null) s.net = +net; if (eng) s.engineBackend = eng;
    localStorage['rc2008.settings'] = JSON.stringify(s);
    localStorage['rc2008.avatar'] = JSON.stringify({ name });
  }, [name, PHYS, NET, ENGINE]);
  await ctx.route(/\/(visit|name|tix\/join|tix\/claim)(\?|$)/, (r) => r.request().method() === 'POST' ? r.fulfill({ status: 200, contentType: 'application/json', body: '{}' }) : r.continue());
  const page = await ctx.newPage();
  page.log = []; page.errs = []; page.tag = name;
  page.on('console', (m) => { const t = m.text(); page.log.push(t); if (page.log.length > 2000) page.log.shift(); if (FATAL.test(t)) page.errs.push(t); });
  page.on('pageerror', (e) => page.errs.push('[pageerror] ' + e.message));
  return page;
}
const lua = (page, code) => page.evaluate((c) => { const m = window.__mod, n = m.lengthBytesUTF8(c) + 1, p = m._malloc(n); m.stringToUTF8(c, p, n); m._rbx_exec_script(p); m._free(p); }, code);
const waitLog = async (page, re, ms) => { for (const t = Date.now(); Date.now() - t < ms; await sleep(500)) { const m = page.log.find((x) => re.test(x)); if (m) return m; if (page.errs.length) return null; } return null; };
async function waitChar(page, ms) {   // local player has a character in the running game
  for (const t = Date.now(); Date.now() - t < ms && !page.errs.length; await sleep(2000)) {
    try { await lua(page, `print('[gate] char ' .. tostring(game.Players.LocalPlayer ~= nil and game.Players.LocalPlayer.Character ~= nil) .. ' players ' .. #game.Players:GetChildren())`); } catch (e) {}
    if (page.log.some((x) => /\[gate\] char true/.test(x))) return true;
  }
  return false;
}
async function positions(page, tag) {   // name -> [x, z] of every player's torso as this client sees it
  const pre = `[gate] ${tag} `; page.log = page.log.filter((x) => !x.includes(pre));   // print lines arrive as '[Output] INFO [gate] ...'
  await lua(page, `for _, p in ipairs(game.Players:GetChildren()) do local t = p.Character and p.Character:FindFirstChild('Torso') if t then print('${pre}' .. p.Name .. '|' .. t.Position.x .. '|' .. t.Position.z) end end`);
  await sleep(500);
  return Object.fromEntries(page.log.filter((x) => x.includes(pre)).map((x) => x.slice(x.indexOf(pre) + pre.length).split('|')).map((a) => [a[0], [+a[1], +a[2]]]));
}
const fps = (page) => page.evaluate(() => new Promise((r) => { let n = 0; const t = performance.now(); const f = () => { n++; performance.now() - t < 3000 ? requestAnimationFrame(f) : r(Math.round(n / ((performance.now() - t) / 1000) * 10) / 10); }; requestAnimationFrame(f); }));
const modes = (page) => page.evaluate(() => { const m = window.__mod; return { engine: window.__engineName, physics: m._rc_physics_mode ? m._rc_physics_mode() : null, network: m._rc_network_mode ? m._rc_network_mode() : null, setters: !!m._rc_set_physics_mode }; });
const players = () => fetch(PLAYERS, { cache: 'no-store' }).then((r) => r.json()).catch((e) => ({ error: e.message }));
const modeOk = (m) => (PHYS === null || m.physics === +PHYS) && (NET === null || m.network === +NET);

async function solo() {
  const p = await tab('GateSolo' + (1000 + Math.floor(Math.random() * 9000)));
  const t0 = Date.now();
  await p.goto(BASE + '/', { waitUntil: 'load', timeout: 60000 });
  const loaded = await waitLog(p, /ROCONSTRUCT_MAP_LOADED/, 90000);
  check('solo default map loaded', !!loaded && /crossroads/i.test(loaded + (await p.title())), (loaded || 'no MAP_LOADED') + ` title="${await p.title()}" ${Math.round((Date.now() - t0) / 1000)}s`);
  check('solo engine running (character spawned)', loaded && await waitChar(p, 30000));
  await sleep(5000);
  const f = await fps(p).catch(() => 0);
  check('solo frames render', f > FPS_MIN, `fps=${f} (floor ${FPS_MIN})`);
  const m = await modes(p).catch((e) => ({ error: e.message }));
  console.log(`INFO solo engine=${m.engine} physics mode=${m.physics} network mode=${m.network} (mode setters exported: ${m.setters})`);
  if (PHYS !== null || NET !== null) check('solo modes applied', m.setters && modeOk(m), JSON.stringify(m));
  check('solo no pageerror / wasm abort', !p.errs.length, p.errs.slice(0, 3).join(' | '));
  await closeB(p.context().browser());
}

async function multiplayer() {
  const before = await players();
  console.log(`INFO ${PLAYERS} before join: ${JSON.stringify(before)}`);
  if (!check('mp relay /players reachable', before && before.place !== undefined, before.error)) return;
  const owner = before.owner == null;   // the first joiner of a server session owns its modes (sticky after they leave)
  const id = 1000 + Math.floor(Math.random() * 9000);
  const A = await tab('GateA' + id), B = await tab('GateB' + id);
  const url = BASE + '/?mp=' + (MP ? encodeURIComponent(MP) : '1');
  const tj = Date.now();
  await A.goto(url, { waitUntil: 'load', timeout: 60000 });
  const aIn = await waitChar(A, 120000);   // A joins first so it owns the modes when the server is empty
  await B.goto(url, { waitUntil: 'load', timeout: 60000 });
  const bIn = await waitChar(B, 120000);
  check('mp both clients joined', aIn && bIn, `A=${aIn} B=${bIn} ${Math.round((Date.now() - tj) / 1000)}s`);
  if (!aIn || !bIn) { for (const p of [A, B]) console.log(p.tag, await p.evaluate(() => document.visibilityState).catch(() => '?'),p.errs.concat(p.log.filter((x) => !/glwgpu|\[gate\] char/.test(x))).slice(-8).join(' | ').slice(0, 900)); return; }
  await sleep(3000);
  const after = await players();
  check('mp /players counts both', after.players >= before.players + 2 || after.players >= 2, `players ${before.players} -> ${after.players}`);
  const a0 = await positions(A, 'A0'), b0 = await positions(B, 'B0');
  check('mp each client sees the other', b0[A.tag] && a0[B.tag], `A sees [${Object.keys(a0)}] B sees [${Object.keys(b0)}]`);
  await lua(A, `local c = game.Players.LocalPlayer.Character c:MoveTo(c.Torso.Position + Vector3.new(30, 0, 0))`);
  let moved = 0, b1 = {};
  for (let i = 0; i < 10 && moved <= 15; i++) { await sleep(1000); b1 = await positions(B, 'B1'); if (b0[A.tag] && b1[A.tag]) moved = Math.hypot(b1[A.tag][0] - b0[A.tag][0], b1[A.tag][1] - b0[A.tag][1]); }
  check('mp movement of A replicated to B', moved > 15, `B sees A moved ${moved.toFixed(1)} studs`);
  const ma = await modes(A).catch(() => ({})), mb = await modes(B).catch(() => ({}));
  console.log(`INFO mp server physics=${after.physics} networking=${after.networking} owner=${after.owner} client physmodes=${JSON.stringify(after.physmodes)} netmodes=${JSON.stringify(after.netmodes)}; A engine=${ma.engine} physics mode=${ma.physics} network mode=${ma.network}; B physics mode=${mb.physics} network mode=${mb.network}`);
  if (PHYS !== null || NET !== null) {
    const srv = (PHYS === null || after.physics === +PHYS) && (NET === null || after.networking === +NET);
    if (owner) check('mp server adopted requested modes', srv, `server physics=${after.physics} networking=${after.networking}`);
    else console.log(`WARN mp modes not checked: server modes already owned by port ${before.owner} (sticky until that mp_server restarts); server physics=${after.physics} networking=${after.networking}`);
  }
  check('mp no pageerror / wasm abort', !A.errs.length && !B.errs.length, A.errs.concat(B.errs).slice(0, 3).join(' | '));
  await Promise.all([closeB(A.context().browser()), closeB(B.context().browser())]);
  await sleep(2000);
  const gone = await players();
  console.log(`INFO players after leave: ${gone.players}`);
}

(async () => {
  console.log(`gate ${BASE} mp=${MP || BASE + '/mp/8796/mp'} physmode=${PHYS} netmode=${NET} engine=${ENGINE || 'page default'}`);
  try {
    if (!argv.includes('--skip-solo')) await solo();
    if (!argv.includes('--skip-mp')) await multiplayer();
  } catch (e) { check('gate ran without exception', false, e && e.message); } finally { await Promise.all(browsers.map(closeB)); }
  const ok = results.length && results.every(Boolean);
  console.log(`GATE ${ok ? 'PASS' : 'FAIL'} (${results.filter(Boolean).length}/${results.length} checks, ${Math.round((Date.now() - t00) / 1000)}s)`);
  process.exit(ok ? 0 : 1);
})();
