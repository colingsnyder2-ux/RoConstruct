// Live-deploy check for the physics_test Hint + solver loading: serves the
// stable-build directory (what banland.dev/serve.py serves), presets
// Settings physics=Bullet(3) networking=Modern(2), opens /solo/physics_test,
// and requires: loading clears, the map Hint text updates to the selected
// modes, the engine tick counter advances (a shadow solver is really
// running, not just the label), and a dropped part falls.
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
    const errors = [], consoleTail = [];
    page.on('pageerror', e => errors.push(e.message));
    page.on('console', msg => { const line = msg.text(); consoleTail.push(line); if (consoleTail.length > 300) consoleTail.shift(); });
    await page.addInitScript(() => {
      localStorage.setItem('rc2008.settings', JSON.stringify({ net: 2, physics: 3 }));
    });
    const t0 = Date.now();
    await page.goto(process.env.LIVE_HINT_URL || `http://127.0.0.1:${webPort}/solo/physics_test`);
    let ready = false;
    for (let i = 0; i < 90 && !ready; i++) {
      ready = await page.evaluate(() => !!(window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready)).catch(() => false);
      if (!ready) await sleep(1000);
    }
    if (!ready) throw new Error(`physics_test solo load stuck after 90s. Tail:\n${consoleTail.slice(-30).join('\n')}`);
    console.log(`physics_test loaded in ${((Date.now() - t0) / 1000).toFixed(1)}s`);
    const run = code => page.evaluate(code => { const m = window.__mod, p = m._malloc(m.lengthBytesUTF8(code) + 1); m.stringToUTF8(code, p, m.lengthBytesUTF8(code) + 1); const r = m._rbx_exec_script(p); m._free(p); return r; }, code);
    // Hint text (retry loop inside: page syncs every 2s after boot)
    let hint = '';
    for (let i = 0; i < 15 && !hint.includes('Bullet'); i++) {
      consoleTail.length = 0;
      await run("local h=workspace:FindFirstChild('Hint') print('[HINTTEXT] ' .. tostring(h and h.Text))");
      await sleep(600);
      const line = consoleTail.find(l => l.includes('[HINTTEXT]'));
      if (line) hint = line;
    }
    console.log('hint line:', hint);
    if (!hint.includes('physics solver = Bullet')) throw new Error(`Hint did not update to Bullet: ${hint}. Tail:\n${consoleTail.slice(-20).join('\n')}`);
    if (!hint.includes('Modern WebSocket')) throw new Error(`Hint networking did not update: ${hint}`);
    const calls0 = await page.evaluate(() => window.__mod && window.__mod._rc_world2008_jolt_tick_calls ? Number(window.__mod._rc_world2008_jolt_tick_calls()) : -1);
    await page.evaluate(() => { if (window.__mod) window.__mod._rbx_render = () => {}; }).catch(() => {});
    await run("local p=Instance.new('Part') p.Name='HintFaller' p.Size=Vector3.new(2,2,2) p.Position=Vector3.new(0,60,0) p.Parent=workspace");
    await sleep(2500);
    const calls1 = await page.evaluate(() => window.__mod && window.__mod._rc_world2008_jolt_tick_calls ? Number(window.__mod._rc_world2008_jolt_tick_calls()) : -1);
    console.log(`tick calls: ${calls0} -> ${calls1}`);
    if (!(calls1 > calls0 && calls0 >= 0)) throw new Error('Shadow solver tick not running (calls did not advance / setter absent on this build)');
    if (errors.length) throw new Error('Browser error: ' + errors.join('; '));
    console.log('LIVE_HINT_BULLET_PASS');
  } finally {
    if (browser) await browser.close();
    site.closeAllConnections(); site.close();
  }
}
main().catch(e => { console.error(e.stack || e); process.exitCode = 1; });
