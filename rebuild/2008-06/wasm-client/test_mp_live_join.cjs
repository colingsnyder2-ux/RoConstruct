// Live-server join check (opt-in, does not spawn anything): opens the
// deployed stable-build page in real Chromium, joins the already-running
// crossroads server on 8796 (first joiner after restart -> owner modes are
// the defaults 0/0), requires the loading GUI to clear (ready state), then
// holds W with keyboard input and requires the torso to actually translate.
'use strict';
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const http = require('http');
const fs = require('fs');
const path = require('path');
const ROOT = path.resolve(__dirname, '../../..');
const BUILD = path.resolve(ROOT, process.env.TEST_BUILD || 'work/wasm-client/stable-build');
const MP_PORT = +(process.env.LIVE_MP_PORT || 8796);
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
  let browser;
  try {
    const webPort = await listen(site);
    browser = await chromium.launch({ executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', headless: true, args: ['--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'] });
    const page = await browser.newPage({ viewport: { width: 800, height: 600 } });
    const errors = [], consoleTail = [], positions = [];
    page.on('pageerror', e => errors.push(e.message));
    page.on('console', msg => {
      const line = msg.text(); consoleTail.push(line); if (consoleTail.length > 300) consoleTail.shift();
      const m = /\[LIVEPOS\] ([\d.-]+),([\d.-]+),([\d.-]+)/.exec(line);
      if (m) positions.push([+m[1], +m[2], +m[3]]);
    });
    await page.addInitScript(([netmode, physmode]) => {
      localStorage.setItem('rc2008.settings', JSON.stringify({ net: netmode, physics: physmode }));
    }, [NETMODE, PHYSMODE]);
    const t0 = Date.now();
    await page.goto(`http://127.0.0.1:${webPort}/?mp=ws://127.0.0.1:${MP_PORT}/mp`);
    let ready = false;
    for (let i = 0; i < 75 && !ready; i++) {
      ready = await page.evaluate(() => !!(window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready)).catch(() => false);
      if (!ready) await sleep(1000);
    }
    const readySecs = ((Date.now() - t0) / 1000).toFixed(1);
    if (!ready) throw new Error(`Live join stuck: loading never cleared after 75s (players server ${MP_PORT}). Tail:\n${consoleTail.slice(-30).join('\n')}`);
    console.log(`live join: ready (loading cleared) in ${readySecs}s`);
    await page.evaluate(() => { if (window.__mod) window.__mod._rbx_render = () => {}; }).catch(() => {});
    const run = code => page.evaluate(code => { const m = window.__mod, p = m._malloc(m.lengthBytesUTF8(code) + 1); m.stringToUTF8(code, p, m.lengthBytesUTF8(code) + 1); const r = m._rbx_exec_script(p); m._free(p); return r; }, code);
    const probe = "local ok,err=pcall(function() local c=game.Players.LocalPlayer.Character local t=c and (c:FindFirstChild('Torso') or c:FindFirstChild('HumanoidRootPart')) print('[LIVEPOS] ' .. t.Position.x .. ',' .. t.Position.y .. ',' .. t.Position.z) end) if not ok then print('[LIVEERR] ' .. tostring(err)) end";
    for (let i = 0; i < 60 && !positions.length; i++) { await run(probe); await sleep(500); }
    if (!positions.length) throw new Error(`No torso samples. Tail:\n${consoleTail.slice(-25).join('\n')}`);
    const before = positions[positions.length - 1];
    // Check the idle spawn as well as walking: horizontal movement alone can
    // pass while a character is being launched vertically by the solver.
    for (let i = 0; i < 10; i++) { await sleep(500); await run(probe); }
    const idlePositions = positions.slice();
    const idleRise = Math.max(...idlePositions.map(p => p[1])) - before[1];
    console.log(`live join idle spawn: maximum rise ${idleRise.toFixed(2)} studs`);
    if (idleRise > 10) throw new Error(`Character rose ${idleRise.toFixed(2)} studs while idle at spawn`);
    await page.locator('canvas').first().click({ timeout: 10000 }).catch(async () => { await page.mouse.click(400, 300); });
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
    console.log(`live join net=${NETMODE} phys=${PHYSMODE}: torso (${before.join(',')}) -> (${after.join(',')}), horizontal move ${moved.toFixed(2)} studs`);
    await page.screenshot({ path: path.join(ROOT, 'work/wasm-client/live-join-after-w.png') }).catch(() => {});
    if (errors.length) throw new Error('Browser error: ' + errors.join('; '));
    if (moved < 2) throw new Error(`Character did not move under WASD on live ${MP_PORT} (net=${NETMODE} phys=${PHYSMODE}): moved ${moved.toFixed(2)} studs. Tail:\n${consoleTail.slice(-25).join('\n')}`);
    console.log(`MP_LIVE_JOIN_MOVE_NET${NETMODE}_PHYS${PHYSMODE}_PASS`);
  } finally {
    if (browser) await browser.close();
    site.closeAllConnections(); site.close();
  }
}
main().catch(e => { console.error(e.stack || e); process.exitCode = 1; });
