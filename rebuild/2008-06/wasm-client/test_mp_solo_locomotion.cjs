// Play Solo Humanoid locomotion regression across physics modes: serves the
// experimental build, presets Settings physics mode, boots Play Solo (no
// multiplayer), requires loading to clear, holds W via keyboard, and
// requires the torso to translate. Usage: node test_mp_solo_locomotion.cjs <physmode 0-3>
'use strict';
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const http = require('http');
const fs = require('fs');
const path = require('path');
const ROOT = path.resolve(__dirname, '../../..');
const BUILD = path.resolve(ROOT, process.env.TEST_BUILD || 'work/wasm-client/experimental-solvers-build');
const PHYSMODE = +(process.argv[2] || 0);
const sleep = ms => new Promise(r => setTimeout(r, ms));
const listen = server => new Promise((resolve, reject) => { server.once('error', reject); server.listen(0, '127.0.0.1', () => resolve(server.address().port)); });

async function main() {
  const site = http.createServer((req, res) => {
    const url = new URL(req.url, 'http://localhost');
    if (['/tix', '/tix/claim', '/name', '/shop/keep', '/avatar/uploads', '/uploads', '/ban/status', '/teamcreate/list'].includes(url.pathname)) {
      res.writeHead(200, { 'Content-Type': 'application/json' }); return res.end(url.pathname.includes('uploads') || url.pathname.includes('list') ? '[]' : '{}');
    }
    const relative = decodeURIComponent(url.pathname === '/' || url.pathname.startsWith('/solo/') ? '/index.html' : url.pathname).slice(1);
    let file = path.resolve(BUILD, relative);
    if (!file.startsWith(BUILD + path.sep)) { res.writeHead(404); return res.end(); }
    // User uploads belong to the deployed library, not to private builds.
    if (!fs.existsSync(file) && relative.startsWith('games/uploads/')) {
      const stable = path.join(ROOT, 'work/wasm-client/stable-build');
      const upload = path.resolve(stable, relative);
      if (upload.startsWith(path.join(stable, 'games/uploads') + path.sep)) file = upload;
    }
    if (!fs.existsSync(file) || !fs.statSync(file).isFile()) { res.writeHead(404); return res.end(); }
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
    const errors = [], consoleTail = [], positions = [];
    page.on('pageerror', e => errors.push(e.message));
    page.on('console', msg => {
      const line = msg.text(); consoleTail.push(line); if (consoleTail.length > 300) consoleTail.shift();
      if (line.includes('[loco]')) console.log('LOCO>', line);
      const m = /\[SOLOPOS\] ([\d.-]+),([\d.-]+),([\d.-]+)/.exec(line);
      if (m) positions.push([+m[1], +m[2], +m[3]]);
      if (line.includes('[physics]')) console.log(line);
    });
    await page.addInitScript((physmode) => {
      localStorage.setItem('rc2008.settings', JSON.stringify({ net: 0, physics: physmode }));
    }, PHYSMODE);
    const t0 = Date.now();
    await page.goto(`http://127.0.0.1:${webPort}/solo/crossroads_2011_update`);
    let ready = false;
    for (let i = 0; i < 75 && !ready; i++) {
      ready = await page.evaluate(() => !!(window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready)).catch(() => false);
      if (!ready) await sleep(1000);
    }
    const readySecs = ((Date.now() - t0) / 1000).toFixed(1);
    if (!ready) throw new Error(`Solo physmode ${PHYSMODE}: loading never cleared after 75s. Tail:\n${consoleTail.slice(-30).join('\n')}`);
    console.log(`solo physmode ${PHYSMODE}: ready in ${readySecs}s`);
    if (process.env.TEST_MAP_URL) {
      await page.evaluate(url => window.__loadMapUrl(url, 'Physics Test'), process.env.TEST_MAP_URL);
      console.log(`solo physmode ${PHYSMODE}: loaded ${process.env.TEST_MAP_URL}`);
    }
    await page.evaluate(() => { if (window.__mod) window.__mod._rbx_render = () => {}; }).catch(() => {});
    const run = code => page.evaluate(code => { const m = window.__mod, p = m._malloc(m.lengthBytesUTF8(code) + 1); m.stringToUTF8(code, p, m.lengthBytesUTF8(code) + 1); const r = m._rbx_exec_script(p); m._free(p); return r; }, code);
    const probe = "local ok,err=pcall(function() local c=game.Players.LocalPlayer.Character local t=c and (c:FindFirstChild('Torso') or c:FindFirstChild('HumanoidRootPart')) print('[SOLOPOS] ' .. t.Position.x .. ',' .. t.Position.y .. ',' .. t.Position.z) end) if not ok then print('[SOLOERR] ' .. tostring(err)) end";
    for (let i = 0; i < 60 && !positions.length; i++) { await run(probe); await sleep(500); }
    if (!positions.length) throw new Error(`Solo physmode ${PHYSMODE}: no torso samples. Tail:\n${consoleTail.slice(-25).join('\n')}`);
    // Spawn-launch check: sample a few seconds with no input; the torso must
    // never rise materially above its first sampled height.
    const spawnY = positions[0][1];
    for (let i = 0; i < 6; i++) { await sleep(500); await run(probe).catch(() => {}); }
    const maxY = Math.max(...positions.map(p => p[1]));
    console.log(`solo physmode ${PHYSMODE}: spawn settle y ${spawnY.toFixed(2)} -> max ${maxY.toFixed(2)}`);
    if (maxY > spawnY + 2) throw new Error(`Solo physmode ${PHYSMODE}: character launched at spawn (maxY ${maxY.toFixed(2)} vs spawn ${spawnY.toFixed(2)})`);
    await page.locator('canvas').first().click({ timeout: 10000 }).catch(async () => { await page.mouse.click(400, 300); });
    if (process.env.TEST_JUMP === '1') {
      const y = positions[positions.length - 1][1], start = positions.length;
      await page.keyboard.down('Space');
      for (let i = 0; i < 10; i++) { await sleep(200); await run(probe); }
      await page.keyboard.up('Space');
      const peak = Math.max(...positions.slice(start).map(p => p[1]));
      console.log(`solo physmode ${PHYSMODE}: jump rise ${(peak - y).toFixed(2)} studs`);
      if (peak < y + 2) throw new Error(`Solo physmode ${PHYSMODE}: jump did not lift character`);
      for (let i = 0; i < 8; i++) { await sleep(250); await run(probe); }
    }
    const before = positions[positions.length - 1];
    const perfBefore = await page.evaluate(() => ({ ...window.__perf }));
    const wallBefore = Date.now();
    let profiler;
    if (process.env.TEST_CPU_PROFILE === '1') {
      profiler = await page.context().newCDPSession(page);
      await profiler.send('Profiler.enable');
      await profiler.send('Profiler.start');
    }
    // Try all four directions (spawn structure may wall off one heading).
    let moved = 0, after = before;
    for (const key of ['w', 'a', 's', 'd']) {
      await page.keyboard.down(key);
      for (let i = 0; i < 6; i++) { await sleep(500); await run(probe).catch(() => {}); }
      await page.keyboard.up(key);
      await sleep(300);
      await run(probe).catch(() => {});
      const p = positions[positions.length - 1];
      if (p) { after = p; moved = Math.max(moved, Math.hypot(p[0] - before[0], p[2] - before[2])); }
      if (moved > 2) break;
    }
    console.log(`solo physmode ${PHYSMODE}: torso (${before.join(',')}) -> (${after.join(',')}), horizontal move ${moved.toFixed(2)} studs`);
    const perfAfter = await page.evaluate(() => ({ ...window.__perf }));
    if (profiler) {
      const { profile } = await profiler.send('Profiler.stop');
      const byId = new Map(profile.nodes.map(n => [n.id, n.callFrame.functionName]));
      const counts = new Map();
      for (const id of profile.samples || []) { const name = byId.get(id) || '(unknown)'; counts.set(name, (counts.get(name) || 0) + 1); }
      console.log('CPU profile:', [...counts].sort((a, b) => b[1] - a[1]).slice(0, 15).map(([name, n]) => `${n}:${name}`).join(' | '));
      await profiler.detach();
    }
    const steps = perfAfter.nSteps - perfBefore.nSteps;
    const elapsed = (Date.now() - wallBefore) / 1000;
    console.log(`solo physmode ${PHYSMODE}: ${steps} world steps over ${elapsed.toFixed(2)}s, ${(steps / elapsed).toFixed(1)} steps/s, mean ${(steps ? (perfAfter.stepMs - perfBefore.stepMs) / steps : 0).toFixed(2)} ms`);
    const walkingPeak = Math.max(...positions.slice(positions.findIndex(p => p === before)).map(p => p[1]));
    if (walkingPeak > spawnY + 5) throw new Error(`Solo physmode ${PHYSMODE}: character launched during walking (peak y ${walkingPeak.toFixed(2)}, spawn y ${spawnY.toFixed(2)})`);
    if (errors.length) throw new Error('Browser error: ' + errors.join('; '));
    if (moved < 2) throw new Error(`Solo physmode ${PHYSMODE}: character did not walk (moved ${moved.toFixed(2)}). Tail:\n${consoleTail.slice(-25).join('\n')}`);
    console.log(`SOLO_LOCOMOTION_PHYS${PHYSMODE}_PASS`);
  } finally {
    if (browser) await browser.close();
    site.closeAllConnections(); site.close();
  }
}
main().catch(e => { console.error(e.stack || e); process.exitCode = 1; });
