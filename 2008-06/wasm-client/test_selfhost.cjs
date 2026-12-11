// End-to-end check of browser self-hosting (Settings > Help host games): tab A hosts an empty game in a Worker, tab B joins it,
// both see each other move and chat, the games list says "Self hosted", closing A falls back to the Node server and B reconnects.
//   node test_selfhost.cjs [base=http://localhost:8863] [outdir]
// The page files come from this directory (index.html, host_worker.js, script_compat.js) over whatever build the server serves.
'use strict';
const { chromium } = require('C:/Users/colin/RoConstruct/work/codejock-wasm/browser-test/node_modules/playwright');
const fs = require('fs'), path = require('path');
const BASE = process.argv[2] || 'http://localhost:8863', OUT = process.argv[3] || __dirname;
const SRC = process.env.SELFHOST_SRC || __dirname;   // where script_compat.js is read from (a dev copy while testing)
const INDEX = process.env.SELFHOST_INDEX || path.join(__dirname, 'index.html');   // a page patched onto the served build's own index.html, when they differ
const GAME = 'games/2006/2006M_-_Crossroads.rbxl', TITLE = 'Crossroads';
const pages = [];
const fail = (m) => { for (const p of pages) { fs.writeFileSync(path.join(OUT, "selfhost-" + p.tag + ".log"), p.log.join("\n")); console.log(p.tag, "steps/s", p.sps.slice(-8).join(" "), p.log.slice(-3).join(" | ").slice(0, 400)); } console.log("SELFHOST_E2E_FAIL " + m); process.exit(1); };
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));

async function tab(b, name, host) {
  const ctx = await b.newContext({ viewport: { width: 1000, height: 700 } });
  await ctx.route((u) => u.origin === new URL(BASE).origin, (r) => {
    const req = r.request(), p = new URL(req.url()).pathname;
    if (req.resourceType() === 'document') return r.fulfill({ contentType: 'text/html', body: fs.readFileSync(INDEX) });
    if (p === '/host_worker.js') return r.fulfill({ contentType: 'text/javascript', body: fs.readFileSync(path.join(__dirname, 'host_worker.js')) });
    if (p === '/script_compat.js') return r.fulfill({ contentType: 'text/javascript', body: fs.readFileSync(path.join(SRC, 'script_compat.js')) });
    return r.continue();
  });
  await ctx.addInitScript((h) => { if (!localStorage['rc2008.settings']) localStorage['rc2008.settings'] = JSON.stringify({ helpHost: h }); }, host);
  const page = await ctx.newPage();
  page.log = []; page.sps = []; page.tag = name; pages.push(page);
  page.on('request', (r) => { if (r.url().endsWith('/selfhost/beat')) page.sps.push(JSON.parse(r.postData()).sps); });
  page.on('console', (m) => { const t = m.text(); page.log.push(t); if (/SELFHOST|\[e2e\]|error/i.test(t) && !/\[host\]/.test(t)) console.log(`[${name}] ${t.slice(0, 200)}`); });
  return page;
}
const waitLog = async (page, re, ms) => { for (const t = Date.now(); Date.now() - t < ms; await sleep(250)) { const m = page.log.find((x) => re.test(x)); if (m) return m; } return null; };
const lua = (page, code) => page.evaluate((c) => { const m = window.__mod, n = m.lengthBytesUTF8(c) + 1, p = m._malloc(n); m.stringToUTF8(c, p, n); m._rbx_exec_script(p); m._free(p); }, code);
const servers = async () => (await (await fetch(BASE + '/servers')).json()).find((s) => s.game === GAME);
async function card(page) {   // open the games list, search the game, return its card's text + button label
  await page.waitForFunction(() => window.__gamesRender, null, { timeout: 180000 });
  await page.evaluate((t) => { document.getElementById('gOpen').click(); const q = document.getElementById('gSearch'); q.value = t; q.dispatchEvent(new Event('input')); }, TITLE);
  for (let i = 0; i < 30; i++, await sleep(500)) {
    const c = await page.evaluate(() => { const c = [...document.querySelectorAll('#gGrid .card')].find((x) => x.querySelector('.ti').textContent === 'Crossroads'); return c && c.querySelectorAll('.bs button')[1] ? { text: c.innerText, btn: c.querySelectorAll('.bs button')[1].textContent } : null; });
    if (c && i >= 6) return c;
  }
  return null;
}
async function waitChar(page, ms) {   // the local player's character exists (joined and spawned)
  for (const t = Date.now(); Date.now() - t < ms; await sleep(2000)) {
    try { await lua(page, `print('[e2e] char ' .. tostring(game.Players.LocalPlayer ~= nil and game.Players.LocalPlayer.Character ~= nil) .. ' players ' .. #game.Players:GetChildren())`); } catch (e) {}
    if (page.log.some((x) => /\[e2e\] char true players/.test(x))) return page.log.filter((x) => /\[e2e\] char true/.test(x)).pop();
  }
  return null;
}
const pos = (page, tag) => lua(page, `for _, p in ipairs(game.Players:GetChildren()) do local t = p.Character and p.Character:FindFirstChild('Torso') print('[e2e] ${tag} ' .. p.Name .. ' ' .. (t and string.format('%d %d', t.Position.x, t.Position.z) or 'none')) end`);

(async () => {
  const b = await chromium.launch({ executablePath: 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', headless: true,
    args: ['--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader', '--disable-features=LocalNetworkAccessChecks,PrivateNetworkAccessChecks'] });
  if (await servers()) fail('a server already runs ' + GAME);
  const A = await tab(b, 'A', true), B = await tab(b, 'B', false);
  await A.goto(BASE + '/'); await waitLog(A, /ROCONSTRUCT_(READY|MAP)/, 60000);
  // label: Host server with the setting on, Play online with it off (live), Host server again
  const c1 = await card(A); if (!c1 || c1.btn !== 'Host server') fail('label with hosting on: ' + JSON.stringify(c1));
  await A.evaluate(() => { const o = document.getElementById('optHost'); o.checked = false; o.dispatchEvent(new Event('change')); });
  const off = await A.evaluate(() => [...document.querySelectorAll('#gGrid .card')].find((x) => x.querySelector('.ti').textContent === 'Crossroads').querySelectorAll('.bs button')[1].textContent);
  if (off !== 'Play online') fail('label with hosting off: ' + off);
  await A.evaluate(() => { const o = document.getElementById('optHost'); o.checked = true; o.dispatchEvent(new Event('change')); });
  console.log('labels ok: Host server / Play online / Host server');
  const url = await A.evaluate((g) => __gameUrl('play', g.replace(/^games\//, '').replace(/\.rbxl$/, '')), GAME);
  await A.goto(BASE + url, { waitUntil: 'commit' });
  if (!await waitLog(A, /ROCONSTRUCT_SELFHOST started/, 90000)) fail('host worker did not start');
  await sleep(15000);
  let s = await servers(); console.log('servers after host:', JSON.stringify(s)); if (!s || !s.self) fail('not self-hosted in /servers');
  await B.goto(BASE + '/'); await waitLog(B, /ROCONSTRUCT_(READY|MAP)/, 60000);
  const c2 = await card(B); console.log('B card:', JSON.stringify(c2)); if (!c2 || !/Self hosted/.test(c2.text) || c2.btn !== 'Join') fail('games list');
  await B.screenshot({ path: path.join(OUT, 'selfhost-games-list.png') });
  await B.goto(BASE + url, { waitUntil: 'commit' });
  if (!await waitChar(B, 120000)) fail('B did not join');
  await sleep(3000);
  console.log('host steps/s:', A.sps.slice(-12).join(' '));
  await lua(B, `for _, p in ipairs(game.Players:GetChildren()) do p.Chatted:connect(function(m) print('[e2e] chat ' .. p.Name .. ': ' .. m) end) end`);
  await pos(A, 'A0'); await pos(B, 'B0');
  await lua(A, `local c = game.Players.LocalPlayer.Character c:MoveTo(c.Torso.Position + Vector3.new(30, 0, 0))`);
  await lua(B, `local c = game.Players.LocalPlayer.Character c:MoveTo(c.Torso.Position + Vector3.new(0, 0, 30))`);
  await lua(A, `game:GetService('Players'):Chat('hello from the host')`);
  await sleep(4000);
  await pos(A, 'A1'); await pos(B, 'B1');
  await sleep(500);
  const P = (pg, tag) => Object.fromEntries(pg.log.filter((x) => x.includes('[e2e] ' + tag + ' ')).map((x) => x.split('[e2e] ' + tag + ' ')[1].split(' ')).map((a) => [a.slice(0, -2).join(' '), a.slice(-2).map(Number)]));
  const a0 = P(A, 'A0'), a1 = P(A, 'A1'), b0 = P(B, 'B0'), b1 = P(B, 'B1');
  console.log('A sees', JSON.stringify(a0), '->', JSON.stringify(a1)); console.log('B sees', JSON.stringify(b0), '->', JSON.stringify(b1));
  const moved = (x, y) => Object.keys(y).filter((k) => x[k] && y[k] && Math.hypot(y[k][0] - x[k][0], y[k][1] - x[k][1]) > 15);
  if (Object.keys(a1).length < 2 || Object.keys(b1).length < 2) fail('players do not see each other');
  if (moved(a0, a1).length < 2 || moved(b0, b1).length < 2) fail('movement not seen by both');
  if (!await waitLog(B, /\[e2e\] chat .*hello from the host/, 5000)) fail('chat not received');
  await A.screenshot({ path: path.join(OUT, 'selfhost-host.png') }); await B.screenshot({ path: path.join(OUT, 'selfhost-joiner.png') });
  // the host leaves: the Node server takes over, B reconnects
  B.log.length = 0;
  await A.context().close();
  if (!await waitLog(B, /ROCONSTRUCT_SELFHOST host left/, 20000)) fail('joiner did not notice the host leaving');
  for (const t = Date.now(); Date.now() - t < 90000 && !((s = await servers()) && !s.self); await sleep(1000));
  console.log('servers after fallback:', JSON.stringify(s)); if (!s || s.self) fail('no Node fallback server');
  B.log.length = 0;
  const fin = await waitChar(B, 120000); console.log('after reconnect:', fin);
  await B.screenshot({ path: path.join(OUT, 'selfhost-fallback.png') });
  if (!fin) fail('B has no character on the fallback server');
  await b.close();
  console.log('SELFHOST_E2E_PASS');
})().catch((e) => fail(e && e.stack || e));
