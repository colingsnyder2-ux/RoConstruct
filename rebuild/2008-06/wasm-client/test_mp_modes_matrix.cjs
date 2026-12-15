// Multiplayer matrix: for every server/physics setup the page and mp_server.cjs offer, two real page clients
// (headless Edge, separate profiles) join a scratch server and the test checks
//   connects   both clients get their own character (Team Create: both editors joined) and /players counts them
//   charMove   client A walks (keyboard W, Humanoid:MoveTo fallback); client B sees A's torso travel and agree with A
//   parts      server-script part created/moved/destroyed, a server unanchored brick pushed by Velocity, and a
//              client-created unanchored brick (A creates, B sees it fall, A destroys, B sees it gone)
//   reconnect  A's tab closes (B stops seeing A, /players drops), A rejoins in a new tab, both see each other and the
//              server parts again, and A's walking replicates again
// Cells: play0 (2008 relay), phys1/2/3 (owner physics
// 2016 PGS / Jolt / Bullet, joiner adopts; the Node game server stays 2008), relay (relay-only
// self-host: a Node engine plays host_worker.js), edit (Team Create --mode edit --key), stall (B joins during repeated 2 s
// server stalls; then the server freezes 14 s, A's tab freezes 14 s, and A's tab freezes 75 s: past the ack timeout it must auto-rejoin).
// Usage: node test_mp_modes_matrix.cjs [cell ...]   env: MATRIX_BUILD (client + server, default work/wasm-client/stable-build),
// MATRIX_SERVER_BUILD (server engine only, e.g. work/wasm-client/browser-build for a client/server version mismatch),
// MATRIX_INDEX (a patched index.html to serve instead of the build's), MATRIX_MP_SERVER (a private mp_server.cjs copy)
// Ports: site 19300, servers 19310+, relay game ports 55310+ (never the live 8795/8796). Everything it starts is killed.
'use strict';
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const { spawn } = require('child_process');
const http = require('http');
const net = require('net');
const fs = require('fs');
const path = require('path');
const os = require('os');
const ROOT = path.resolve(__dirname, '../../..');
const BUILD = path.resolve(ROOT, process.env.MATRIX_BUILD || 'work/wasm-client/stable-build');
const SITE_PORT = 19300;
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const CELLS = {
  play0: { a: [0, 0], b: [0, 0] },
  relay: { a: [0, 0], b: [0, 0], relay: true }, edit: { a: [0, 0], b: [0, 0], edit: true }, stall: { a: [0, 0], b: [0, 0], stall: true },
  phys1: { a: [0, 1], b: [0, 0] }, phys2: { a: [0, 2], b: [0, 0] }, phys3: { a: [0, 3], b: [0, 0] },
};
// Server-side fixture (MP_LUA): MxSrv anchored, created / moved 4 times / destroyed every 6 s; MxPush unanchored, kicked up
// (Velocity) every 4 s, and re-dropped from y=60 when the kick did not lift it (a resting 2008 body ignores a Velocity write).
const SERVER_LUA = `
delay(2, function() local i = 0 while true do wait(1) i = i + 1 local p = workspace:FindFirstChild('MxSrv')
  if i % 6 == 0 then if p then p:Remove() end
  elseif not p then p = Instance.new('Part') p.Name = 'MxSrv' p.Anchored = true p.Size = Vector3.new(4, 1, 4) p.Position = Vector3.new(0, 150, 0) p.Parent = workspace
  else p.Position = Vector3.new((i % 6) * 10, 150, 0) end end end)
delay(2, function() local p = Instance.new('Part') p.Name = 'MxPush' p.Size = Vector3.new(4, 4, 4) p.Position = Vector3.new(0, 120, 40) p.Parent = workspace
  while true do wait(4) if p.Parent then p.Velocity = Vector3.new(0, 60, 0) wait(0.4) print('[mxpush] y=' .. p.Position.y) if p.Position.y < 8 then p.Position = Vector3.new(0, 60, 40) end end end end)
`;
const PROBE = `local ok, e = pcall(function() local ps = game:GetService('Players') local me = ps.LocalPlayer local s = '[MX]'
local function f(v) return string.format('%.2f,%.2f,%.2f', v.x, v.y, v.z) end
for _, p in ipairs(ps:GetChildren()) do local c = p.Character local t = c and c:FindFirstChild('Torso') if t then s = s .. (p == me and ' me=' or ' other=') .. f(t.Position) end end
s = s .. ' players=' .. #ps:GetChildren()
for _, n in ipairs({'MxSrv', 'MxPush', 'MxCli'}) do local o = workspace:FindFirstChild(n) if o then s = s .. ' ' .. n .. '=' .. f(o.Position) end end
print(s) end) if not ok then print('[MXERR] ' .. tostring(e)) end`;
const KILL = [];   // child processes to kill on any exit
process.on('exit', () => { for (const p of KILL) try { p.kill('SIGKILL'); } catch (e) {} });

// ---- static site (the build) + /mp/<port>/ proxy to scratch servers (Team Create joins through it, as serve.py)
let tcResolve = null;
const site = http.createServer((req, res) => {
  const url = new URL(req.url, 'http://localhost');
  const mp = /^\/mp\/(\d+)(\/.*)$/.exec(url.pathname);
  if (mp && +mp[1] >= 19301 && +mp[1] <= 19399) {
    const up = http.request({ host: '127.0.0.1', port: +mp[1], path: mp[2] + url.search, method: req.method, headers: req.headers }, (r) => { res.writeHead(r.statusCode, r.headers); r.pipe(res); });
    up.on('error', () => { res.writeHead(502); res.end(); }); return req.pipe(up);
  }
  if (url.pathname === '/teamcreate/resolve') { res.writeHead(tcResolve ? 200 : 404, { 'Content-Type': 'application/json' }); return res.end(JSON.stringify(tcResolve || {})); }
  if (['/tix', '/tix/claim', '/name', '/shop/keep', '/avatar/uploads', '/uploads', '/ban/status', '/teamcreate/list', '/visit'].includes(url.pathname) || url.pathname.startsWith('/teamcreate/')) {
    res.writeHead(200, { 'Content-Type': 'application/json' }); return res.end(/uploads|list/.test(url.pathname) ? '[]' : '{}');
  }
  const file = path.resolve(BUILD, decodeURIComponent(url.pathname === '/' ? '/index.html' : url.pathname).slice(1));
  if (!file.startsWith(BUILD + path.sep) || !fs.existsSync(file) || !fs.statSync(file).isFile()) { res.writeHead(404); return res.end(); }
  const mime = { '.html': 'text/html', '.js': 'application/javascript', '.wasm': 'application/wasm', '.json': 'application/json', '.rbxl': 'application/xml' }[path.extname(file)];
  const headers = { 'Content-Type': mime || 'application/octet-stream', 'Cross-Origin-Opener-Policy': 'same-origin', 'Cross-Origin-Embedder-Policy': 'require-corp' };
  // the page joins game port 53640 (the live default); scratch servers use their own game port
  if (url.pathname === '/' && site.gamePort) { res.writeHead(200, headers); return res.end(fs.readFileSync(process.env.MATRIX_INDEX || file, 'utf8').replace(/Connect\('127\.0\.0\.1', 53640,/, `Connect('127.0.0.1', ${site.gamePort},`)); }
  res.writeHead(200, headers); fs.createReadStream(file).pipe(res);
});
site.on('upgrade', (req, sock, head) => {   // WebSocket through /mp/<port>/mp
  const m = /^\/mp\/(\d+)(\/.*)$/.exec(req.url);
  if (!m || +m[1] < 19301 || +m[1] > 19399) return sock.destroy();
  const up = net.connect(+m[1], '127.0.0.1', () => {
    up.write(`${req.method} ${m[2]} HTTP/1.1\r\n` + Object.entries(req.headers).map(([k, v]) => `${k}: ${v}`).join('\r\n') + '\r\n\r\n');
    if (head && head.length) up.write(head); up.pipe(sock); sock.pipe(up);
  });
  up.on('error', () => sock.destroy()); sock.on('error', () => up.destroy());
});

const STALL_FLAG = path.join(os.tmpdir(), `rc-matrix-stall-${process.pid}`), STALL_PRELOAD = STALL_FLAG + '.cjs';
fs.writeFileSync(STALL_PRELOAD, `const fs=require('fs');setInterval(()=>{let ms;try{ms=+fs.readFileSync(${JSON.stringify(STALL_FLAG)},'utf8');fs.unlinkSync(${JSON.stringify(STALL_FLAG)});}catch(e){return;}console.log('[STALL] '+ms);Atomics.wait(new Int32Array(new SharedArrayBuffer(4)),0,0,ms);console.log('[STALL] end');},50);`);
process.on('exit', () => { for (const f of [STALL_FLAG, STALL_PRELOAD]) try { fs.unlinkSync(f); } catch (e) {} });
function startServer(httpPort, gamePort, extra, log) {
  const bans = path.join(os.tmpdir(), `rc-matrix-bans-${process.pid}.json`);
  const p = spawn(process.execPath, [process.env.MATRIX_MP_SERVER ? path.resolve(ROOT, process.env.MATRIX_MP_SERVER) : path.join(__dirname, 'mp_server.cjs'), '--map', 'crossroads', '--port', String(httpPort), '--game-port', String(gamePort), '--host', '127.0.0.1', ...extra],
    { cwd: ROOT, env: { ...process.env, MP_BUILD: process.env.MATRIX_SERVER_BUILD ? path.resolve(ROOT, process.env.MATRIX_SERVER_BUILD) : BUILD, MP_LUA: SERVER_LUA, BANS_FILE: bans, NODE_OPTIONS: `--require="${STALL_PRELOAD.replace(/\\/g, '/')}"` }, stdio: ['ignore', 'pipe', 'pipe'] });
  KILL.push(p);
  p.stdout.on('data', (d) => log.push(...String(d).split('\n').filter(Boolean)));
  p.stderr.on('data', (d) => log.push(...String(d).split('\n').filter(Boolean)));
  return p;
}
async function waitFor(fn, ms, step = 500) { const end = Date.now() + ms; for (;;) { const v = await fn(); if (v) return v; if (Date.now() > end) return v; await sleep(step); } }
let playersMaxMs = 0;   // slowest /players answer in the cell (the live watchdog restarts a server whose /players stalls)
const players = async (port) => { const t = Date.now(); try { return await (await fetch(`http://127.0.0.1:${port}/players`, { signal: AbortSignal.timeout(5000) })).json(); } catch (e) { return null; } finally { playersMaxMs = Math.max(playersMaxMs, Date.now() - t); } };

// Relay-only self-host: the Node equivalent of host_worker.js (same engine, place compat, serverLua, fixed steps), bound to
// the game port with the host token. Returns a stop function.
async function startHost(httpPort, gamePort, token, log) {
  const RC = require('./script_compat.js');
  const create = require(path.join(BUILD, 'roconstruct2008.js'));
  const mod = await create({ rbxMpUrl: `ws://127.0.0.1:${httpPort}/mp?host=${token}`, locateFile: (f) => path.join(BUILD, f),
    print: (t) => { const bc = RC.BODYCOLORS_RE.exec(t); if (bc) try { mod.FS.mkdirTree('/shareddata/charcustom/bodycolors'); mod.FS.writeFile(`/shareddata/charcustom/bodycolors/${bc[1]}.rbxm`, RC.bodyColorsRbxm(bc[1])); } catch (x) {} log.push('[host] ' + t); },
    printErr: (t) => log.push('[host] ' + t) });
  if (!mod._rbx_init_headless()) throw new Error('host init failed');
  const av = path.join(BUILD, 'avatar', 'charcustom');
  const walk = (rel) => { for (const e of fs.readdirSync(path.join(av, rel), { withFileTypes: true })) { const r = rel + '/' + e.name; if (e.isDirectory()) walk(r); else if (e.name.endsWith('.rbxm')) { mod.FS.mkdirTree('/shareddata/charcustom' + rel); mod.FS.writeFile('/shareddata/charcustom' + r, fs.readFileSync(path.join(av, r))); } } };
  try { walk(''); } catch (e) {}
  let xml = Buffer.from(RC.compatScripts(RC.cdataToText(new Uint8Array(fs.readFileSync(path.join(BUILD, 'maps', 'crossroads.rbxl'))))));
  if (xml[0] === 0xEF) xml = xml.subarray(3);
  const p = mod._malloc(xml.length + 1); mod.HEAPU8.set(xml, p); mod.HEAPU8[p + xml.length] = 0;
  if (!mod._rbx_load_rbxl(p, xml.length)) throw new Error('host load failed'); mod._free(p);
  const lua = RC.serverLua(gamePort, false, false) + SERVER_LUA;
  const n = mod.lengthBytesUTF8(lua) + 1, q = mod._malloc(n); mod.stringToUTF8(lua, q, n); mod._rbx_exec_script(q); mod._free(q);
  let last = Date.now();
  setInterval(() => { const now = Date.now(); for (let i = 0; i < 4 && now - last >= 33; i++, last += 1000 / 30) mod._rbx_step(1 / 30); if (now - last > 200) last = now; }, 10);
}

// One page client in its own browser context (own localStorage = own name/settings).
async function openClient(browser, label, url, [net, phys], log) {
  const ctx = await browser.newContext({ viewport: { width: 640, height: 480 } });
  const page = await ctx.newPage();
  const c = { label, ctx, page, samples: [], errors: [], tail: [] };
  page.on('pageerror', (e) => c.errors.push(e.message));
  page.on('console', (msg) => {
    const t = msg.text(); c.tail.push(t); if (c.tail.length > 200) c.tail.shift();
    if (t.includes('[MX]')) {
      const g = (k) => { const m = new RegExp(' ' + k + '=([\\d.e+-]+),([\\d.e+-]+),([\\d.e+-]+)').exec(t); return m ? [+m[1], +m[2], +m[3]] : null; };
      c.samples.push({ t: Date.now(), me: g('me'), other: g('other'), players: +(/players=(\d+)/.exec(t) || [0, 0])[1], MxSrv: g('MxSrv'), MxPush: g('MxPush'), MxCli: g('MxCli') });
    }
    if (/\[physics\] This server/.test(t)) log.push(`${label}: ${t}`);
    if (t.includes('ROCONSTRUCT_AUTO_REJOIN')) { c.rejoins = (c.rejoins || 0) + 1; log.push(`${label}: ${t}`); }
  });
  await page.addInitScript(([n, p]) => { localStorage.setItem('rc2008.settings', JSON.stringify({ net: n, physics: p, engineBackend: 'webgl', __backendV2: 1, __backendV3: 1 })); }, [net, phys]);
  page.on('dialog', (d) => { c.errors.push('dialog: ' + d.message()); d.dismiss().catch(() => {}); });
  await page.goto(url, { waitUntil: 'domcontentloaded', timeout: 90000 });
  const ready = await waitFor(() => page.evaluate(() => !!(window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready && window.__mod)).catch(() => false), 90000, 1000);
  if (!ready) throw new Error(`${label}: page never ready. tail:\n${c.tail.slice(-15).join('\n')}`);
  await page.evaluate(() => { window.__mod._rbx_render = () => {}; }).catch(() => {});   // no swiftshader draws: 3 engines on one machine
  c.run = (code) => page.evaluate((code) => { const m = window.__mod, n = m.lengthBytesUTF8(code) + 1, p = m._malloc(n); m.stringToUTF8(code, p, n); m._rbx_exec_script(p); m._free(p); }, code).catch(() => {});
  c.poll = setInterval(() => c.run(PROBE), 400);
  c.close = async () => { clearInterval(c.poll); await Promise.race([ctx.close().catch(() => {}), sleep(10000)]); };
  return c;
}
const last = (c, k, since = 0) => { for (let i = c.samples.length - 1; i >= 0 && c.samples[i].t >= since; i--) if (c.samples[i][k]) return c.samples[i][k]; return null; };
const seen = (c, k, since) => c.samples.filter((s) => s.t >= since && s[k]).map((s) => s[k]);
const hdist = (a, b) => Math.hypot(a[0] - b[0], a[2] - b[2]);

async function walk(a, b, since) {   // A walks; returns {ok, detail}
  const start = await waitFor(() => last(a, 'me'), 5000);
  if (!start) return { ok: false, detail: 'A has no torso' };
  await a.page.mouse.click(320, 240).catch(() => {});
  await a.page.keyboard.down('w'); await sleep(3000); await a.page.keyboard.up('w');
  let moved = hdist(last(a, 'me') || start, start), how = 'W';
  if (moved < 3) {   // W blocked (the character may stand against a wall after earlier walks): walk back with S
    how = 'S';
    await a.page.keyboard.down('s'); await sleep(3000); await a.page.keyboard.up('s');
    moved = hdist(last(a, 'me') || start, start);
  }
  if (moved < 3) {
    how = 'MoveTo';
    await a.run("local c = game.Players.LocalPlayer.Character c.Humanoid:MoveTo(c.Torso.Position + Vector3.new(25, 0, 0))");
    await sleep(4000); moved = hdist(last(a, 'me') || start, start);
  }
  if (moved < 3) await a.run("local c = game.Players.LocalPlayer.Character print('[MXDBG] pos=' .. tostring(c.Torso.Position) .. ' hp=' .. c.Humanoid.Health .. ' anchored=' .. tostring(c.Torso.Anchored) .. ' sit=' .. tostring(c.Humanoid.Sit) .. ' parent=' .. tostring(c.Parent))").catch(() => {});
  await sleep(1500);
  if (moved < 3) { const dbg = a.tail.filter((t) => t.includes('[MXDBG]')).slice(-1)[0]; how += ` (${dbg ? dbg.replace(/.*\[MXDBG\] /, '') : 'no MXDBG print'}; start ${start.map((v) => v.toFixed(1))}; last sample ${a.samples.length ? Date.now() - a.samples[a.samples.length - 1].t : -1} ms ago; page ${await a.page.evaluate(() => { const s = window.__ROCONSTRUCT_STATE || {}; return 'ready=' + s.ready + ' frames=' + (window.__rcFrames || 'n/a') + ' warn=' + (((e) => e && e.offsetParent !== null ? e.textContent : 'hidden')(document.getElementById('netWarn'))) }).catch((e) => 'eval failed ' + e.message)}; tail: ${a.tail.filter((t) => !/\[MX\]|404|glwgpu/.test(t)).slice(-5).join(' | ')})`; }
  const bView = seen(b, 'other', since), aNow = last(a, 'me');
  const bTravel = bView.length ? Math.max(...bView.map((p) => hdist(p, bView[0]))) : 0;
  const err = aNow && bView.length ? hdist(aNow, bView[bView.length - 1]) : NaN;
  const ok = moved >= 3 && bTravel >= 3 && err < 4;
  return { ok, detail: `A ${how} ${moved.toFixed(1)} studs, B saw ${bTravel.toFixed(1)}, A-vs-B error ${isNaN(err) ? 'n/a' : err.toFixed(1)}` };
}
async function parts(a, b, edit, log) {   // server cycle + pushed brick + client brick
  const t0 = Date.now(); await sleep(13000);
  const out = [];
  const srv = (c) => { const s = c.samples.filter((x) => x.t >= t0); const xs = new Set(s.filter((x) => x.MxSrv).map((x) => x.MxSrv[0].toFixed(0)));
    const gone = s.some((x, i) => i > 0 && s[i - 1].MxSrv && !x.MxSrv); return xs.size >= 3 && gone; };
  const push = (c) => { const ys = seen(c, 'MxPush', t0).map((p) => p[1]); return ys.length && Math.max(...ys) - Math.min(...ys) > 5; };
  const sA = srv(a), sB = srv(b), pB = push(b);
  out.push(`server part create/move/destroy A:${sA ? 'ok' : 'NO'} B:${sB ? 'ok' : 'NO'}`);
  out.push(`server unanchored push seen by B:${edit ? 'n/a (no RunService)' : pB ? 'ok' : 'NO'} (server y after kicks: ${log.filter((l) => l.includes('[mxpush]')).slice(-3).map((l) => l.split('y=')[1]).join(',')})`);
  const t1 = Date.now();
  await a.run("local t = workspace:FindFirstChild('MxCli') if t then t:Remove() end local me = game.Players.LocalPlayer.Character local base = me and me:FindFirstChild('Torso') and me.Torso.Position or Vector3.new(0, 20, 0) local p = Instance.new('Part') p.Name = 'MxCli' p.Size = Vector3.new(2, 2, 2) p.Position = base + Vector3.new(0, 30, 8) p.Parent = workspace");
  await sleep(4000);
  const cliB = seen(b, 'MxCli', t1), fell = cliB.length && cliB[0][1] - Math.min(...cliB.map((p) => p[1])) > 3;
  const t2 = Date.now();
  await a.run("local t = workspace:FindFirstChild('MxCli') if t then t:Remove() end");
  await sleep(3000);
  const goneB = cliB.length > 0 && !last(b, 'MxCli', Date.now() - 1000) && seen(b, 'MxCli', t2 + 1500).length === 0;
  out.push(`client part A->B create:${cliB.length ? 'ok' : 'NO'} ${edit ? '' : 'fall:' + (fell ? 'ok' : 'NO') + ' '}destroy:${goneB ? 'ok' : 'NO'}`);
  const ok = sA && sB && (edit || pB) && cliB.length > 0 && (edit || fell) && goneB;
  return { ok, detail: out.join('; ') };
}

async function runCell(name, k, browser) {
  const cell = CELLS[name], httpPort = 19310 + k, gamePort = 55310 + k, log = [], res = { cell: name };
  const token = 'b'.repeat(32), key = 'c'.repeat(32);
  let server, stopHost, a, b, a2; playersMaxMs = 0;
  site.gamePort = gamePort; tcResolve = cell.edit ? { port: httpPort, name: 'matrix' } : null;
  try {
    server = startServer(httpPort, gamePort, cell.relay ? ['--relay-only', '--host-token', token] : cell.edit ? ['--mode', 'edit', '--key', key] : [], log);
    if (cell.relay) {
      await waitFor(() => players(httpPort), 20000);
      const h = spawn(process.execPath, [__filename, '--host', String(httpPort), String(gamePort), token], { cwd: __dirname, stdio: ['ignore', 'pipe', 'pipe'] });
      KILL.push(h); h.stdout.on('data', (d) => log.push(...String(d).split('\n').filter(Boolean))); h.stderr.on('data', (d) => log.push(...String(d).split('\n').filter(Boolean)));
      stopHost = () => h.kill('SIGKILL');
    }
    if (!await waitFor(() => log.some((l) => /Started network server/.test(l)) && players(httpPort), 60000)) throw new Error('server did not start:\n' + log.slice(-20).join('\n'));
    await sleep(cell.relay ? 4000 : 1000);
    const url = cell.edit ? `http://127.0.0.1:${SITE_PORT}/?studio=${key}` : `http://127.0.0.1:${SITE_PORT}/?mp=ws://127.0.0.1:${httpPort}/mp`;
    a = await openClient(browser, 'A', url, cell.a, log);
    await sleep(3000);   // A joins first: A owns the modes
    // stall cell: B joins while the server stalls 2 s every 5 s (live 8796 tick stalls of 1.6-2.3 s under host load)
    const stallTimer = cell.stall && process.env.MATRIX_JOIN_STALL !== '0' ? setInterval(() => fs.writeFileSync(STALL_FLAG, '2000'), 5000) : null;
    b = await openClient(browser, 'B', url, cell.b, log);
    const joined = await waitFor(async () => { const p = await players(httpPort); return p && p.players === 2 && (cell.edit || (last(a, 'me') && last(b, 'me') && last(b, 'other'))); }, 60000, 1000);
    if (stallTimer) { clearInterval(stallTimer); res.joinUnderStalls = `${log.filter((l) => l.includes('[STALL] 2000')).length} server stalls of 2 s during B's join`; }
    const info = await players(httpPort);
    res.connects = { ok: !!joined, detail: `players=${info && info.players} owner net=${info && info.networking} phys=${info && info.physics}` };
    if (cell.a.join() !== cell.b.join()) {   // B (Settings 0/0) must adopt the owner's (A's) modes
      const bModes = await b.page.evaluate(() => [window.__mod.rbxNetMode | 0, window.__mod._rc_physics_mode ? window.__mod._rc_physics_mode() : -1]).catch(() => null);
      // the Node game server itself keeps 2008 physics (only the clients adopt the owner's)
      res.connects.detail += ` | B adopted net/phys=${bModes}`;
      res.connects.ok = res.connects.ok && !!bModes && bModes.join() === cell.a.join();
    }
    if (!joined) throw new Error('join failed. A tail:\n' + a.tail.slice(-12).join('\n') + '\nB tail:\n' + b.tail.filter((l) => !/\[MX\]|404/.test(l)).slice(-25).join('\n') + '\nserver:\n' + log.slice(-15).join('\n'));
    res.charMove = cell.edit ? { ok: null, detail: 'n/a (Team Create has no characters)' } : await walk(a, b, Date.now());
    res.parts = await parts(a, b, cell.edit, log);
    // reconnect: A's tab closes, then A rejoins in a fresh tab
    await a.close(); a = null;
    const tLeft = Date.now();
    const dropped = await waitFor(async () => { const p = await players(httpPort); return p && p.players === 1 && (cell.edit || !last(b, 'other', Date.now() - 1200)); }, 20000, 500);
    const leftSecs = ((Date.now() - tLeft) / 1000).toFixed(1);
    a2 = await openClient(browser, 'A2', url, cell.a, log);
    const back = await waitFor(async () => { const p = await players(httpPort); return p && p.players === 2 && (cell.edit || (last(a2, 'me') && last(b, 'other', Date.now() - 1500))); }, 60000, 1000);
    const a2srv = await waitFor(() => last(a2, 'MxSrv') || last(a2, 'MxPush'), 15000);
    let detail = `leave seen by B in ${dropped ? leftSecs + 's' : 'NEVER'}; rejoin ${back ? 'ok' : 'FAILED'}; A2 sees server parts ${a2srv ? 'ok' : 'NO'}`;
    let ok = !!dropped && !!back && !!a2srv;
    if (!back) detail += `; A2 tail: ${a2.tail.filter((t) => !/\[MX\]|404|glwgpu/.test(t)).slice(-12).join(' | ')}${a2.errors.length ? '; A2 errors: ' + a2.errors.slice(-3).join(' | ') : ''}`;
    if (back && !cell.edit) { const w = await walk(a2, b, Date.now()); detail += `; walk after rejoin: ${w.detail}`; ok = ok && w.ok; }
    res.reconnect = { ok, detail };
    if (cell.stall && back) {   // server event loop frozen 14 s, then client A's tab frozen 14 s (a frozen/backgrounded tab)
      const out = []; let sok = true;
      for (const [what, freeze] of [['server', () => fs.writeFileSync(STALL_FLAG, '14000')],
                                    ['client tab', () => a2.page.evaluate(() => { const t = Date.now(); while (Date.now() - t < 14000); }).catch(() => {})],
                                    // past the 60 s ack timeout: the server drops A2, closes its socket, and the page must rejoin by itself
                                    ['client tab 75 s', () => a2.page.evaluate(() => { const t = Date.now(); while (Date.now() - t < 75000); }).catch(() => {})]]) {
        const lostBefore = log.filter((l) => /Lost connection/.test(l)).length, rejoinsBefore = a2.rejoins || 0;
        await freeze(); await sleep(what === 'server' ? 19000 : what === 'client tab' ? 5000 : 30000);
        const w = await walk(a2, b, Date.now());
        const lost = log.filter((l) => /Lost connection/.test(l)).length - lostBefore, rejoined = (a2.rejoins || 0) - rejoinsBefore;
        out.push(`${what === 'server' ? 'server frozen 14 s' : what === 'client tab' ? 'client tab frozen 14 s' : 'client tab frozen 75 s'}: lost ${lost}, auto-rejoins ${rejoined}, then ${w.detail}`);
        sok = sok && w.ok && (what === 'client tab 75 s' ? rejoined >= 1 : lost === 0);
      }
      const d = await players(httpPort);
      out.push(`auto-rejoins A2:${a2.rejoins || 0} B:${b.rejoins || 0}`);
      out.push(`diag maxTickLagMs=${d && d.diag ? d.diag.maxTickLagMs : 'n/a'}`);
      res.stall = { ok: sok, detail: out.join('; ') };
    }
  } catch (e) {
    res.error = String(e.message || e).slice(0, 1500);
  } finally {
    for (const c of [a, b, a2]) if (c) { if (c.errors.length) res.pageErrors = (res.pageErrors || []).concat(c.errors.slice(0, 3)); await c.close(); }
    if (stopHost) stopHost();
    if (server) { server.kill('SIGKILL'); await sleep(500); }
    res.playersMaxMs = playersMaxMs;
    res.serverLog = path.join(os.tmpdir(), `rc-matrix-${name}.log`); fs.writeFileSync(res.serverLog, log.join('\n'));
    res.serverErrors = log.filter((l) => /\bfailed|exception|abort|RuntimeError/i.test(l)).slice(0, 5);
  }
  return res;
}

if (process.argv[2] === '--host') {   // child: the relay-only host engine
  const [, , , hp, gp, tok] = process.argv, lines = { push: (...l) => l.forEach((x) => console.log(x)) };
  startHost(+hp, +gp, tok, lines).catch((e) => { console.error('[host] failed', e); process.exit(1); });
} else (async () => {
  const names = process.argv.slice(2).length ? process.argv.slice(2) : Object.keys(CELLS);
  await new Promise((r, j) => { site.once('error', j); site.listen(SITE_PORT, '127.0.0.1', r); });
  const browser = await chromium.launch({ executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', headless: true, args: ['--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader',
    '--disable-background-timer-throttling', '--disable-renderer-backgrounding', '--disable-backgrounding-occluded-windows'] });   // two tabs: neither may be throttled (RakNet timeouts)
  const results = [];
  try {
    for (const [i, n] of names.entries()) {
      if (!CELLS[n]) throw new Error('unknown cell ' + n);
      const t = Date.now(); const r = await runCell(n, Object.keys(CELLS).indexOf(n), browser);
      console.log(`[cell ${n} ${((Date.now() - t) / 1000).toFixed(0)}s] ` + JSON.stringify(r));
      results.push(r);
    }
  } finally { await Promise.race([browser.close(), sleep(10000)]); site.closeAllConnections(); site.close(); }
  const mark = (x) => !x ? 'ERR' : x.ok === null ? 'n/a' : x.ok ? 'PASS' : 'FAIL';
  console.log('\n| mode | connects | charMove | parts | reconnect | stall 14 s |\n|---|---|---|---|---|---|');
  for (const r of results) console.log(`| ${r.cell} | ${mark(r.connects)} | ${mark(r.charMove)} | ${mark(r.parts)} | ${mark(r.reconnect)} | ${r.cell === 'stall' ? mark(r.stall) : 'n/a'} |`);
  if (results.some((r) => r.error || [r.connects, r.charMove, r.parts, r.reconnect].some((x) => !x || x.ok === false) || (r.cell === 'stall' && !(r.stall && r.stall.ok)))) process.exitCode = 1;
  process.exit();   // the exit handler kills every child; lingering sockets must not keep the run alive
})().catch((e) => { console.error(e.stack || e); process.exit(1); });
