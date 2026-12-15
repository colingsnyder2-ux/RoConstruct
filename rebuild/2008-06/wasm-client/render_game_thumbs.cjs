// Render a real thumbnail per staged game with our own engine, like the 2008 Studio view: Studio edit mode (no player,
// no HUD), the place's saved camera, page UI hidden, WebGL canvas only, saved Player characters removed, downscaled 320x180. Cache: work/wasm-client/games-thumbs/<games/...rbxl>.png (only missing ones are rendered).
// usage: node render_game_thumbs.cjs <url> <dist> [shard nshards [onlySubstring]]   then re-run stage_games.py to publish thumbs into <dist>.
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const fs = require('fs'), path = require('path');
const [url, dist, shard = 0, n = 1, only = ''] = [process.argv[2], process.argv[3], +process.argv[4] || 0, +process.argv[5] || 1, process.argv[6] || ''];
// Names of saved Players and of the Models their Character refs point at (a saved player's body is not place content).
function playerNames(file) {
  const t = fs.readFileSync(path.join(dist, file), 'latin1'), names = new Set();
  const nameAfter = (i) => { const m = /<string name="Name">([^<]*)<\/string>/.exec(t.slice(i, i + 4000)); return m && m[1]; };
  for (let i = t.indexOf('<Item class="Player"'); i >= 0; i = t.indexOf('<Item class="Player"', i + 1)) {
    const pn = nameAfter(i); if (pn) names.add(pn);
    const ref = /<Ref name="Character">([^<]+)<\/Ref>/.exec(t.slice(i, i + 4000));
    if (ref) { const j = t.indexOf('referent="' + ref[1] + '"'); if (j >= 0) { const cn = nameAfter(j); if (cn) names.add(cn); } }
  }
  return [...names];
}
const CACHE = process.env.THUMB_CACHE || path.resolve(__dirname, '../../../work/wasm-client/games-thumbs');

// Saved camera stays as the file has it (sky-heavy shots are fine). Place GUIs are removed for the capture; the engine's own
// 2D HUD is switched off with rbx_set_render2d(0).
const GUI_LUA = `
local gone = { ScreenGui = true, BillboardGui = true, SurfaceGui = true, Message = true, Hint = true, Frame = true, TextLabel = true, TextButton = true, TextBox = true, ImageLabel = true, ImageButton = true, GuiMain = true, Handles = true, SelectionBox = true }
local function sweep(o)
  for _, c in ipairs(o:GetChildren()) do
    if gone[c.ClassName] then c.Parent = nil else sweep(c) end
  end
end
for _, n in ipairs({ "Workspace", "StarterGui", "Players", "Lighting", "StarterPack", "Teams" }) do
  local ok, svc = pcall(function() return game:GetService(n) end)
  if ok and svc then sweep(svc) end
end
`;
(async () => {
  const br = await chromium.launch({ executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', headless: true, args: ['--use-gl=angle', '--use-angle=d3d11', '--enable-gpu'] });
  // THUMB_FILE=<games/...rbxl>: serve.py renders one upload / Team Create place (not in games.json) after it is saved
  const games = process.env.THUMB_FILE ? [{ file: process.env.THUMB_FILE, supported: true }]
    : JSON.parse(fs.readFileSync(path.join(dist, 'games.json'), 'utf8')).filter(g => g.supported && g.file.includes(only)).filter((g, i) => i % n === shard);
  if (process.env.REVERSE) games.reverse();   // a second worker set can start from the other end; finished outputs are skipped
  let p = null, errs = [], camNote = '';
  const FAILS = path.resolve(__dirname, '../../../work/wasm-client/games-load-fail.jsonl');   // load errors seen while rendering: input to games-hidden.json
  const fresh = async () => {
    if (p) await p.close().catch(() => {});
    p = await br.newPage({ viewport: { width: 1280, height: 720 } });
    errs = [];
    p.on('pageerror', e => errs.push('PAGEERROR ' + (e.message || '').split('\n')[0]));
    p.on('console', m => { if (/THUMBCAM/.test(m.text())) camNote = m.text().replace(/^.*THUMBCAM /, '');
      const t = m.text(); if ((m.type() === 'error' && !/Failed to load resource/.test(t)) || /Aborted|RuntimeError|Crash logged/.test(t)) errs.push(t.split('\n')[0].slice(0, 200)); });
    await p.goto(url, { waitUntil: 'domcontentloaded' });
    await p.waitForFunction(() => window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready, null, { timeout: 120000 });
    await p.addStyleTag({ content: '#gear,#gBtn,#fps,#menu,#games,#tixBadge,#tixToast,#avModal,#loading,#chat,#touch,#crashBanner,#studio{display:none!important}' });
  };
  await fresh();
  let count = 0;
  for (const g of games) {
    const out = path.join(CACHE, g.file + '.png');
    if (fs.existsSync(out)) continue;
    errs = [];
    if (++count % 20 === 0) await fresh();   // a page that has loaded many places slows down and fails
    try {
      const names = playerNames(g.file);
      // loadMapUrl(..., true) = fromStudio: keeps play-solo off, so no player character is in the shot.
      await Promise.race([p.evaluate(async (u) => { window.__mod._rbx_set_play_solo(0); await window.__loadMapUrl(u, 'thumb', true); }, encodeURI(g.file)), new Promise((_, rj) => setTimeout(() => rj(new Error('timeout')), 90000))]);
      await p.evaluate((l) => { const m = window.__mod; if (m._rbx_set_render2d) m._rbx_set_render2d(0); const n = m.lengthBytesUTF8(l) + 1, q = m._malloc(n); m.stringToUTF8(l, q, n); m._rbx_exec_script(q); m._free(q); }, GUI_LUA);
      if (names.length) await p.evaluate((ns) => {   // Lua: destroy Workspace Models with a Humanoid named like a saved Player
        const lua = 'local names = {' + ns.map(x => '[' + JSON.stringify(x) + ']=true').join(',') + '}; ' +
          'for _, m in ipairs(game.Workspace:GetChildren()) do if names[m.Name] and m:FindFirstChild("Humanoid") then m.Parent = nil end end';
        const m = window.__mod, n = m.lengthBytesUTF8(lua) + 1, ptr = m._malloc(n); m.stringToUTF8(lua, ptr, n); m._rbx_exec_script(ptr); m._free(ptr);
      }, names);
      await p.waitForTimeout(3500);
      // A page crash (window.__reportCrash) is a failed load even when nothing reached the console as an error.
      const crash = await p.evaluate(() => { const b = document.getElementById('crashBanner'); return b ? b.textContent : ''; });
      if (crash) errs.push(crash.slice(0, 200));
      if (errs.length) throw new Error(errs[0]);
      const png = await p.locator('#canvas').screenshot();
      const small = await p.evaluate(async (b64) => {   // downscale in-page with a 2d canvas
        const im = new Image(); im.src = 'data:image/png;base64,' + b64; await im.decode();
        const c = document.createElement('canvas'); c.width = 320; c.height = 180;
        const g2 = c.getContext('2d'); g2.imageSmoothingQuality = 'high'; g2.drawImage(im, 0, 0, 320, 180);
        return c.toDataURL('image/png').split(',')[1];
      }, png.toString('base64'));
      fs.mkdirSync(path.dirname(out), { recursive: true });
      fs.writeFileSync(out.replace(/\.png$/, '.lg.png'), png);   // full 1280x720 for the game page
      fs.writeFileSync(out, Buffer.from(small, 'base64'));
      console.log('thumb', g.file);
    } catch (e) { console.log('FAIL', g.file, (e.message || '').split('\n')[0]); await fresh().catch(() => {}); }
  }
  await br.close();
})();
