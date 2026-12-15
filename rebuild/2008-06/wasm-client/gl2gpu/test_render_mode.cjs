// Try the GL2GPU render mode on the real page: sets Settings > Shaders >
// Render mode = gl2gpu in localStorage, loads the game, screenshots and dumps
// console errors. Usage: node test_render_mode.cjs [mode] [slug] [outPng]
const path = require('path');
const fs = require('fs');
const ROOT = path.resolve(__dirname, '../../../..');
const BASE = process.env.BANLAND_BASE || 'http://127.0.0.1:8795';
const MODE = process.argv[2] || 'gl2gpu';
const SLUG = process.argv[3] || 'ragdoll_simulator';
const OUT = process.argv[4] || path.join(__dirname, 'out_' + MODE + '.png');
(async () => {
  let pw = null;
  for (const p of [process.env.PLAYWRIGHT_PATH,
    path.join(ROOT, 'work/codejock-wasm/browser-test/node_modules/playwright'), 'playwright'].filter(Boolean)) {
    try { pw = require(p); break; } catch (e) {}
  }
  if (!pw) throw new Error('playwright not found');
  const browser = await pw.chromium.launch({
    executablePath: process.env.EDGE_PATH || 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe',
    headless: true,
    args: ['--enable-unsafe-webgpu', '--enable-features=Vulkan,WebGPUDeveloperFeatures'] });
  const page = await browser.newPage({ viewport: { width: 1280, height: 900 } });
  const logs = [];
  page.on('console', m => logs.push(`[console.${m.type()}] ${m.text()}`));
  page.on('pageerror', e => logs.push(`[pageerror] ${e.message}${e.stack ? '\n' + e.stack : ''}`));
  page.on('response', r => { if (r.status() >= 400) logs.push(`[http ${r.status()}] ${r.url()}`); });
  // Debug runs of the experimental engine keep the crash visible (the page's
  // auto-fallback is disabled for this tab session via its marker).
  if (process.env.ENGINE === 'webgpu' && process.env.KEEP_CRASH)
    await page.addInitScript(() => sessionStorage.setItem('rc2008.webgpuFallback', '1'));
  await page.goto(BASE + '/', { waitUntil: 'load', timeout: 60000 });
  // set the render mode then open the game (reload happens on toggle, so set directly)
  await page.evaluate(({ m, eng }) => {
    const s = JSON.parse(localStorage.getItem('rc2008.settings') || '{}');
    s.renderMode = m; s.engineBackend = eng || 'webgl';
    localStorage.setItem('rc2008.settings', JSON.stringify(s));
  }, { m: MODE, eng: process.env.ENGINE });
  await page.goto(BASE + '/' + SLUG, { waitUntil: 'load', timeout: 60000 });
  await page.waitForTimeout(25000);
  const probe = await page.evaluate(() => {
    const p = window.__glproxy;
    if (!p) return 'no proxy';
    const out = {};
    const tryit = (k, f) => { try { out[k] = f(); } catch (e) { out[k] = 'THROW: ' + e.message; } };
    tryit('isWebGL', () => p instanceof WebGLRenderingContext);
    tryit('version', () => p.getParameter(p.VERSION));
    tryit('ext_vao', () => String(p.getExtension('OES_vertex_array_object')));
    tryit('ext_dbg', () => String(p.getExtension('WEBGL_debug_renderer_info')));
    tryit('attrs', () => JSON.stringify(p.getContextAttributes()));
    tryit('hasCanvas', () => !!(p.canvas && p.canvas.id));
    tryit('createBuffer', () => String(p.createBuffer()));
    return JSON.stringify(out);
  }).catch((e) => 'probe failed: ' + e.message);
  logs.push('[probe] ' + probe);
  const status = await page.evaluate(() => {
    const el = document.getElementById('status');
    let eng = '?'; try { eng = JSON.parse(localStorage.getItem('rc2008.settings') || '{}').engineBackend || 'webgl'; } catch (e) {}
    return (el ? el.textContent : '') + ' [stored engineBackend=' + eng + ']';
  }).catch(() => '');
  fs.mkdirSync(path.dirname(OUT), { recursive: true });
  await page.screenshot({ path: OUT, type: 'png', timeout: 180000 });
  console.log('mode:', MODE, '| #status:', status);
  console.log('screenshot:', OUT, fs.statSync(OUT).size, 'bytes');
  const logPath = OUT.replace(/\.png$/, '') + '.log';
  fs.writeFileSync(logPath, logs.join('\n') + '\n');
  console.log('--- logs (full dump:', logPath, logs.length, 'lines) ---');
  for (const l of logs.slice(0, 60)) console.log(l);
  if (!logs.length) console.log('(none)');
  await browser.close();
})().catch(e => { console.error('FAILED:', e && e.stack || e); process.exit(1); });
