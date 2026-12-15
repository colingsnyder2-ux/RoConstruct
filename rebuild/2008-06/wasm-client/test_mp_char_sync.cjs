// 2-client character sync probe (netmode 0 by default): client A walks with W held, fires the
// LinkedRocketLauncher mid-walk; client B watches. Every ~100 ms the server, A and B print A's torso.
// Reports server-vs-client torso delta (p50/p95/max), the best-fit server lag, server-side jitter
// and the rocket spawn offset from the character on the server.
// usage: node test_mp_char_sync.cjs [CLIENT_BUILD_DIR] [--server-build DIR] [--web-port 19700] [--mp-port 19701]
//        [--netmode 0] [--walk-ms 6000] [--no-b] [--json out.json]
// The relay must use game port 53640 (index.html hardcodes it); it is a RakNet id inside this relay only.
'use strict';
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const { spawn } = require('child_process');
const http = require('http'), fs = require('fs'), path = require('path'), os = require('os');
const ROOT = path.resolve(__dirname, '../../..');
const PAGE_BUILD = path.join(ROOT, 'work/wasm-client/stable-build');
const argv = process.argv.slice(2);
const opt = (n, d) => { const i = argv.indexOf('--' + n); return i >= 0 ? argv[i + 1] : d; };
const pos0 = argv.find((a, i) => !a.startsWith('--') && (i === 0 || !argv[i - 1].startsWith('--')));
const CLIENT = pos0 ? path.resolve(pos0) : PAGE_BUILD;
const SERVER_BUILD = path.resolve(opt('server-build', CLIENT));
const WEB_PORT = +opt('web-port', 19700), MP_PORT = +opt('mp-port', 19701);
const NETMODE = +opt('netmode', 0), WALK_MS = +opt('walk-ms', 6000), WITH_B = !argv.includes('--no-b');
const sleep = ms => new Promise(r => setTimeout(r, ms));
const T0 = Date.now();
const log = (...a) => console.log(((Date.now() - T0) / 1000).toFixed(1).padStart(6) + 's', ...a);

function serverTime(line) {
  const m = /^(\d\d):(\d\d):(\d\d)\.(\d{3})\s/.exec(line); if (!m) return Date.now();
  const now = Date.now(), day = 86400000;
  let t = now - now % day + (+m[1] * 3600 + +m[2] * 60 + +m[3]) * 1000 + +m[4];
  if (t - now > day / 2) t -= day; else if (now - t > day / 2) t += day;
  return t;
}
const SERVER_LUA = (argv.includes('--print-instances') ? 'settings().Network.PrintInstances = true\n' : '') + `
local f=Instance.new('Part') f.Name='RCSyncFloor' f.Size=Vector3.new(512,1,512) f.Anchored=true f.Position=Vector3.new(0,300,0) f.Parent=workspace
delay(0,function() while true do wait(0.1) for _,p in ipairs(game.Players:GetChildren()) do local t=p.Character and p.Character:FindFirstChild('Torso') if t then local v=t.Velocity local h=p.Character:FindFirstChild('Humanoid') local hd=p.Character:FindFirstChild('Head') print('[SS] '..p.Name..'|'..t.Position.x..','..t.Position.y..','..t.Position.z..' '..v.x..','..v.z..' hp='..tostring(h and h.Health)..' neck='..tostring(hd and (hd.Position-t.Position).magnitude)) end end end end)
game.Workspace.ChildAdded:connect(function(o) if o:FindFirstChild('RocketScript') then local s='' for _,p in ipairs(game.Players:GetChildren()) do local t=p.Character and p.Character:FindFirstChild('Torso') if t then s=s..p.Name..'='..t.Position.x..','..t.Position.y..','..t.Position.z..' ;' end end print('[ROCKET] '..o.Position.x..','..o.Position.y..','..o.Position.z..' '..s) end end)
`;

function stampConsole(page) {
  return page.addInitScript(() => {
    const orig = console.log;
    console.log = function (...a) {
      if (a.some(x => typeof x === 'string' && /\[(CS|RV|FIRE|NAME)\]/.test(x))) return orig.call(console, `[ROCTIME:${Date.now()}]`, ...a);
      return orig.apply(console, a);
    };
  });
}
const pct = (arr, p) => { if (!arr.length) return NaN; const s = [...arr].sort((a, b) => a - b); return s[Math.min(s.length - 1, Math.floor(p * (s.length - 1) + 0.5))]; };
function interp(hist, t) {          // hist: [time,x,y,z] ascending
  if (!hist.length || t < hist[0][0] || t > hist.at(-1)[0]) return null;
  let i = 1; while (i < hist.length && hist[i][0] < t) i++;
  if (i >= hist.length) return hist.at(-1).slice(1);
  const a = hist[i - 1], b = hist[i], f = b[0] === a[0] ? 0 : (t - a[0]) / (b[0] - a[0]);
  return [a[1] + (b[1] - a[1]) * f, a[2] + (b[2] - a[2]) * f, a[3] + (b[3] - a[3]) * f];
}
const d3 = (a, b) => Math.hypot(a[0] - b[0], a[1] - b[1], a[2] - b[2]);
const dh = (a, b) => Math.hypot(a[0] - b[0], a[2] - b[2]);

async function main() {
  const site = http.createServer((req, res) => {
    const url = new URL(req.url, 'http://localhost');
    if (['/tix', '/tix/claim', '/name', '/shop/keep', '/avatar/uploads', '/uploads', '/ban/status', '/teamcreate/list', '/visit'].includes(url.pathname)) {
      res.writeHead(200, { 'Content-Type': 'application/json' }); return res.end(/uploads|list/.test(url.pathname) ? '[]' : '{}');
    }
    const rel = decodeURIComponent(url.pathname === '/' ? '/index.html' : url.pathname).slice(1);
    const base = /^roconstruct2008\.(js|wasm|data)$/.test(rel) ? CLIENT : PAGE_BUILD;
    const file = rel === 'index.html' && opt('page-html') ? path.resolve(opt('page-html')) : path.resolve(base, rel);
    if ((!file.startsWith(base + path.sep) && !(rel === 'index.html' && opt('page-html'))) || !fs.existsSync(file) || !fs.statSync(file).isFile()) { res.writeHead(404); return res.end(); }
    const types = { '.html': 'text/html', '.js': 'application/javascript', '.wasm': 'application/wasm', '.json': 'application/json' };
    res.writeHead(200, { 'Content-Type': types[path.extname(file)] || 'application/octet-stream' }); fs.createReadStream(file).pipe(res);
  });
  await new Promise((r, j) => { site.once('error', j); site.listen(WEB_PORT, '127.0.0.1', r); });
  const temp = fs.mkdtempSync(path.join(os.tmpdir(), 'rc-sync-'));
  const server = spawn(process.execPath, [path.join(__dirname, 'mp_server.cjs'), '--map', 'crossroads', '--port', String(MP_PORT), '--game-port', '53640', '--host', '127.0.0.1'],
    { cwd: ROOT, env: { ...process.env, MP_BUILD: SERVER_BUILD, MP_LUA: SERVER_LUA, BANS_FILE: path.join(temp, 'bans.json') }, stdio: ['ignore', 'pipe', 'pipe'] });
  let this_hp_logged = false; const SS = {}, rockets = [], serverTail = []; let started = false, buf = '';
  server.stdout.on('data', c => { buf += c; let k; while ((k = buf.indexOf('\n')) >= 0) {
    const line = buf.slice(0, k); buf = buf.slice(k + 1); if (opt('server-log')) fs.appendFileSync(opt('server-log'), line + '\n'); serverTail.push(line); if (serverTail.length > 60) serverTail.shift();
    if (line.includes('Started network server') || line.includes('[relay] ws://')) started = started || line.includes('Started network server');
    let m = /\[SS\] (.+?)\|([-\d.eE+]+),([-\d.eE+]+),([-\d.eE+]+) ([-\d.eE+]+),([-\d.eE+]+)/.exec(line);
    if (m) (SS[m[1]] ||= []).push([serverTime(line), +m[2], +m[3], +m[4], +m[5], +m[6]]);
    m = /\[ROCKET\] ([-\d.eE+]+),([-\d.eE+]+),([-\d.eE+]+) (.*)/.exec(line);
    if (m) { const tor = {}; for (const e of m[4].trim().split(' ;')) { const q = /(.+?)=([-\d.eE+]+),([-\d.eE+]+),([-\d.eE+]+)/.exec(e); if (q) tor[q[1]] = [+q[2], +q[3], +q[4]]; } rockets.push({ t: serverTime(line), pos: [+m[1], +m[2], +m[3]], tor }); }
    if (/Lost connection|abort|RuntimeError|DIED|KILLED|\[HEALTH\]/.test(line)) log('SERVER', line.slice(0, 200));
    if (/\[SS\]/.test(line) && !/hp=100 /.test(line)) { const q = / hp=(\S+) neck=(\S+)/.exec(line); if (q && (+q[1] < 100)) { if (!this_hp_logged) log('SERVER hp<100', line.slice(line.indexOf('[SS]'), 300)); this_hp_logged = true; } }
  } });
  server.stderr.on('data', c => process.stderr.write('[srv-err] ' + c));
  const browsers = [];
  try {
    for (let i = 0; i < 600 && !started; i++) { if (server.exitCode !== null) throw new Error('server exited'); await sleep(100); }
    if (!started) throw new Error('server start timeout');
    log('server up');
    const mk = async (tag) => {
      const b = await chromium.launch({ executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', headless: true, args: argv.includes('--gpu') && tag === 'A' ? ['--use-angle=d3d11', '--enable-gpu', '--ignore-gpu-blocklist'] : ['--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'] });
      browsers.push(b);
      const page = await b.newPage({ viewport: tag === 'A' ? { width: 400, height: 300 } : { width: 800, height: 600 } });
      await stampConsole(page);
      const st = { page, tag, errors: [], cs: [], rv: [], fire: [], name: null };
      page.on('pageerror', e => st.errors.push(e.message));
      page.on('console', msg => {
        const line = msg.text(); const tm = /\[ROCTIME:(\d+)\]/.exec(line), t = tm ? +tm[1] : Date.now();
        let m = /\[CS\] ([-\d.eE+]+),([-\d.eE+]+),([-\d.eE+]+)/.exec(line); if (m) st.cs.push([t, +m[1], +m[2], +m[3]]);
        m = /\[RV\] ([-\d.eE+]+),([-\d.eE+]+),([-\d.eE+]+)/.exec(line); if (m) st.rv.push([t, +m[1], +m[2], +m[3]]);
        m = /\[FIRE\] ([-\d.eE+]+),([-\d.eE+]+),([-\d.eE+]+)/.exec(line); if (m) st.fire.push([t, +m[1], +m[2], +m[3]]);
        m = /\[NAME\] (.+)$/.exec(line); if (m) st.name = m[1].trim();
        if (opt('client-log') && tag === 'A') fs.appendFileSync(opt('client-log'), line + '\n');
        if (/AUTO_REJOIN/.test(line)) { st.rejoins = (st.rejoins || 0) + 1; st.name = null; }
        if (/Lost connection|Aborted|RuntimeError|AUTO_REJOIN|marker|Unexpected|exception|InitialReplication/i.test(line)) log(tag, line.slice(0, 200));
      });
      await page.addInitScript(nm => { try { const s = JSON.parse(localStorage.getItem('rc2008.settings') || '{}'); s.net = nm; s.physics = 0; s.engineBackend = 'webgl'; s.__backendV2 = 1; s.__backendV3 = 1; s.__backendV4 = 1; s.__backendUser = 1; sessionStorage.setItem('rc2008.sessionWebgl', '1'); localStorage.setItem('rc2008.settings', JSON.stringify(s)); } catch (e) {} }, NETMODE);
      const LAG = +opt('lag', 0), JIT = +opt('jitter', 0);
      if (tag === 'A' && (LAG || JIT)) await page.addInitScript(([lag, jit]) => {   // in-order delayed send (TCP-like bunching)
        const send = WebSocket.prototype.send; let last = 0;
        WebSocket.prototype.send = function (data) {
          const ws = this, copy = data instanceof Uint8Array ? data.slice() : (ArrayBuffer.isView(data) ? new Uint8Array(data.buffer.slice(data.byteOffset, data.byteOffset + data.byteLength)) : data);
          const due = Math.max(last, performance.now() + lag + Math.random() * jit); last = due;
          setTimeout(() => { if (ws.readyState === 1) send.call(ws, copy); }, due - performance.now());
        };
      }, [LAG, JIT]);
      await page.goto(`http://127.0.0.1:${WEB_PORT}/?mp=ws://127.0.0.1:${MP_PORT}/mp`);
      await page.waitForFunction(() => window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready, null, { timeout: 180000 });
      st.run = async code => { for (let k = 0; k < 3; k++) { try { return await page.evaluate(code => { const m = window.__mod; if (!m || !m._rbx_exec_script) return; const n = m.lengthBytesUTF8(code) + 1, p = m._malloc(n); m.stringToUTF8(code, p, n); m._rbx_exec_script(p); m._free(p); }, code); } catch (e) { if (!/context was destroyed|navigation/.test(e.message)) throw e; log(tag, 'page navigated; waiting'); await page.waitForFunction(() => window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready, null, { timeout: 180000 }).catch(() => {}); } } };
      for (let i = 0; i < 120 && !st.name; i++) { await st.run("pcall(function() local p=game.Players.LocalPlayer if p.Character and p.Character:FindFirstChild('Torso') then print('[NAME] '..p.Name) end end)"); await sleep(1000); }
      if (!st.name) throw new Error(tag + ' character did not spawn: ' + st.errors.join('; '));
      if (tag !== 'A' || argv.includes('--no-render')) await page.evaluate(() => { window.__mod._rbx_render = () => {}; });   // headless: skip rendering cost
      if (tag === 'A' && opt('throttle')) { const cdp = await page.context().newCDPSession(page); await cdp.send('Emulation.setCPUThrottlingRate', { rate: +opt('throttle') }); }
      log(tag, 'joined as', st.name);
      return st;
    };
    const A = await mk('A');
    const B = WITH_B ? await mk('B') : null;
    if (argv.includes('--wait-ready')) {   // a page guard may rejoin A (reload): wait for replication, then re-read A's name
      for (let i = 0; i < 90; i++) { const ok = await A.page.evaluate(() => !!(window.__mod && window.__mod.rbxInitialReplicationReady)).catch(() => false); if (ok) break; await sleep(1000); }
      A.name = null;
      for (let i = 0; i < 60 && !A.name; i++) { await A.run("pcall(function() local p=game.Players.LocalPlayer if p.Character and p.Character:FindFirstChild('Torso') then print('[NAME] '..p.Name) end end)"); await sleep(1000); }
      log('A ready, name', A.name, 'rejoins', A.rejoins || 0);
    }
    await A.run("spawn(function() while true do wait(0.1) pcall(function() local t=game.Players.LocalPlayer.Character.Torso print('[CS] '..t.Position.x..','..t.Position.y..','..t.Position.z) end) end end)");
    if (B) await B.run(`spawn(function() while true do wait(0.1) pcall(function() local t=game.Players['${A.name}'].Character.Torso print('[RV] '..t.Position.x..','..t.Position.y..','..t.Position.z) end) end end)`);
    // equip the rocket launcher on A
    let eq = false; A.page.on('console', m => { if (m.text().includes('[EQ]')) eq = true; });
    for (let i = 0; i < 40 && !eq; i++) { await A.run("pcall(function() local p=game.Players.LocalPlayer local c=p.Character local b=p:FindFirstChild('Backpack') local t=(c and c:FindFirstChild('LinkedRocketLauncher')) or (b and b:FindFirstChild('LinkedRocketLauncher')) if t and c then t.Parent=c print('[EQ]') end end)"); await sleep(250); }
    log('A equipped launcher:', eq);
    await A.page.click('#canvas', { position: { x: 200, y: 150 }, timeout: 3000 }).catch(() => {});
    let fl = false; A.page.on('console', m => { if (m.text().includes('[FLOOR]')) fl = true; });
    for (let i = 0; i < 40 && !fl; i++) { await A.run("if workspace:FindFirstChild('RCSyncFloor') then print('[FLOOR]') end"); await sleep(250); }
    if (!fl) throw new Error('floor did not replicate');
    if (!argv.includes('--no-floor')) await A.run("game.Players.LocalPlayer.Character:MoveTo(Vector3.new(0,306,0))");
    await sleep(3000);
    const perf0 = await A.page.evaluate(() => ({ ...window.__perf }));
    const tWalk = Date.now();
    log('A walks');
    const MOVE_MAG = opt('move-mag', null);
    if (MOVE_MAG) await A.page.evaluate(m => window.__mod._rbx_set_move_vector(0, 1, m), +MOVE_MAG); else await A.page.keyboard.down('w');
    const fireAt = [Math.floor(WALK_MS * 0.4), Math.floor(WALK_MS * 0.8)];
    let walked = 0;
    for (const at of fireAt) {
      await sleep(at - walked); walked = at;
      await A.run("local t=game.Players.LocalPlayer.Character.Torso print('[FIRE] '..t.Position.x..','..t.Position.y..','..t.Position.z)");
      await A.page.mouse.click(200, 120);
    }
    await sleep(WALK_MS - walked);
    if (MOVE_MAG) await A.page.evaluate(() => window.__mod._rbx_set_move_vector(0, 0, 0)); else await A.page.keyboard.up('w');
    const tStop = Date.now();
    const perf1 = await A.page.evaluate(() => ({ ...window.__perf, replReady: !!(window.__mod && window.__mod.rbxInitialReplicationReady) }));
    log('A stops');
    await sleep(3000);
    const tEnd = Date.now();
    // ---------- analysis ----------
    const ss = (SS[A.name] || []).map(s => s.slice(0, 4));
    const res = { moveMag: MOVE_MAG, client: CLIENT, server: SERVER_BUILD, netmode: NETMODE, samples: { server: ss.length, client: A.cs.length, observer: B ? B.rv.length : 0 } };
    const walkS = ss.filter(s => s[0] >= tWalk + 300 && s[0] <= tStop);
    const moved = A.cs.length ? dh(interp(A.cs, tWalk) || A.cs[0].slice(1), interp(A.cs, tStop) || A.cs.at(-1).slice(1)) : NaN;
    res.movedStuds = +moved.toFixed(1);
    const deltas = shift => walkS.map(s => { const c = interp(A.cs, s[0] - shift); return c ? d3(s.slice(1), c) : null; }).filter(x => x !== null);
    const raw = deltas(0);
    res.walkDelta = { n: raw.length, p50: pct(raw, .5), p95: pct(raw, .95), max: Math.max(...raw) };
    let best = { lag: 0, mean: Infinity };
    for (let lag = 0; lag <= 1500; lag += 10) { const d = deltas(lag); if (d.length < raw.length * 0.7) continue; const mean = d.reduce((a, b) => a + b, 0) / d.length; if (mean < best.mean) best = { lag, mean }; }
    const lagD = deltas(best.lag);
    res.bestLagMs = best.lag; res.residualAtLag = { p50: pct(lagD, .5), p95: pct(lagD, .95), max: Math.max(...lagD) };
    const restS = ss.filter(s => s[0] >= tStop + 1500 && s[0] <= tEnd), rd = restS.map(s => { const c = interp(A.cs, s[0]); return c ? d3(s.slice(1), c) : null; }).filter(x => x !== null);
    res.restDelta = { n: rd.length, p50: pct(rd, .5), max: Math.max(...rd) };
    // jitter: horizontal speed between consecutive 100 ms samples while walking (WalkSpeed 16)
    const speeds = (h) => { const out = []; for (let i = 1; i < h.length; i++) { const dt = (h[i][0] - h[i - 1][0]) / 1000; if (dt > 0.03) out.push(dh(h[i].slice(1), h[i - 1].slice(1)) / dt); } return out; };
    const sd = a => { const m = a.reduce((x, y) => x + y, 0) / a.length; return Math.sqrt(a.reduce((x, y) => x + (y - m) ** 2, 0) / a.length); };
    const jit = h => { const sp = speeds(h); return { n: sp.length, mean: sp.reduce((a, b) => a + b, 0) / sp.length, sd: sd(sp), p05: pct(sp, .05), p95: pct(sp, .95), max: Math.max(...sp) }; };
    const inWalk = h => h.filter(s => s[0] >= tWalk + 600 && s[0] <= tStop);
    res.speedServer = jit(inWalk(ss)); res.speedClient = jit(inWalk(A.cs));
    const ssGaps = []; for (let i = 1; i < ss.length; i++) ssGaps.push(ss[i][0] - ss[i - 1][0]);
    res.serverSampleGapMs = { p50: pct(ssGaps, .5), max: Math.max(...ssGaps) };
    if (B) { const rvW = inWalk(B.rv); res.speedObserver = jit(rvW); const od = rvW.map(s => { const c = interp(A.cs, s[0]); return c ? d3(s.slice(1), c) : null; }).filter(x => x !== null); res.observerDelta = { p50: pct(od, .5), p95: pct(od, .95), max: Math.max(...od) }; }
    res.rockets = rockets.map((r, i) => {
      const st = r.tor[A.name], f = A.fire[i];
      const cl = interp(A.cs, r.t);
      return { serverRocketToServerTorso: st ? +dh(r.pos, st).toFixed(2) : null, serverRocketToClientTorsoNow: cl ? +dh(r.pos, cl).toFixed(2) : null,
        serverTorsoToClientTorsoNow: st && cl ? +dh(st, cl).toFixed(2) : null, fireToSpawnMs: f ? r.t - f[0] : null, clientTorsoAtClick: f ? f.slice(1).map(v => +v.toFixed(1)) : null, rocket: r.pos.map(v => +v.toFixed(1)) };
    });
    { const sec = (tStop - tWalk) / 1000; res.clientA = { stepsPerSec: (perf1.nSteps - perf0.nSteps) / sec, framesPerSec: (perf1.nFrames - perf0.nFrames) / sec, stepMs: (perf1.stepMs - perf0.stepMs) / Math.max(1, perf1.nSteps - perf0.nSteps), renderMs: (perf1.renderMs - perf0.renderMs) / Math.max(1, perf1.nFrames - perf0.nFrames), replReady: perf1.replReady, rejoins: A.rejoins || 0 }; }
    res.errors = [...A.errors, ...(B ? B.errors : [])].slice(0, 5);
    const fx = o => JSON.stringify(o, (k, v) => typeof v === 'number' ? +v.toFixed(2) : v);
    console.log('RESULT ' + fx(res));
    if (opt('json')) fs.writeFileSync(opt('json'), fx(res));
    if (opt('dump')) fs.writeFileSync(opt('dump'), JSON.stringify({ tWalk, tStop, ss: SS[A.name], cs: A.cs, rv: B && B.rv, fire: A.fire, rockets }));
  } finally {
    for (const b of browsers) await b.close().catch(() => {});
    server.kill(); site.close();
  }
}
main().then(() => process.exit(0), e => { console.error('FAIL', e && e.stack || e); process.exit(1); });
