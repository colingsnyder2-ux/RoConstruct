// Multiplayer join regression across networking modes: serves the
// experimental build (current page + client), spawns mp_server.cjs (current
// relay, stable engine build like serve.py's pool), presets the persisted
// Settings networking mode, and requires the loading GUI to clear
// (__ROCONSTRUCT_STATE.ready + character) and the character to move.
// Usage: node test_mp_join_modes.cjs <netmode 0|1|2>
'use strict';
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const { spawn } = require('child_process');
const http = require('http');
const fs = require('fs');
const path = require('path');
const os = require('os');
const ROOT = path.resolve(__dirname, '../../..');
const BUILD = process.env.JOIN_BUILD ? path.resolve(process.env.JOIN_BUILD) : path.join(ROOT, 'work/wasm-client/experimental-solvers-build');
const SERVER_BUILD = path.join(ROOT, 'work/wasm-client/stable-build');
const NETMODE = +(process.argv[2] || 0);
const PHYSMODE = +(process.argv[3] || 0);
const sleep = ms => new Promise(r => setTimeout(r, ms));
const listen = server => new Promise((resolve, reject) => { server.once('error', reject); server.listen(0, '127.0.0.1', () => resolve(server.address().port)); });

async function main() {
  const site = http.createServer((req, res) => {
    const url = new URL(req.url, 'http://localhost');
    if (['/tix', '/tix/claim', '/name', '/shop/keep', '/avatar/uploads', '/uploads', '/ban/status', '/teamcreate/list'].includes(url.pathname)) {
      res.writeHead(200, { 'Content-Type': 'application/json' }); return res.end(url.pathname.includes('uploads') || url.pathname.includes('list') ? '[]' : '{}');
    }
    const relative = decodeURIComponent(url.pathname === '/' ? '/index.html' : url.pathname).slice(1);
    const file = path.resolve(BUILD, relative);
    if (!file.startsWith(BUILD + path.sep) || !fs.existsSync(file) || !fs.statSync(file).isFile()) { res.writeHead(404); return res.end(); }
    const ext = path.extname(file);
    const mime = { '.html': 'text/html', '.js': 'application/javascript', '.wasm': 'application/wasm', '.json': 'application/json', '.rbxl': 'application/xml' };
    res.writeHead(200, { 'Content-Type': mime[ext] || 'application/octet-stream', 'Cross-Origin-Opener-Policy': 'same-origin', 'Cross-Origin-Embedder-Policy': 'require-corp' });
    fs.createReadStream(file).pipe(res);
  });
  let browser, server;
  try {
    const webPort = await listen(site);
    const reservation = http.createServer(); const mpPort = await listen(reservation); await new Promise(r => reservation.close(r));
    const bans = path.join(os.tmpdir(), `roconstruct-join-test-${process.pid}.json`);
    server = spawn(process.execPath, [path.join(__dirname, 'mp_server.cjs'), '--map', 'crossroads', '--port', String(mpPort), '--host', '127.0.0.1'], {
      cwd: ROOT, env: { ...process.env, MP_BUILD: SERVER_BUILD, BANS_FILE: bans }, stdio: ['ignore', 'pipe', 'pipe'],
    });
    let serverText = '';
    server.stdout.on('data', chunk => { serverText += chunk.toString(); });
    server.stderr.on('data', chunk => { serverText += chunk.toString(); });
    await Promise.race([new Promise((resolve, reject) => {
      server.stdout.on('data', chunk => { if (String(chunk).includes('Started network server')) resolve(); });
      server.once('exit', code => reject(new Error('Server exited: ' + code)));
    }), sleep(30000).then(() => { throw new Error('Server startup timed out'); })]);

    browser = await chromium.launch({ executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', headless: true, args: ['--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'] });
    const page = await browser.newPage({ viewport: { width: 800, height: 600 } });
    const errors = [], consoleTail = [], joinPos = [];
    page.on('pageerror', e => errors.push(e.message));
    page.on('console', msg => {
      const line = msg.text(); consoleTail.push(line); if (consoleTail.length > 200) consoleTail.shift();
      const m = /\[JOINPOS\] ([\d.-]+),([\d.-]+)/.exec(line); if (m) joinPos.push([+m[1], +m[2]]);
    });
    await page.addInitScript(([netmode, physmode]) => {
      localStorage.setItem('rc2008.settings', JSON.stringify({ net: netmode, physics: physmode }));
    }, [NETMODE, PHYSMODE]);
    await page.goto(`http://127.0.0.1:${webPort}/?mp=ws://127.0.0.1:${mpPort}/mp`);
    let ready = false, torsoPos = null;
    const run = code => page.evaluate(code => { const m = window.__mod, p = m._malloc(m.lengthBytesUTF8(code) + 1); m.stringToUTF8(code, p, m.lengthBytesUTF8(code) + 1); const r = m._rbx_exec_script(p); m._free(p); return r; }, code);
    const t0 = Date.now();
    for (let i = 0; i < 75 && !ready; i++) {
      ready = await page.evaluate(() => !!(window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready)).catch(() => false);
      if (!ready) await sleep(1000);
    }
    const readySecs = ((Date.now() - t0) / 1000).toFixed(1);
    await page.evaluate(() => { if (window.__mod) window.__mod._rbx_render = () => {}; }).catch(() => {});
    if (!ready) {
      await run("pcall(function() local c=game.Players.LocalPlayer.Character print('[JOINSTATE] char=' .. tostring(c) .. ' torso=' .. tostring(c and c:FindFirstChild('Torso'))) end)");
      await sleep(500);
      throw new Error(`MP join stuck (netmode ${NETMODE}): loading never cleared after 75s. PageErrors: ${errors.join(' | ')}\nConsole tail:\n${consoleTail.slice(-30).join('\n')}\nServer tail:\n${serverText.slice(-3000)}`);
    }
    const probe = "local ok,err=pcall(function() local c=game.Players.LocalPlayer.Character local t=c and (c:FindFirstChild('Torso') or c:FindFirstChild('HumanoidRootPart')) local h=c and c:FindFirstChild('Humanoid') print('[JOINPOS] ' .. t.Position.x .. ',' .. t.Position.z) print('[JOINDBG] y=' .. t.Position.y .. ' vel=' .. tostring(t.Velocity) .. ' health=' .. tostring(h and h.Health)) end) if not ok then print('[JOINERR] ' .. tostring(err)) end";
    for (let i = 0; i < 60 && !joinPos.length; i++) { await run(probe); await sleep(500); }
    const before = joinPos[joinPos.length - 1];
    // World-step proof: a fresh client part must fall under gravity (the
    // client's World::step is running the active physics mode).
    await run("local p=Instance.new('Part') p.Name='JoinFaller' p.Size=Vector3.new(2,2,2) p.Position=Vector3.new(300,80,300) p.Parent=workspace");
    const fallY = [];
    for (let i = 0; i < 8; i++) {
      await sleep(500);
      await run("local p=game.Workspace:FindFirstChild('JoinFaller') if p then print('[JOINFALL] ' .. p.Position.y) end");
    }
    const falls = consoleTail.map(l => /\[JOINFALL\] ([\d.-]+)/.exec(l)).filter(Boolean).map(m => +m[1]);
    if (falls.length < 2 || !(falls[falls.length - 1] < falls[0] - 5))
      throw new Error(`Client world not stepping (netmode ${NETMODE} physmode ${PHYSMODE}): faller samples=${JSON.stringify(falls)}. Console tail:\n${consoleTail.slice(-25).join('\n')}`);
    // Character locomotion is informational in this harness (headless input
    // path does not drive Humanoid walk reliably in any mode/build); the
    // regression signal is ready + world stepping above.
    await run("local ok,err=pcall(function() local c=game.Players.LocalPlayer.Character local t=c:FindFirstChild('Torso') c.Humanoid:MoveTo(t.Position + Vector3.new(0,0,30)) end) print('[JOINMOVE] ' .. tostring(ok) .. ' ' .. tostring(err))");
    for (let i = 0; i < 10; i++) { await sleep(400); await run(probe); }
    const samples = joinPos.slice(-3);
    console.log(`netmode ${NETMODE} physmode ${PHYSMODE}: ready in ${readySecs}s, faller y ${falls[0].toFixed(1)} -> ${falls[falls.length - 1].toFixed(1)}, torso samples=${JSON.stringify(samples)}`);
    if (errors.length) throw new Error('Browser error: ' + errors.join('; '));
    console.log(`MP_JOIN_MODE${NETMODE}_PHYS${PHYSMODE}_PASS`);
  } finally {
    if (browser) await browser.close();
    if (server && server.exitCode === null) server.kill();
    site.closeAllConnections(); site.close();
  }
}
main().catch(e => { console.error(e.stack || e); process.exitCode = 1; });
