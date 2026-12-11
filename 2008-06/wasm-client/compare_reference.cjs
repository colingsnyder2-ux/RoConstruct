// Pixel comparison of the browser client against a capture of the original 2008 client
// (capture_original_reference.py). Same map, same Play Solo script, same pinned camera, same view size.
// usage: node compare_reference.cjs [reference.png] [seconds]
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const http = require('http');
const fs = require('fs');
const path = require('path');

const root = path.resolve(__dirname, '../../..');
const distDir = path.join(root, 'work/wasm-client/browser-build');
const refPng = path.resolve(process.argv[2] || path.join(root, 'work/wasm-client/reference/crossroads-mode4.png'));
const refMeta = JSON.parse(fs.readFileSync(refPng.replace(/\.png$/, '.json'), 'utf8'));
const seconds = +(process.argv[3] || 16);
const [W, H] = refMeta.view;
const camera = refMeta.camera;
const mime = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm', '.json': 'application/json', '.png': 'image/png' };

const server = http.createServer((req, res) => {
  const rel = (req.url || '/').split('?')[0];
  const file = rel === '/__ref.png' ? refPng : path.join(distDir, rel === '/' ? 'index.html' : rel);
  if (!fs.existsSync(file) || fs.statSync(file).isDirectory()) { res.writeHead(404); res.end(); return; }
  res.writeHead(200, { 'Content-Type': mime[path.extname(file)] || 'application/octet-stream' });
  fs.createReadStream(file).pipe(res);
});

(async () => {
  await new Promise(r => server.listen(0, '127.0.0.1', r));
  const browser = await chromium.launch({
    executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe',
    headless: true,
    args: process.env.ROC_GPU ? [] : ['--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'],
  });
  try {
    const page = await browser.newPage({ viewport: { width: W, height: H } });
    const errors = [];
    const logs = [];
    page.on('pageerror', e => errors.push(e.message));
    page.on('console', m => logs.push(m.text()));
    // Debug only: ROC_FORCE_MIN_FILTER=<GLenum> overrides every TEXTURE_MIN_FILTER (bisects mip/LOD artifacts).
    if (process.env.ROC_FORCE_MIN_FILTER) await page.addInitScript(v => {
      const P = WebGLRenderingContext.prototype, orig = P.texParameteri;
      P.texParameteri = function (t, p, x) { return orig.call(this, t, p, p === 0x2801 ? v : x); };
    }, +process.env.ROC_FORCE_MIN_FILTER);
    await page.goto(`http://127.0.0.1:${server.address().port}/`);
    await page.waitForFunction(() => window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready, { timeout: 60000 });
    await page.evaluate(code => {
      const m = window.__mod, n = m.lengthBytesUTF8(code) + 1, ptr = m._malloc(n);
      m.stringToUTF8(code, ptr, n); m._rbx_exec_script(ptr); m._free(ptr);
    }, process.env.ROC_PIN_SCRIPT || refMeta.pin || `local cam = workspace.CurrentCamera while true do cam.CoordinateFrame = ${camera} cam.Focus = CFrame.new(Vector3.new(0, 10, 0)) wait() end`);
    await page.waitForTimeout(1000);
    await page.evaluate(code => {
      const m = window.__mod, n = m.lengthBytesUTF8(code) + 1, ptr = m._malloc(n);
      m.stringToUTF8(code, ptr, n); m._rbx_exec_script(ptr); m._free(ptr);
    }, 'print("REF_CAMERA", tostring(workspace.CurrentCamera.CoordinateFrame.p), tostring(workspace.CurrentCamera.Focus.p), workspace.CurrentCamera.CameraType)');
    await page.waitForTimeout(seconds * 1000);
    const result = await page.evaluate(async ([W, H]) => {
      const c = document.getElementById('canvas');
      const gl = c.getContext('webgl2') || c.getContext('webgl');
      const ours = new Uint8Array(c.width * c.height * 4);
      gl.readPixels(0, 0, c.width, c.height, gl.RGBA, gl.UNSIGNED_BYTE, ours);
      const img = new Image(); img.src = '/__ref.png'; await img.decode();
      const rc = document.createElement('canvas'); rc.width = W; rc.height = H;
      const rctx = rc.getContext('2d'); rctx.drawImage(img, 0, 0);
      const ref = rctx.getImageData(0, 0, W, H).data;
      const out = rctx.createImageData(W, H), mine = rctx.createImageData(W, H);
      let exact = 0, near = 0, sum = 0;
      for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) {
        const r = (y * W + x) * 4, o = ((c.height - 1 - y) * c.width + x) * 4;   // GL rows are bottom-up
        let d = 0;
        for (let k = 0; k < 3; k++) {
          const a = x < c.width && y < c.height ? ours[o + k] : 0;
          mine.data[r + k] = a;
          d = Math.max(d, Math.abs(a - ref[r + k]));
        }
        mine.data[r + 3] = 255;
        sum += d; if (d === 0) exact++; if (d <= 8) near++;
        out.data[r] = out.data[r + 1] = out.data[r + 2] = Math.min(255, d * 4); out.data[r + 3] = 255;
      }
      const toPng = data => { rctx.putImageData(data, 0, 0); return rc.toDataURL('image/png'); };
      return { canvas: [c.width, c.height], exactPct: 100 * exact / (W * H), within8Pct: 100 * near / (W * H),
               meanMaxChannelDiff: sum / (W * H), diff: toPng(out), ours: toPng(mine) };
    }, [W, H]);
    const stem = refPng.replace(/\.png$/, '');
    fs.writeFileSync(stem + '-browser.png', Buffer.from(result.ours.split(',')[1], 'base64'));
    fs.writeFileSync(stem + '-diff.png', Buffer.from(result.diff.split(',')[1], 'base64'));
    delete result.ours; delete result.diff;
    console.log('COMPARE', JSON.stringify({ reference: path.basename(refPng), view: [W, H], ...result, errors: errors.slice(0, 3), log: logs.filter(l => /REF_CAMERA|error/i.test(l)).slice(0, 8) }));
  } finally {
    await browser.close();
    server.close();
  }
})();
