// Rocket tool check: solo crossroads, select the Rocket HopperBin (Active),
// click to fire, and report whether a new rocket part / Explosion appears.
// Optional arg: build directory to test (default stable-build).
'use strict';
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const http = require('http');
const fs = require('fs');
const path = require('path');
const ROOT = path.resolve(__dirname, '../../..');
const BUILD = process.argv[2] ? path.resolve(process.argv[2]) : path.join(ROOT, 'work/wasm-client/stable-build');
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
    const lines = [];
    page.on('console', msg => { const t = msg.text(); lines.push(t); if (/\[RKT/.test(t)) console.log('PAGE>', t); });
    await page.goto(`http://127.0.0.1:${webPort}/solo/crossroads`);
    for (let i = 0; i < 60; i++) {
      if (await page.evaluate(() => !!(window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready)).catch(() => false)) break;
      await sleep(1000);
    }
    const run = code => page.evaluate(code => { const m = window.__mod, p = m._malloc(m.lengthBytesUTF8(code) + 1); m.stringToUTF8(code, p, m.lengthBytesUTF8(code) + 1); const r = m._rbx_exec_script(p); m._free(p); return r; }, code);
    for (let i = 0; i < 60; i++) { await run("pcall(function() local c=game.Players.LocalPlayer.Character if c and c:FindFirstChild('Torso') then print('[RKTREADY]') end end)"); if (lines.some(l => l.includes('[RKTREADY]'))) break; await sleep(1000); }
    const countLua = "local n=0 for _,c in ipairs(workspace:GetChildren()) do if c.className=='Explosion' or string.find(string.lower(c.Name),'rocket') then n=n+1 end end print('[RKTCOUNT] ' .. n) return n";
    const before = await run(countLua);
    await run("local bp=game.Players.LocalPlayer:FindFirstChild('Backpack') local tool=nil for _,c in ipairs(bp:GetChildren()) do if c.Name=='Rocket' then tool=c end end print('[RKTTOOL] ' .. tostring(tool) .. ' ' .. tostring(tool and tool.className)) if tool then local ok,err=pcall(function() tool.Active=true end) print('[RKTSELECT] ' .. tostring(ok) .. ' ' .. tostring(err)) wait(0.5) end");
    await page.locator('canvas').first().click({ timeout: 10000 }).catch(async () => { await page.mouse.click(400, 300); });
    await sleep(1500);
    await page.mouse.down(); await sleep(200); await page.mouse.up();
    await sleep(4000);
    const after = await run(countLua);
    console.log(`rocket count before ${before}, after ${after}`);
    console.log(after > before ? 'ROCKET_TOOL_FIRED' : 'ROCKET_TOOL_DID_NOT_FIRE');
  } finally {
    if (browser) await browser.close();
    site.closeAllConnections(); site.close();
  }
}
main().catch(e => { console.error(e.stack || e); process.exitCode = 1; });
