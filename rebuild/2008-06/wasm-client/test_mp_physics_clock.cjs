// Local-only regression: a server's moving part should catch up when a client's
// connection improves after the first 30 physics packets. Optional argument:
// directory containing roconstruct2008.js/.wasm/.data to test as the client.
'use strict';
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const { spawn } = require('child_process');
const http = require('http');
const fs = require('fs');
const path = require('path');
const os = require('os');
const ROOT = path.resolve(__dirname, '../../..');
const BUILD = path.join(ROOT, 'work/wasm-client/stable-build');
const CLIENT = process.argv[2] ? path.resolve(process.argv[2]) : BUILD;
const sleep = ms => new Promise(resolve => setTimeout(resolve, ms));
const samples = { server: [], client: [] };
const lua = `local x=Instance.new('Part') x.Name='ClockProbe' x.Size=Vector3.new(4,4,4) x.Position=Vector3.new(0,100,0) x.CanCollide=false x.Parent=game.Workspace local v=Instance.new('BodyVelocity') v.maxForce=Vector3.new(1000000,1000000,1000000) v.velocity=Vector3.new(10,0,0) v.Parent=x delay(0,function() while true do wait(0.25) print('[CLOCKSERVER] ' .. x.Position.x) end end)`;
const listen = server => new Promise((resolve, reject) => { server.once('error', reject); server.listen(0, '127.0.0.1', () => resolve(server.address().port)); });
async function main() {
  const site = http.createServer((req, res) => {
    const url = new URL(req.url, 'http://localhost');
    if (['/tix', '/tix/claim', '/name', '/shop/keep', '/avatar/uploads', '/uploads', '/ban/status', '/teamcreate/list'].includes(url.pathname)) {
      res.writeHead(200, {'Content-Type':'application/json'}); return res.end(url.pathname.includes('uploads') || url.pathname.includes('list') ? '[]' : '{}');
    }
    const relative = decodeURIComponent(url.pathname === '/' ? '/index.html' : url.pathname).slice(1);
    const base = /^roconstruct2008\.(js|wasm|data)$/.test(relative) ? CLIENT : BUILD;
    const file = path.resolve(base, relative);
    if (!file.startsWith(base + path.sep) || !fs.existsSync(file) || !fs.statSync(file).isFile()) { res.writeHead(404); return res.end(); }
    const ext = path.extname(file);
    const mime = {'.html':'text/html','.js':'application/javascript','.wasm':'application/wasm','.json':'application/json','.rbxl':'application/xml'};
    res.writeHead(200, {'Content-Type': mime[ext] || 'application/octet-stream', 'Cross-Origin-Opener-Policy':'same-origin', 'Cross-Origin-Embedder-Policy':'require-corp'});
    fs.createReadStream(file).pipe(res);
  });
  let browser, server;
  try {
    const webPort = await listen(site);
    const reservation = http.createServer(); const mpPort = await listen(reservation); await new Promise(r => reservation.close(r));
    const bans = path.join(os.tmpdir(), `roconstruct-clock-test-${process.pid}.json`);
    server = spawn(process.execPath, [path.join(__dirname,'mp_server.cjs'), '--map','default','--port',String(mpPort),'--host','127.0.0.1'], {
      cwd: ROOT, env: {...process.env, MP_BUILD: process.env.TEST_CANDIDATE_SERVER ? CLIENT : BUILD, MP_LUA: lua, BANS_FILE: bans}, stdio:['ignore','pipe','pipe'],
    });
    let serverText = '';
    server.stdout.on('data', chunk => {
      serverText += chunk.toString(); let cut;
      while ((cut = serverText.indexOf('\n')) >= 0) {
        const line = serverText.slice(0, cut); serverText = serverText.slice(cut + 1);
        const m = /\[CLOCKSERVER\] ([\d.-]+)/.exec(line); if (m) samples.server.push([Date.now(), +m[1]]);
      }
    });
    await Promise.race([new Promise((resolve,reject) => {
      server.stdout.on('data', chunk => { if (String(chunk).includes('Started network server')) resolve(); });
      server.once('exit', code => reject(new Error('Server exited: ' + code)));
    }), sleep(30000).then(() => { throw new Error('Server startup timed out'); })]);
    browser = await chromium.launch({executablePath:'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
    const page = await browser.newPage({viewport:{width:800,height:600}});
    let ready = false; const errors = [];
    page.on('pageerror', e => errors.push(e.message));
    page.on('console', msg => {
      const line = msg.text(); if (line.includes('[CLOCKREADY]')) ready = true;
      const m = /\[CLOCKCLIENT\] ([\d.-]+)/.exec(line); if (m) samples.client.push([Date.now(), +m[1]]);
    });
    await page.addInitScript(() => {
      window.__clockTestDelay = 400;
      const d = Object.getOwnPropertyDescriptor(WebSocket.prototype, 'onmessage');
      Object.defineProperty(WebSocket.prototype, 'onmessage', {configurable:true,get:d.get,set(handler) {
        let last = 0; d.set.call(this, e => { const now = performance.now(); last = Math.max(now + window.__clockTestDelay, last); setTimeout(() => handler.call(this,e), Math.max(0,last-now)); });
      }});
    });
    await page.goto(`http://127.0.0.1:${webPort}/?mp=ws://127.0.0.1:${mpPort}/mp`);
    await page.waitForFunction(() => window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready, null, {timeout:120000});
    const run = code => page.evaluate(code => {const m=window.__mod, p=m._malloc(m.lengthBytesUTF8(code)+1); m.stringToUTF8(code,p,m.lengthBytesUTF8(code)+1); m._rbx_exec_script(p); m._free(p);}, code);
    for (let i=0; i<90 && !ready; i++) { await run("pcall(function() local t=game.Players.LocalPlayer.Character.Torso print('[CLOCKREADY] ' .. t.Position.x) end)"); await sleep(1000); }
    if (!ready) throw new Error('Character did not spawn: ' + errors.join('; '));
    await page.evaluate(() => { window.__mod._rbx_render = () => {}; });
    await run("spawn(function() while true do wait(0.25) pcall(function() local x=game.Workspace:FindFirstChild('ClockProbe') if x then print('[CLOCKCLIENT] ' .. x.Position.x) end end) end end)");
    await sleep(8000);
    await page.evaluate(() => { window.__clockTestDelay = 0; }); const changed = Date.now();
    await sleep(9000);
    const lag = [];
    for (const [t, x] of samples.client) {
      if (t < changed + 2000) continue;
      for (let i=1; i<samples.server.length; i++) {
        const [a, ax] = samples.server[i-1], [b, bx] = samples.server[i];
        if (a <= t && t <= b && b-a < 1000) { lag.push(ax+(bx-ax)*(t-a)/(b-a)-x); break; }
      }
    }
    lag.sort((a,b) => a-b);
    if (errors.length) throw new Error('Browser error: ' + errors.join('; '));
    if (lag.length < 8) throw new Error('Too few comparable moving-part samples: ' + lag.length);
    const median = lag[Math.floor(lag.length/2)];
    console.log(`moving part after network recovery: median lag ${median.toFixed(2)} studs (${lag.length} samples)`);
    if (Math.abs(median) > 1.5) throw new Error('Physics stayed out of sync after delay improved');
    console.log('MP_PHYSICS_CLOCK_PASS');
  } finally {
    if (browser) await browser.close();
    if (server && server.exitCode === null) server.kill();
    site.closeAllConnections(); site.close();
  }
}
main().catch(e => { console.error(e.stack || e); process.exitCode=1; });
