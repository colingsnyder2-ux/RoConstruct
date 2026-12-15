// Fling replication attempt (real browser + real character): Play Solo
// crossroads, build a welded building next to the character, explode it, and
// sample the character torso speed + health in-game for a fling spike.
'use strict';
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const http = require('http');
const fs = require('fs');
const path = require('path');
const ROOT = path.resolve(__dirname, '../../..');
const BUILD = path.join(ROOT, 'work/wasm-client/stable-build');
const sleep = ms => new Promise(r => setTimeout(r, ms));
const listen = server => new Promise((resolve, reject) => { server.once('error', reject); server.listen(0, '127.0.0.1', () => resolve(server.address().port)); });

async function main() {
  const site = http.createServer((req, res) => {
    const url = new URL(req.url, 'http://localhost');
    if (['/tix', '/tix/claim', '/name', '/shop/keep', '/avatar/uploads', '/uploads', '/ban/status', '/teamcreate/list'].includes(url.pathname)) {
      res.writeHead(200, { 'Content-Type': 'application/json' }); return res.end(url.pathname.includes('uploads') || url.pathname.includes('list') ? '[]' : '{}');
    }
    const relative = decodeURIComponent(url.pathname === '/' || url.pathname.startsWith('/solo/') ? '/index.html' : url.pathname).slice(1);
    const file = path.resolve(BUILD, relative);
    if (!file.startsWith(BUILD + path.sep) || !fs.existsSync(file) || !fs.statSync(file).isFile()) { res.writeHead(404); return res.end(); }
    const ext = path.extname(file);
    const mime = { '.html': 'text/html', '.js': 'application/javascript', '.wasm': 'application/wasm', '.json': 'application/json', '.rbxl': 'application/xml' };
    res.writeHead(200, { 'Content-Type': mime[ext] || 'application/octet-stream', 'Cross-Origin-Opener-Policy': 'same-origin', 'Cross-Origin-Embedder-Policy': 'require-corp' });
    fs.createReadStream(file).pipe(res);
  });
  let browser;
  try {
    const webPort = await listen(site);
    browser = await chromium.launch({ executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', headless: true, args: ['--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'] });
    const page = await browser.newPage({ viewport: { width: 800, height: 600 } });
    const lines = [];
    page.on('console', msg => lines.push(msg.text()));
    await page.addInitScript(() => localStorage.setItem('rc2008.settings', JSON.stringify({ net: 0, physics: 0 })));
    await page.goto(`http://127.0.0.1:${webPort}/solo/crossroads_2011_update`);
    for (let i = 0; i < 60; i++) {
      if (await page.evaluate(() => !!(window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready)).catch(() => false)) break;
      await sleep(1000);
    }
    await page.evaluate(() => { if (window.__mod) window.__mod._rbx_render = () => {}; }).catch(() => {});
    const run = code => page.evaluate(code => { const m = window.__mod, p = m._malloc(m.lengthBytesUTF8(code) + 1); m.stringToUTF8(code, p, m.lengthBytesUTF8(code) + 1); const r = m._rbx_exec_script(p); m._free(p); return r; }, code);
    for (let i = 0; i < 60; i++) { await run("pcall(function() local c=game.Players.LocalPlayer.Character if c and c:FindFirstChild('Torso') then print('[FLREADY]') end end)"); if (lines.some(l => l.includes('[FLREADY]'))) break; await sleep(1000); }
    // Sampling loop + welded building beside the character + explosion.
    await run(`
      local torso = game.Players.LocalPlayer.Character.Torso
      local base = torso.Position + Vector3.new(10, 0, 0)
      local anchor = Instance.new('Part') anchor.Anchored = true anchor.Size = Vector3.new(4, 20, 4) anchor.Position = base + Vector3.new(0, 9, 0) anchor.Parent = workspace
      local prev = nil
      for y = 0, 9 do
        local p = Instance.new('Part') p.Size = Vector3.new(4, 2, 4) p.Position = base + Vector3.new(0, y * 2.1, 0) p.Parent = workspace
        local w = Instance.new('Weld') w.Part0 = prev or anchor w.Part1 = p w.Parent = workspace
        prev = p
      end
      local ok, err = pcall(function() spawn(function()
        local t0 = time()
        local landed = false
        while time() - t0 < 25 do
          local c = game.Players.LocalPlayer.Character
          local t = c and c:FindFirstChild('Torso')
          local h = c and c:FindFirstChild('Humanoid')
          local el = time() - t0
          if el > 10 and not landed then
            landed = true
            local c2 = game.Players.LocalPlayer.Character
            local t2 = c2 and c2:FindFirstChild('Torso')
            if t2 then t2.CFrame = CFrame.new(base + Vector3.new(0, 6, 0)); print('[FLPHASE2] landed on debris') end
          end
          if t then print(string.format('[FLSAMPLE] t=%.2f speed=%.1f y=%.1f health=%.1f', el,
            math.sqrt(t.Velocity.x^2 + t.Velocity.y^2 + t.Velocity.z^2), t.Position.y, h and h.Health or -1)) end
          wait(0.05)
        end
      end) end) print('[FLSPAWN] ' .. tostring(ok) .. ' ' .. tostring(err))
      wait(1)
      local e = Instance.new('Explosion') e.BlastRadius = 12 e.BlastPressure = 400000 e.Position = base e.Parent = workspace
      print('[FLEXPLODED]')
    `);
    await sleep(27000);
    const samples = lines.map(l => /\[FLSAMPLE\] t=([\d.]+) speed=([\d.-]+) y=([\d.-]+) health=([\d.-]+)/.exec(l)).filter(Boolean).map(m => ({ t: +m[1], speed: +m[2], y: +m[3], health: +m[4] }));
    const maxSpeed = Math.max(0, ...samples.map(s => s.speed));
    const minHealth = Math.min(100, ...samples.map(s => s.health));
    console.log(`samples ${samples.length}: max torso speed ${maxSpeed.toFixed(1)}, min health ${minHealth}`);
    const spike = samples.find(s => s.speed === maxSpeed);
    if (spike) console.log(`spike at t=${spike.t.toFixed(2)} speed=${spike.speed} y=${spike.y} health=${spike.health}`);
    console.log(maxSpeed > 150 ? 'FLING_REPRODUCED' : 'no fling (max speed below 150)');
  } finally {
    if (browser) await browser.close();
    site.closeAllConnections(); site.close();
  }
}
main().catch(e => { console.error(e.stack || e); process.exitCode = 1; });
