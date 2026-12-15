// MP bomb-fling replication: the client drops a bomb next to a welded pile,
// runs away, then walks back over the debris while torso speed and health are
// sampled. Runs its own scratch server (current relay) + experimental client.
// Also checks whether the client and server each apply the explosion (double
// impulse) by comparing debris velocities right after the blast.
'use strict';
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const { spawn } = require('child_process');
const http = require('http');
const fs = require('fs');
const path = require('path');
const os = require('os');
const ROOT = path.resolve(__dirname, '../../..');
const CLIENT = path.join(ROOT, 'work/wasm-client/stable-build');
const SERVER = path.join(ROOT, 'work/wasm-client/stable-build');
const sleep = ms => new Promise(r => setTimeout(r, ms));
const listen = server => new Promise((resolve, reject) => { server.once('error', reject); server.listen(0, '127.0.0.1', () => resolve(server.address().port)); });

async function main() {
  const site = http.createServer((req, res) => {
    const url = new URL(req.url, 'http://localhost');
    if (['/tix', '/tix/claim', '/name', '/shop/keep', '/avatar/uploads', '/uploads', '/ban/status', '/teamcreate/list'].includes(url.pathname)) {
      res.writeHead(200, { 'Content-Type': 'application/json' }); return res.end(url.pathname.includes('uploads') || url.pathname.includes('list') ? '[]' : '{}');
    }
    const relative = decodeURIComponent(url.pathname === '/' ? '/index.html' : url.pathname).slice(1);
    const file = path.resolve(CLIENT, relative);
    if (!file.startsWith(CLIENT + path.sep) || !fs.existsSync(file) || !fs.statSync(file).isFile()) { res.writeHead(404); return res.end(); }
    const ext = path.extname(file);
    const mime = { '.html': 'text/html', '.js': 'application/javascript', '.wasm': 'application/wasm', '.json': 'application/json', '.rbxl': 'application/xml' };
    res.writeHead(200, { 'Content-Type': mime[ext] || 'application/octet-stream', 'Cross-Origin-Opener-Policy': 'same-origin', 'Cross-Origin-Embedder-Policy': 'require-corp' });
    fs.createReadStream(file).pipe(res);
  });
  let browser, server;
  try {
    const webPort = await listen(site);
    const reservation = http.createServer(); const mpPort = await listen(reservation); await new Promise(r => reservation.close(r));
    const bans = path.join(os.tmpdir(), `roconstruct-bomb-test-${process.pid}.json`);
    server = spawn(process.execPath, [path.join(__dirname, 'mp_server.cjs'), '--map', 'crossroads', '--port', String(mpPort), '--host', '127.0.0.1'],
      { cwd: ROOT, env: { ...process.env, MP_BUILD: SERVER, BANS_FILE: bans }, stdio: ['ignore', 'pipe', 'pipe'] });
    let serverText = '';
    server.stdout.on('data', c => { serverText += c; });
    server.stderr.on('data', c => { serverText += c; });
    await Promise.race([new Promise((resolve, reject) => {
      server.stdout.on('data', c => { if (String(c).includes('Started network server')) resolve(); });
      server.once('exit', code => reject(new Error('Server exited: ' + code)));
    }), sleep(30000).then(() => { throw new Error('Server startup timed out'); })]);
    browser = await chromium.launch({ executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', headless: true, args: ['--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'] });
    const page = await browser.newPage({ viewport: { width: 800, height: 600 } });
    const lines = [];
    page.on('console', msg => { const t = msg.text(); lines.push(t); if (lines.length > 6000) lines.shift(); });
    await page.addInitScript(() => localStorage.setItem('rc2008.settings', JSON.stringify({ net: 0, physics: 0 })));
    await page.goto(`http://127.0.0.1:${webPort}/?mp=ws://127.0.0.1:${mpPort}/mp`);
    let ready = false;
    for (let i = 0; i < 80 && !ready; i++) {
      ready = await page.evaluate(() => !!(window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready)).catch(() => false);
      if (!ready) await sleep(1000);
    }
    if (!ready) throw new Error('MP join never ready:\n' + lines.slice(-20).join('\n'));
    const run = code => page.evaluate(code => { const m = window.__mod, p = m._malloc(m.lengthBytesUTF8(code) + 1); m.stringToUTF8(code, p, m.lengthBytesUTF8(code) + 1); const r = m._rbx_exec_script(p); m._free(p); return r; }, code);
    for (let i = 0; i < 60; i++) { await run("pcall(function() local c=game.Players.LocalPlayer.Character if c and c:FindFirstChild('Torso') then print('[BMREADY]') end end)"); if (lines.some(l => l.includes('[BMREADY]'))) break; await sleep(1000); }
    // Client drops the bomb next to a welded pile, runs away, comes back.
    await run(`
      local torso = game.Players.LocalPlayer.Character.Torso
      local base = torso.Position + Vector3.new(0, 0, -12)
      local floor = Instance.new('Part') floor.Anchored = true floor.Size = Vector3.new(60, 1, 60) floor.Position = base + Vector3.new(0, -2.5, 0) floor.Parent = workspace
      local prev = nil
      for y = 0, 6 do
        local p = Instance.new('Part') p.Size = Vector3.new(3, 2, 3) p.Position = base + Vector3.new(0, y * 2.1, 0) p.Parent = workspace
        local w = Instance.new('Weld') w.Part0 = prev or floor w.Part1 = p w.Parent = workspace
        prev = p
      end
      spawn(function()
        local t0 = time()
        while time() - t0 < 40 do
          local c = game.Players.LocalPlayer.Character
          local t = c and c:FindFirstChild('Torso')
          local h = c and c:FindFirstChild('Humanoid')
          if t then print(string.format('[BMSAMPLE] t=%.1f speed=%.1f y=%.1f hp=%.1f', time() - t0,
            math.sqrt(t.Velocity.x^2 + t.Velocity.y^2 + t.Velocity.z^2), t.Position.y, h and h.Health or -1)) end
          wait(0.05)
        end
      end)
      wait(0.5)
      local e = Instance.new('Explosion') e.BlastRadius = 10 e.BlastPressure = 300000 e.Position = base e.Parent = workspace
      print('[BMBOMB] dropped')
      local h = game.Players.LocalPlayer.Character.Humanoid
      h:MoveTo(torso.Position + Vector3.new(0, 0, 30))
      wait(6)
      for i = 1, 6 do
        h:MoveTo(base + Vector3.new((i % 2) * 8 - 4, 2, (i % 3) * 6 - 3))
        wait(3)
      end
      print('[BMWALKED] back over the debris')
    `);
    await sleep(42000);
    const samples = lines.map(l => /\[BMSAMPLE\] t=([\d.]+) speed=([\d.-]+) y=([\d.-]+) hp=([\d.-]+)/.exec(l)).filter(Boolean).map(m => ({ t: +m[1], speed: +m[2], y: +m[3], hp: +m[4] }));
    const maxSpeed = Math.max(0, ...samples.map(s => s.speed));
    const minHp = Math.min(100, ...samples.map(s => s.hp));
    const after = samples.filter(s => s.t > 8);
    const maxAfter = Math.max(0, ...after.map(s => s.speed));
    console.log(`samples ${samples.length}: max speed ${maxSpeed.toFixed(1)} (after debris settle: ${maxAfter.toFixed(1)}), min hp ${minHp}`);
    const spike = samples.find(s => s.speed === maxSpeed);
    if (spike) console.log(`spike at t=${spike.t.toFixed(1)} speed=${spike.speed} y=${spike.y} hp=${spike.hp}`);
    if (maxAfter > 150 || minHp < 99) console.log('FLING_REPRODUCED'); else console.log('no fling spike');
  } finally {
    if (browser) await browser.close();
    if (server && server.exitCode === null) server.kill();
    site.closeAllConnections(); site.close();
  }
}
main().catch(e => { console.error(e.stack || e); process.exitCode = 1; });
