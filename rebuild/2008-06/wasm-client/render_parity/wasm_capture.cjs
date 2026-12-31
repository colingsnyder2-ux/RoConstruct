// Wasm half of the render-parity harness: one fresh /studio page per scene, same Lua as the original capture,
// HTML UI hidden, viewport = the original's view size, screenshot of the engine canvas.
// usage: node wasm_capture.cjs SCENES_JSON OUTDIR [--url http://localhost:8795] [--w 800 --h 600] [--settle 5] [scene ...]
const { chromium } = require('../../../../work/codejock-wasm/browser-test/node_modules/playwright');
const fs = require('fs'), path = require('path');
const a = process.argv.slice(2); const scenes = JSON.parse(fs.readFileSync(a.shift(), 'utf8')); const out = a.shift();
let url = 'http://localhost:8795', W = 800, H = 600, settle = 5; const names = [];
while (a.length) { const k = a.shift(); if (k === '--url') url = a.shift(); else if (k === '--w') W = +a.shift(); else if (k === '--h') H = +a.shift(); else if (k === '--settle') settle = +a.shift(); else names.push(k); }
fs.mkdirSync(out, { recursive: true });
(async () => {
  const b = await chromium.launch({ headless: true, executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', args: ['--enable-gpu', '--enable-unsafe-webgpu'] });
  const todo = (names.length ? names : Object.keys(scenes)).slice(); const CONC = +(process.env.CONC || 6);
  const worker = async () => { for (let n; (n = todo.shift()); ) {
    const ctx = await b.newContext({ viewport: { width: W, height: H }, deviceScaleFactor: 1 });
    const page = await ctx.newPage();
    const errs = []; page.on('pageerror', e => errs.push(String(e).slice(0, 200)));
    page.on('console', m => { const t = m.text(); if (/\[Output\].*(error|not a valid|Unable)/i.test(t)) errs.push(t.slice(0, 200)); });
    await page.route(/\/(index\.html|studio)(\?|$)/, async (route) => { const r = await route.fetch(); let body = await r.text();
      body = body.replace('const execRaw = mod._rbx_exec_script.bind(mod);', 'const execRaw = mod._rbx_exec_script.bind(mod); window.__benchLua = (s) => { const n = mod.lengthBytesUTF8(s) + 1, q = mod._malloc(n); mod.stringToUTF8(s, q, n); try { return execRaw(q); } finally { mod._free(q); } };');
      route.fulfill({ response: r, body }); });
    if (scenes[n].map && scenes[n].map.startsWith('rc_')) await page.route('**/maps/' + scenes[n].map + '.rbxl', (r) => r.fulfill({ path: path.resolve(__dirname, '../../../../work/render-parity/places/' + scenes[n].map + '_wasm.rbxl'), contentType: 'application/xml' }));
    try {
      await page.goto(url + '/studio?retro=0');
      await page.waitForFunction(() => window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready && window.__ROCONSTRUCT_STATE.map === 'Baseplate' && window.__benchLua, null, { timeout: 180000 });
      if (scenes[n].map) { await page.evaluate((u) => window.__loadMapUrl(u, 't'), scenes[n].map.startsWith('rc_') ? '/maps/' + scenes[n].map + '.rbxl' : '/maps/' + scenes[n].map);
        await page.waitForFunction(() => window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.map !== 'Baseplate' && window.__ROCONSTRUCT_STATE.ready, null, { timeout: 120000 }); await page.waitForTimeout(3000); }
      await page.evaluate((l) => window.__benchLua(l), scenes[n].lua);
      await page.waitForTimeout(settle * 1000);
      await page.addStyleTag({ content: 'body *{visibility:hidden !important} canvas#canvas{visibility:visible !important}' });
      await page.waitForTimeout(600);
      await page.screenshot({ path: path.join(out, n + '.png') });
      console.log('WASM', n, errs.length ? 'ERRORS ' + errs.slice(0, 2).join(' | ') : 'ok');
    } catch (e) { console.log('WASM', n, 'FAIL', String(e).slice(0, 200)); }
    await ctx.close();
  } };
  await Promise.all(Array.from({ length: CONC }, worker));
  await b.close();
})();
