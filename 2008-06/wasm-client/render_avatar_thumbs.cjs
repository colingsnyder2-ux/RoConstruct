// Render a transparent thumbnail per avatar catalog item with the page's own WebGL character viewer (avatar3d.js), the same
// drawing the avatar modal's 3D preview uses. No engine boot: the viewer runs on a blank page on the served build's origin and
// fetches the item files (avatar/charcustom/..., assets/N) exactly as index.html does. Alpha comes straight from the canvas.
// Output: work/wasm-client/avatar-thumbs/<kind>/<id>.png (only missing ones unless --force); then re-run
// `python stage_avatar_assets.py <dist>` to publish them into <dist>/avatar-thumbs and the catalog.
// usage: node render_avatar_thumbs.cjs <served-build-url> <dist> [kind [onlySubstring]] [--force]
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const fs = require('fs'), path = require('path');
const args = process.argv.slice(2).filter((a) => a !== '--force'), force = process.argv.includes('--force');
const [url, dist, kindOnly = '', only = ''] = args;
const OUT = process.env.THUMB_OUT || path.resolve(__dirname, '../../../work/wasm-client/avatar-thumbs');
const SIZE = 128, SS = 2;   // rendered at SIZE*SS, box-downscaled by the browser

(async () => {
  const cat = JSON.parse(fs.readFileSync(path.join(dist, 'avatar_catalog.json'), 'utf8'));
  const jobs = [];
  for (const [kind, items] of Object.entries(cat)) if (kind !== 'brickcolors' && (!kindOnly || kind === kindOnly))
    for (const it of items) if ((!only || it.id.includes(only)) && (force || !fs.existsSync(path.join(OUT, kind, it.id + '.png')))) jobs.push({ kind, it });
  console.log('jobs', jobs.length);
  const br = await chromium.launch({ executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', headless: true, args: ['--use-gl=angle', '--use-angle=d3d11', '--enable-gpu'] });
  const p = await br.newPage({ viewport: { width: 400, height: 400 }, deviceScaleFactor: 1 });
  p.on('pageerror', (e) => console.log('PAGEERROR', (e.message || '').split('\n')[0]));
  await p.goto(new URL('avatar_catalog.json', url).href);
  await p.evaluate(() => { document.documentElement.innerHTML = '<body style="margin:0"></body>'; });
  await p.addScriptTag({ content: fs.readFileSync(path.join(__dirname, 'avatar3d.js'), 'utf8') });
  const tex = (n) => 'data:image/png;base64,' + fs.readFileSync(path.resolve(__dirname, '../../../work/wasm-client/content-stage/textures', n)).toString('base64');
  await p.evaluate(([S, face, surfaces, bc]) => {
    const c = document.createElement('canvas'); c.width = c.height = S; c.style.width = c.style.height = S + 'px'; document.body.append(c);
    const v = window.__v = AV3D.create(c, { noInput: true, preserve: true, fixedSize: true, dpr: 1, defaultFace: face, surfaces, bevel: true });   // Bevels On: the client default
    v.setBrickHex((n) => (bc.find((b) => b.n === n) || { rgb: '#a3a2a5' }).rgb);
    v.setColors(['#f5cd30', '#a3a2a5', '#a3a2a5', '#a3a2a5', '#a3a2a5', '#a3a2a5']);   // mannequin: Medium stone grey, Bright yellow head
  }, [SIZE * SS, tex('face.png'), tex('Surfaces.png'), cat.brickcolors || []]);
  await p.waitForTimeout(300);   // Surfaces.png decode
  let ok = 0;
  for (const { kind, it } of jobs) {
    try {
      const b64 = await p.evaluate(async ([kind, it, SIZE]) => {
        const v = window.__v;
        if (!await v.renderItem(kind, it)) return null;
        const o = document.createElement('canvas'); o.width = o.height = SIZE;
        const x = o.getContext('2d'); x.imageSmoothingQuality = 'high'; x.drawImage(v.canvas, 0, 0, SIZE, SIZE);
        const d = x.getImageData(0, 0, SIZE, SIZE).data;
        let n = 0; for (let i = 3; i < d.length; i += 4) if (d[i] > 20) n++;
        if (n < 40) return null;   // nothing drawn (missing mesh/texture): no thumbnail rather than an empty one
        return o.toDataURL('image/png').split(',')[1];
      }, [kind, it, SIZE]);
      if (!b64) { console.log('EMPTY', kind, it.id); continue; }
      fs.mkdirSync(path.join(OUT, kind), { recursive: true });
      fs.writeFileSync(path.join(OUT, kind, it.id + '.png'), Buffer.from(b64, 'base64'));
      if (++ok % 100 === 0) console.log('thumbs', ok);
    } catch (e) { console.log('FAIL', kind, it.id, (e.message || '').split('\n')[0]); }
  }
  console.log('done', ok, '/', jobs.length);
  await br.close();
})();
