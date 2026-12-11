// End-to-end headless Microsoft Edge test for the 2008 Roblox WebAssembly client.
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const http = require('http');
const fs = require('fs');
const path = require('path');

const distDir = path.resolve(__dirname, '../../../work/wasm-client/browser-build');
const mimeTypes = {
  '.html': 'text/html; charset=utf-8',
  '.js': 'text/javascript; charset=utf-8',
  '.wasm': 'application/wasm',
  '.data': 'application/octet-stream',
  '.json': 'application/json; charset=utf-8',
  '.rbxl': 'application/xml; charset=utf-8',
};

let assetMisses = 0;
const server = http.createServer((req, res) => {
  const rel = (req.url || '/').split('?')[0];
  // Optional serve.py endpoints (tix ledger, uploads list): answered empty so a plain static server stays free of 404 console errors.
  if (rel === '/tix' || rel === '/tix/claim' || rel === '/name' || rel === '/uploads' || rel === '/teamcreate/list') { res.writeHead(200, { 'Content-Type': 'application/json' }); res.end(rel === '/uploads' || rel === '/teamcreate/list' ? '[]' : '{}'); return; }
  const filePath = path.join(distDir, rel === '/' ? 'index.html' : rel);
  if (!filePath.startsWith(distDir) || !fs.existsSync(filePath) || fs.statSync(filePath).isDirectory()) {
    if (/^\/(assets|rbxasset|scripts)\/\d+(?:\.lua)?$/.test(rel)) assetMisses++; else console.log('404 ' + rel);
    res.writeHead(404); res.end('Not found'); return;
  }
  const ext = path.extname(filePath);
  res.writeHead(200, { 'Content-Type': mimeTypes[ext] || 'application/octet-stream' });
  fs.createReadStream(filePath).pipe(res);
});

(async () => {
  let browser;
  try {
    await new Promise(resolve => server.listen(0, '127.0.0.1', resolve));
    const port = server.address().port;
    browser = await chromium.launch({
      executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe',
      headless: true,
      args: ['--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'],
    });
    const page = await browser.newPage({ viewport: { width: 1280, height: 720 } });
    const errors = [];
    const logs = globalThis.__logs = [];
    page.on('pageerror', e => errors.push('pageerror: ' + (e.stack || e.message)));
    page.on('console', msg => {
      logs.push(msg.type() + ': ' + msg.text());
      // A place asset that is not cached (assets/<id>, then rbxasset/<id>) is optional: the page falls back without it.
      if (msg.type() === 'error' && /^Failed to load resource: .*404/.test(msg.text()) && assetMisses > 0) { assetMisses--; return; }
      if (msg.type() === 'error' && !msg.text().startsWith('WARNING: using emscripten GL emulation')) {
        errors.push('console.error: ' + msg.text());
      }
    });

    if (process.env.ROC_GL_SEQ) await page.addInitScript(e => { window.__ROC_GL_SEQ = true; window.__ROC_GL_ERR = e; }, !!process.env.ROC_GL_ERR);
    if (process.env.ROC_GL_TRACE) await page.addInitScript(() => {
      // Debug probe: tally WebGL texture-filter/mipmap/capability calls (window.__GL_TRACE).
      const t = window.__GL_TRACE = {};
      const P = WebGLRenderingContext.prototype;
      const tally = k => { t[k] = (t[k] || 0) + 1; };
      for (const name of ['texParameteri', 'generateMipmap', 'disable', 'enable', 'hint', 'bindFramebuffer', 'framebufferTexture2D', 'checkFramebufferStatus', 'copyTexSubImage2D', 'viewport', 'polygonOffset', 'depthFunc', 'depthMask']) {
        const orig = P[name];
        P[name] = function (...a) { tally(name + '(' + a.map(x => '0x' + Number(x).toString(16)).join(',') + ')'); return orig.apply(this, a); };
      }
      if (window.__ROC_GL_SEQ) {
        const ring = window.__GL_SEQ = []; let dumped = 0;
        for (const name of Object.getOwnPropertyNames(P)) {
          const d = Object.getOwnPropertyDescriptor(P, name);
          if (typeof d.value !== 'function' || name === 'getError') continue;
          const orig = d.value;
          P[name] = function (...a) {
            const r = orig.apply(this, a);
            const ge = window.__ROC_GL_ERR ? P.getError.call(this) : 0;
            ring.push((ge ? '!!0x' + ge.toString(16) + ' ' : '') + name + '(' + a.map(x => typeof x === 'number' ? '0x' + x.toString(16) : (x && x.constructor ? x.constructor.name : String(x))).join(',') + ')' + (name === 'checkFramebufferStatus' ? '=0x' + r.toString(16) : ''));
            if (ring.length > 400) ring.shift();
            if (name === 'bindFramebuffer') window.__ROC_FB = a[1];
            if (name === 'generateMipmap' && window.__ROC_FB && dumped++ === 3) window.__GL_SEQ_DUMP = ring.slice();
            return r;
          };
        }
      }
      for (const name of ['texImage2D', 'texSubImage2D']) {
        const orig = P[name];
        P[name] = function (...a) {
          const w = name === 'texImage2D' ? a[3] : a[4], h = name === 'texImage2D' ? a[4] : a[5], px = a[a.length - 1];
          let tag = '';
          if (a[1] === 0 && w === 128 && h === 128 && !(px && px.length)) tag = ' NODATA fmt=0x' + Number(a[a.length - 3]).toString(16) + ' type=0x' + Number(a[a.length - 2]).toString(16) + ' px=' + (px === null ? 'null' : typeof px + ':' + (px && px.constructor && px.constructor.name));
          if (a[1] === 0 && w === 128 && h === 128 && px && px.length) {
            const st = px.length / 16384; let al = 0, nz = 0; for (let i = 0; i < px.length; i += st) { al += st === 4 ? px[i + 3] : 255; nz += px[i] + px[i + 1] + px[i + 2]; }
            tag = ' fmt=0x' + a[a.length - 3].toString(16) + ' type=0x' + a[a.length - 2].toString(16) + ' bpp=' + st + ' alpha=' + Math.round(al / 16384) + ' rgb=' + Math.round(nz / 16384);
          }
          if (px && px.length && ((w === 2048 && h === 256) || (w === 64 && h === 8) || (w === 256 && h === 32))) {
            window.__ATLAS = window.__ATLAS || {};
            window.__ATLAS[name + ':' + a[1] + ':' + w + 'x' + h + ':' + a[a.length - 3].toString(16) + ':' + a[a.length - 2].toString(16)] = Array.from(px.subarray ? px.subarray(0, w * h * 4) : px);
          }
          tally(name + ' level=' + a[1] + (a.length > 6 ? ' ' + w + 'x' + h : '') + tag); return orig.apply(this, a);
        };
      }
    });
    await page.goto(`http://127.0.0.1:${port}/`, { waitUntil: 'domcontentloaded' });
    try {
      // Fail fast: a page error during startup ends the wait at once instead of after the 25 s timeout.
      await Promise.race([
        page.waitForFunction(() => window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready, { timeout: 25000 }),
        new Promise((_, reject) => page.once('pageerror', e => reject(e))),
      ]);
    } catch (waitErr) {
      if (errors.length) console.error('Captured browser errors:\n' + errors.join('\n'));
      console.error('Heap/script logs:\n' + logs.filter(l => l.includes('[insEdge') || l.includes('[frame')).slice(0, 20).join('\n'));
      throw waitErr;
    }
    const state1 = await page.evaluate(() => window.__ROCONSTRUCT_STATE);
    console.log('Crossroads loaded:', JSON.stringify(state1));

    // Step frames so Play Solo character lands on Crossroads SpawnLocation, then test WASD movement.
    await page.evaluate(() => new Promise(r => {
      let n = 20;
      const tick = () => (--n > 0 ? requestAnimationFrame(tick) : r());
      requestAnimationFrame(tick);
    }));
    await page.keyboard.down('KeyW');
    await page.evaluate(() => new Promise(r => {
      let n = 15;
      const tick = () => (--n > 0 ? requestAnimationFrame(tick) : r());
      requestAnimationFrame(tick);
    }));
    await page.keyboard.up('KeyW');

    // Query live DataModel through real RBX::ScriptContext::executeInNewThread.
    const scOk = await page.evaluate(() => {
      const m = window.__mod;
      const code = [
        'local p = game:GetService("Players").LocalPlayer',
        'local c = p and p.Character',
        'local t = c and c:FindFirstChild("Torso")',
        'local cam = game.Workspace.CurrentCamera',
        'print("PLAYSOLO_CHECK", p and p.Name, c and c.Name, t and tostring(t.Position), "CAM", cam and tostring(cam.CoordinateFrame.p), "FOCUS", cam and tostring(cam.Focus.p))',
      ].join('\n');
      const n = m.lengthBytesUTF8(code) + 1;
      const ptr = m._malloc(n);
      m.stringToUTF8(code, ptr, n);
      const ok = m._rbx_exec_script(ptr);
      m._free(ptr);
      return ok;
    });
    console.log('ScriptContext exec ok:', scOk);
    await page.evaluate(() => new Promise(r => requestAnimationFrame(r)));
    console.log('FRAME logs:', logs.filter(l => l.includes('[frame')));

    // Verify Ogre 1.4.5 WebGL2 canvas has real multi-colored rendered geometry.
    const colorStats = await page.evaluate(() => {
      const c = document.getElementById('canvas');
      const gl = c.getContext('webgl2') || c.getContext('webgl');
      if (!gl) return { w: c.width, h: c.height, noGl: true };
      const w = c.width, h = c.height;
      const px = new Uint8Array(w * h * 4);
      gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, px);
      const buckets = new Set();
      let nonSky = 0;
      for (let i = 0; i < px.length; i += 64) {
        const r = px[i], g = px[i + 1], b = px[i + 2];
        if (Math.abs(r - 125) > 12 || Math.abs(g - 184) > 12 || Math.abs(b - 250) > 12) nonSky++;
        buckets.add(`${r >> 4},${g >> 4},${b >> 4}`);
      }
      return { w, h, distinctBuckets: buckets.size, nonSkySamples: nonSky };
    });
    console.log('Ogre 1.4.5 render check:', JSON.stringify(colorStats));
    if (process.env.ROC_GL_TRACE) require('fs').writeFileSync(process.env.ROC_GL_TRACE, JSON.stringify(await page.evaluate(() => window.__ATLAS || {})));
    if (process.env.ROC_GL_SEQ) console.log('GL_SEQ\n' + (await page.evaluate(() => (window.__GL_SEQ_DUMP || ['no dump; ring=' + (window.__GL_SEQ ? window.__GL_SEQ.length : 'none')]))).join('\n'));
    if (process.env.ROC_GL_TRACE) console.log('GL_TRACE ' + JSON.stringify(await page.evaluate(() => window.__GL_TRACE), null, 1));
    if (process.env.ROC_LOG_GREP) {
      const re = new RegExp(process.env.ROC_LOG_GREP, 'i');
      console.log('LOG_GREP:\n' + logs.filter(l => re.test(l)).slice(0, +(process.env.ROC_LOG_MAX || 200)).join('\n'));
    }
    const shotPath = path.join(distDir, 'playsolo-verify.png');
    await page.screenshot({ path: shotPath });
    console.log('Saved screenshot:', shotPath);
    console.log('Recent logs:\n' + logs.slice(-25).join('\n'));
    if (process.env.ROC_LOG_GREP) console.log(logs.filter(l => l.includes(process.env.ROC_LOG_GREP)).join('\n'));
    if (errors.length) console.error('Browser errors:\n' + errors.join('\n'));

    if (colorStats.distinctBuckets < 5 || colorStats.nonSkySamples < 50) {
      throw new Error('Ogre WebGL2 canvas appears blank: ' + JSON.stringify(colorStats));
    }

    if (errors.length) throw new Error('Browser errors:\n' + errors.join('\n'));
    console.log('BROWSER_CLIENT_VERIFY_PASS');
  } catch (e) {
    console.error(e);
    if (globalThis.__logs) console.error('Last logs:\n' + globalThis.__logs.slice(-25).join('\n'));
    process.exitCode = 1;
  } finally {
    if (browser) await browser.close();
    if (server.closeAllConnections) server.closeAllConnections();
    server.close();
    process.exit(process.exitCode || 0);
  }
})();
