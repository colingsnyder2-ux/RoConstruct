// Live wasm capture: one /studio page per scene group; the same master Lua as the original walks the scenes on a timer
// (slot 0 = red sync marker); screenshots are taken on the schedule. usage: node wasm_live.cjs MASTERS_JSON OUTDIR [--url U] [--w 800 --h 600]
const { chromium } = require('../../../../work/codejock-wasm/browser-test/node_modules/playwright');
const fs = require('fs'), path = require('path'), zlib = require('zlib');
const a = process.argv.slice(2); const masters = JSON.parse(fs.readFileSync(a.shift(), 'utf8')); const out = a.shift();
let url = 'http://localhost:8795', W = 800, H = 600;
while (a.length) { const k = a.shift(); if (k === '--url') url = a.shift(); else if (k === '--w') W = +a.shift(); else if (k === '--h') H = +a.shift(); }
fs.mkdirSync(out, { recursive: true });
function redFrac(png) {   // minimal PNG decoder (8-bit RGB/RGBA, non-interlaced) -> fraction of red-marker pixels
  let p = 8, w = 0, h = 0, bpp = 4; const idat = [];
  while (p < png.length) { const len = png.readUInt32BE(p), t = png.toString('latin1', p + 4, p + 8); const d = png.subarray(p + 8, p + 8 + len);
    if (t === 'IHDR') { w = d.readUInt32BE(0); h = d.readUInt32BE(4); bpp = d[9] === 6 ? 4 : 3; } else if (t === 'IDAT') idat.push(d); p += 12 + len; }
  const raw = zlib.inflateSync(Buffer.concat(idat)), st = w * bpp, img = Buffer.alloc(h * st);
  for (let y = 0; y < h; y++) { const f = raw[y * (st + 1)]; for (let x = 0; x < st; x++) { const c = raw[y * (st + 1) + 1 + x], l = x >= bpp ? img[y * st + x - bpp] : 0, u = y ? img[(y - 1) * st + x] : 0, ul = (x >= bpp && y) ? img[(y - 1) * st + x - bpp] : 0;
    img[y * st + x] = (f === 0 ? c : f === 1 ? c + l : f === 2 ? c + u : f === 3 ? c + ((l + u) >> 1) : c + (() => { const pp = l + u - ul, pa = Math.abs(pp - l), pb = Math.abs(pp - u), pc = Math.abs(pp - ul); return (pa <= pb && pa <= pc) ? l : pb <= pc ? u : ul; })()) & 255; } }
  let n = 0; for (let i = 0; i < w * h; i++) { const r = img[i * bpp], g = img[i * bpp + 1], b = img[i * bpp + 2]; if (r > 100 && g < 60 && b < 60) n++; } return n / (w * h);
}
(async () => {
  const b = await chromium.launch({ headless: true, executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', args: ['--enable-gpu', '--enable-unsafe-webgpu'] });
  for (const [group, m] of Object.entries(masters)) {
    const ctx = await b.newContext({ viewport: { width: W, height: H }, deviceScaleFactor: 1 }); const page = await ctx.newPage();
    page.on('pageerror', e => console.log('PAGEERR', String(e).slice(0, 200)));
    page.on('console', c => { const t = c.text(); if (/\[Output\].*(error|not a valid|Unable)/i.test(t)) console.log('LUA', t.slice(0, 200)); });
    if (process.env.WASM_DEV) await page.route(/roconstruct2008_webgpu\.(js|wasm|data)(\?|$)/, async (r) => {   // WASM_DEV=<dir with engine_webgpu.{js,wasm,data}>: A/B an engine build without touching stable-build
      const e = /roconstruct2008_webgpu\.(js|wasm|data)/.exec(r.request().url())[1], fs = require('fs'), f = process.env.WASM_DEV + '/engine_webgpu.' + e;
      if (e === 'js') r.fulfill({ body: fs.readFileSync(f, 'utf8').split('engine_webgpu').join('roconstruct2008_webgpu'), contentType: 'text/javascript' });
      else r.fulfill({ body: fs.readFileSync(f), contentType: e === 'wasm' ? 'application/wasm' : 'application/octet-stream' }); });
    await page.route(/\/(index\.html|studio)(\?|$)/, async (route) => { const r = await route.fetch(); let body = await r.text();
      body = body.replace('const execRaw = mod._rbx_exec_script.bind(mod);', 'const execRaw = mod._rbx_exec_script.bind(mod); window.__benchLua = (s) => { const n = mod.lengthBytesUTF8(s) + 1, q = mod._malloc(n); mod.stringToUTF8(s, q, n); try { return execRaw(q); } finally { mod._free(q); } };');
      route.fulfill({ response: r, body }); });
    if (m.map) await page.route('**/maps/' + m.map + '.rbxl', (r) => r.fulfill({ path: path.resolve(__dirname, '../../../../work/render-parity/places/' + m.map + '_wasm.rbxl'), contentType: 'application/xml' }));
    await page.goto(url + '/studio?retro=0');
    await page.waitForFunction(() => window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready && window.__ROCONSTRUCT_STATE.map === 'Baseplate' && window.__benchLua && window.__loadMapUrl, null, { timeout: 180000 });
    if (m.map) { // 3rd arg = fromStudio: edit mode, no Play Solo character
      await page.evaluate((u) => window.__loadMapUrl(u, 'RCALL', true), '/maps/' + m.map + '.rbxl');
      await page.waitForFunction(() => window.__ROCONSTRUCT_STATE.map !== 'Baseplate', null, { timeout: 120000 }); }
    await page.waitForTimeout(1500);
    await page.addStyleTag({ content: 'body *{visibility:hidden !important} canvas#canvas{visibility:visible !important}' });
    await page.evaluate((l) => window.__benchLua(l), 'wait(2) ' + m.lua);
    let reds = 0, nons = 0, tSync = 0, firstNon = 0; const t0 = Date.now();
    while (Date.now() - t0 < 90000) {
      const f = redFrac(await page.screenshot({ clip: { x: 0, y: 40, width: W, height: H - 80 }, type: 'png' })); const now = Date.now();
      if (f > 0.8) { reds++; nons = 0; } else if (reds >= 3) { if (!nons) firstNon = now; if (++nons >= 2) { tSync = firstNon; break; } } else reds = 0;
    }
    if (!tSync) { console.log('WASM', group, 'sync marker never seen'); await ctx.close(); continue; }
    for (let k = 0; k < m.names.length; k++) {
      const t = tSync + m.T * 1000 * (k + 0.75); const d = t - Date.now(); if (d > 0) await page.waitForTimeout(d);
      await page.screenshot({ path: path.join(out, m.names[k] + '.png') }); console.log('WASM', m.names[k]);
    }
    await ctx.close();
  }
  await b.close();
})();
