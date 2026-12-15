// Wasm half of the pixel diff: load map, run the capture's pin script, wait, dump the canvas to PNG.
// usage: node pixeldiff_shot.cjs MAP REF_JSON OUT_PNG [seconds]
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const http = require('http'), fs = require('fs'), path = require('path');
const [map, refJson, outPng, secs] = process.argv.slice(2);
const root = path.resolve(__dirname, '../../..');
const dist = path.join(root, 'work/wasm-client/browser-build');
const meta = JSON.parse(fs.readFileSync(refJson, 'utf8'));
const [W, H] = meta.view;
const mime = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm', '.json': 'application/json' };
const server = http.createServer((q, r) => {
  const rel = q.url.split('?')[0], f = path.join(dist, rel === '/' ? 'index.html' : rel);
  if (!fs.existsSync(f) || fs.statSync(f).isDirectory()) { r.writeHead(404); r.end(); return; }
  r.writeHead(200, { 'Content-Type': mime[path.extname(f)] || 'application/octet-stream' });
  fs.createReadStream(f).pipe(r);
});
(async () => {
  await new Promise(r => server.listen(0, '127.0.0.1', r));
  const b = await chromium.launch({ executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', headless: true,
    args: process.env.ROC_GPU ? [] : ['--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'] });
  try {
    const p = await b.newPage({ viewport: { width: W, height: H } });
    const errs = []; p.on('pageerror', e => errs.push(e.message));
    await p.goto(`http://127.0.0.1:${server.address().port}/?map=${map}`);
    await p.waitForFunction(() => window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready, { timeout: 120000 });
    await p.evaluate(code => { const m = window.__mod, n = m.lengthBytesUTF8(code) + 1, ptr = m._malloc(n);
      m.stringToUTF8(code, ptr, n); m._rbx_exec_script(ptr); m._free(ptr); }, meta.pin);
    await p.waitForTimeout((+secs || 16) * 1000);
    const url = await p.evaluate(() => { // read back via drawImage-free readPixels, flip rows
      const c = document.getElementById('canvas'), gl = c.getContext('webgl2') || c.getContext('webgl');
      const w = c.width, h = c.height, a = new Uint8Array(w * h * 4); gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, a);
      const o = document.createElement('canvas'); o.width = w; o.height = h; const x = o.getContext('2d'), im = x.createImageData(w, h);
      for (let y = 0; y < h; y++) for (let i = 0; i < w * 4; i++) im.data[y * w * 4 + i] = (i % 4 === 3) ? 255 : a[(h - 1 - y) * w * 4 + i];
      x.putImageData(im, 0, 0); return o.toDataURL('image/png'); });
    fs.writeFileSync(outPng, Buffer.from(url.split(',')[1], 'base64'));
    if (errs.length) console.log('PAGEERRORS', errs.slice(0, 3).join(' | '));
    console.log('SHOT', outPng);
  } finally { await b.close(); server.close(); }
})();
