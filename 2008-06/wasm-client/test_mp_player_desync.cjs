// Simulate a stalled server while a player walks and drops the classic timebomb.
// Optional argument: candidate directory containing roconstruct2008.js/.wasm/.data.
'use strict';
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const { spawn } = require('child_process');
const http = require('http'), fs = require('fs'), path = require('path'), os = require('os');
const ROOT = path.resolve(__dirname, '../../..');
const BUILD = path.join(ROOT, 'work/wasm-client/stable-build');
const CLIENT = process.argv[2] ? path.resolve(process.argv[2]) : BUILD;
const sleep = ms => new Promise(resolve => setTimeout(resolve, ms));
const listen = server => new Promise((resolve,reject) => { server.once('error',reject); server.listen(0,'127.0.0.1',() => resolve(server.address().port)); });
// Console messages can be buffered under load. Compare the time the sample was
// produced in its source process, not when Playwright delivered the message.
let missingBrowserClocks=0;
const browserSampleTime = line => { const m=/\[ROCTIME:(\d+)\]/.exec(line); if(m) return Number(m[1]); missingBrowserClocks++; return Date.now(); };
function serverSampleTime(line) {
  const m=/^(\d\d):(\d\d):(\d\d)\.(\d{3})\s/.exec(line);
  if(!m) return Date.now();
  const now=Date.now(), day=86400000;
  let time=now-now%day+(+m[1]*3600 + +m[2]*60 + +m[3])*1000 + +m[4];
  if(time-now>day/2) time-=day; else if(now-time>day/2) time+=day;
  return time;
}
async function installSampleClock(page) {
  await page.addInitScript(()=>{
    for(const name of ['log','warn','error','info']) {
      const original=console[name];
      console[name]=function(...args) {
        if(args.some(a=>typeof a==='string' && /\[(?:CLIENT|CLIENTY|REMOTE|REMOTE2|SELF2|PTC|PTX|PTO)\]/.test(a)))
          original.call(console,`[ROCTIME:${Date.now()}]`,...args);
        else original.apply(console,args);
      };
    }
  });
}
const wallWidth=Math.max(8,Math.min(80,Number(process.env.TEST_PILLAR_WIDTH)||80));
const wallOffset=Math.max(-30,Math.min(30,Number(process.env.TEST_PILLAR_OFFSET)||0));
const stairRise=Math.max(0.35,Math.min(1,Number(process.env.TEST_STAIR_RISE)||0.75));
if (process.env.TEST_STAIRS) process.env.TEST_PILLAR='1';
const lua = `game.Workspace.ChildAdded:connect(function(o) if o.Name == 'TimeBomb' then print('[BOMB] ' .. o.Position.x .. ',' .. o.Position.z) end end) delay(0,function() while true do wait(0.25) for _,p in ipairs(game.Players:GetChildren()) do local t=p.Character and p.Character:FindFirstChild('Torso') if t then print('[SERVER] ' .. p.Name .. ' ' .. t.Position.x .. ',' .. t.Position.z) end end local w=workspace:FindFirstChild('RCWall') if w then print('[WALLSERVER] ' .. w.Position.x .. ',' .. w.Position.z) end end end)` + (process.env.TEST_PILLAR ? `\nlocal f=Instance.new('Part') f.Name='RCFloor' f.Size=Vector3.new(200,1,200) f.Anchored=true f.Position=Vector3.new(0,300,0) f.Parent=workspace game.Players.ChildAdded:connect(function(p) while p.Parent and (not p.Character or not p.Character:FindFirstChild('Torso')) do wait(0.1) end wait(1) local c=p.Character if c then c:MoveTo(Vector3.new(0,306,0)) wait(0.5) local t=c:FindFirstChild('Torso') if t then local w=Instance.new('Part') w.Name='RCWall' w.Size=Vector3.new(80,24,4) w.Anchored=true w.Position=t.Position+Vector3.new(0,0,-15) w.Parent=workspace end end end)` : '') + (process.env.TEST_OWNERS ? `\ndelay(0,function() while true do wait(0.5) local names={} for _,r in ipairs(game:GetService('NetworkServer'):GetChildren()) do local ok,p=pcall(function() return r:GetPlayer() end) if ok and p then table.insert(names,p.Name) local c=p.Character local o=c and game.Players:playerFromCharacter(c) print('[OWNCHK] ' .. p.Name .. ' char=' .. tostring(c and c.Name) .. ' back=' .. tostring(o and o.Name) .. ' same=' .. tostring(o==p)) end end print('[OWNERS] ' .. table.concat(names,'|')) end end)` : '');

async function main() {
  const temp = fs.mkdtempSync(path.join(os.tmpdir(),'rc-stall-'));
  const flag = path.join(temp,'trigger'), preload = path.join(temp,'preload.cjs');
  fs.writeFileSync(preload, `const fs=require('fs'); const flag=${JSON.stringify(flag)}; const timer=setInterval(()=>{if(!fs.existsSync(flag))return;fs.unlinkSync(flag);clearInterval(timer);console.log('[STALL] begin');Atomics.wait(new Int32Array(new SharedArrayBuffer(4)),0,0,1500);console.log('[STALL] end');},10);`);
  const site = http.createServer((req,res) => {
    const url = new URL(req.url,'http://localhost');
    if (['/tix','/tix/claim','/name','/shop/keep','/avatar/uploads','/uploads','/ban/status','/teamcreate/list'].includes(url.pathname)) {
      res.writeHead(200,{'Content-Type':'application/json'}); return res.end(url.pathname.includes('uploads') || url.pathname.includes('list') ? '[]' : '{}');
    }
    const rel=decodeURIComponent(url.pathname === '/' ? '/index.html' : url.pathname).slice(1);
    const base=process.env.TEST_SOURCE && (rel==='index.html' || rel==='script_compat.js') ? __dirname : /^roconstruct2008\.(js|wasm|data)$/.test(rel) ? CLIENT : BUILD, file=path.resolve(base,rel);
    if (!file.startsWith(base+path.sep) || !fs.existsSync(file) || !fs.statSync(file).isFile()) {res.writeHead(404); return res.end();}
    const ext=path.extname(file), types={'.html':'text/html','.js':'application/javascript','.wasm':'application/wasm','.json':'application/json','.rbxl':'application/xml'};
    res.writeHead(200,{'Content-Type':types[ext] || 'application/octet-stream'}); fs.createReadStream(file).pipe(res);
  });
  let browser, server;
  try {
    const webPort=await listen(site), reservation=http.createServer(), mpPort=await listen(reservation); await new Promise(r=>reservation.close(r));
    let fixtureLua=lua.replace('w.Size=Vector3.new(80,24,4)',`w.Size=Vector3.new(${wallWidth},24,4)`);
    if (process.env.TEST_STAIRS) fixtureLua += `\ndelay(0,function() while true do wait(0.25) for _,p in ipairs(game.Players:GetChildren()) do local t=p.Character and p.Character:FindFirstChild('Torso') if t then print('[SERVERY] ' .. t.Position.y) end end local s=workspace:FindFirstChild('RCStep7') if s then print('[STAIRSERVER]') end end end)`;
    if (process.env.TEST_REMOTE_VIEW || process.env.TEST_REVERSE_VIEW) fixtureLua += `\nlocal f=Instance.new('Part') f.Name='RCViewFloor' f.Size=Vector3.new(1000,1,1000) f.Anchored=true f.Position=Vector3.new(0,300,0) f.Parent=workspace local n=0 game.Players.ChildAdded:connect(function(p) n=n+1 local x=n==1 and 0 or 60 while p.Parent and (not p.Character or not p.Character:FindFirstChild('Torso')) do wait(0.1) end wait(1) if p.Character then p.Character:MoveTo(Vector3.new(x,306,0)) end end)`;
    if (process.env.TEST_LOOSE) fixtureLua += `\ngame.Players.ChildAdded:connect(function(p) wait(2) local t=p.Character and p.Character:FindFirstChild('Torso') local lp=Instance.new('Part') lp.Name='RCLoose' lp.Size=Vector3.new(2,2,2) lp.Position=(t and t.Position or Vector3.new(20,20,0))+Vector3.new(8,15,0) lp.Parent=workspace end) delay(0,function() while true do wait(0.1) local q=workspace:FindFirstChild('RCLoose') if q then print('[PTS] ' .. q.Position.x .. ',' .. q.Position.y .. ',' .. q.Position.z) end end end)`;
    if (!process.env.TEST_SKIP_TOOL && !process.env.TEST_PILLAR) fixtureLua += `\ndelay(0,function() local seen={} while true do wait(0.2) for _,p in ipairs(game.Players:GetChildren()) do local c=p.Character local t=c and (c:FindFirstChild('LinkedTimebomb') or c:FindFirstChild('LinkedRocketLauncher')) if t and not seen[t] then seen[t]=true print('[TOOLSERVER] equipped ' .. t.Name) t.Activated:connect(function() print('[TOOLSERVER] activated ' .. t.Name) end) end end end end)`;
    server=spawn(process.execPath,[path.join(__dirname,'mp_server.cjs'),'--map','crossroads','--port',String(mpPort),'--host','127.0.0.1',...(process.env.TEST_DEBUG_POS ? ['--debug-pos'] : [])],{
      cwd:ROOT, env:{...process.env,MP_BUILD:process.env.TEST_CANDIDATE_SERVER ? CLIENT : BUILD,MP_LUA:fixtureLua,BANS_FILE:path.join(temp,'bans.json'),NODE_OPTIONS:`--require="${preload.replace(/\\/g,'/')}"`},stdio:['ignore','pipe','pipe']
    });
    let output='', serverError='', latestServer=null, wallServer=null, serverY=null, stairServer=false, bomb=null, started=false, stalled=false, resumed=false, stallEndedAt=null, rejected=false, rejectedPlayer=false, owners=[], anchoredIn=0; const serverHistory=[], serverByName={}, clientHistory=[], serverHeights=[], clientHeights=[], looseServer=[], looseClient=[], looseLocal=[], looseObserver=[];
    server.stderr.on('data', chunk => { serverError += chunk.toString(); });
    server.stdout.on('data', chunk => { output+=chunk.toString(); let cut; while ((cut=output.indexOf('\n'))>=0) {
      const line=output.slice(0,cut); output=output.slice(cut+1);
      if (process.env.DEBUG_SERVER && /\[RC(?:IN|RECV|PART|TORSO)\]/.test(line)) console.log('INDBG ' + line);
      if (process.env.DEBUG_SERVER && /\[TOOLSERVER\]|WARNING|\bERROR\b/.test(line)) console.log('TOOLDBG ' + line);
      if (line.includes('Started network server')) started=true;
      if (line.includes('Physics-in of anchored assembly')) anchoredIn++;
      if (line.includes('[STALL] begin')) stalled=true;
      if (line.includes('[STALL] end')) { resumed=true; stallEndedAt=Date.now(); }
      if (line.includes('Replication rejected property')) rejected=true;
      if (line.includes('Replication illegal instance: Player')) rejectedPlayer=true;
      const ownerMatch=/\[OWNERS\] (.*)/.exec(line); if(ownerMatch) owners=ownerMatch[1].trim().split('|').filter(Boolean);
      if (line.includes('[OWNCHK]')) console.log(line.slice(line.indexOf('[OWNCHK]')));
      if (process.env.TEST_DEBUG_POS && line.includes('[PD]')) console.log('SERVER ' + line.slice(line.indexOf('[PD]')));
      if (process.env.TEST_DEBUG_POS && line.includes('Physics-in of unidentified')) console.log('UDBG ' + line.slice(line.indexOf('Physics-in')));
      if (process.env.DEBUG_SERVER && line.includes('[SERVER]')) console.log('RAW ' + line);
      let m=/\[SERVER\] (.+?) ([-+\d.eE]+),([-+\d.eE]+)\s*$/.exec(line); if(m) { latestServer=[+m[2],+m[3]]; const time=serverSampleTime(line); serverHistory.push([time,...latestServer]); (serverByName[m[1]] ||= []).push([time,+m[2],+m[3]]); } if (process.env.DEBUG_SERVER && m) console.log('SRVDBG ' + line.slice(0,160));
      m=/\[WALLSERVER\] ([-+\d.eE]+),([-+\d.eE]+)/.exec(line); if(m) wallServer=[+m[1],+m[2]];
      m=/\[SERVERY\] ([-+\d.eE]+)/.exec(line); if(m) { serverY=+m[1]; serverHeights.push([serverSampleTime(line),serverY]); }
      if(line.includes('[STAIRSERVER]')) stairServer=true;
      m=/\[BOMB\] ([-+\d.eE]+),([-+\d.eE]+)/.exec(line); if(m) bomb=[+m[1],+m[2]];
      m=/\[PTS\] ([-+\d.eE]+),([-+\d.eE]+),([-+\d.eE]+)/.exec(line); if(m) looseServer.push([serverSampleTime(line),+m[1],+m[2],+m[3]]);
    }});
    for(let i=0;i<300 && !started;i++) {if(server.exitCode!==null) throw new Error('Server exited '+server.exitCode+': '+serverError); await sleep(100);}
    if(!started) throw new Error('Server startup timed out');
    browser=await chromium.launch({executablePath:'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
    const page=await browser.newPage({viewport:{width:800,height:600}}); let ready=false, respawned=false, client=null, bombAtAction=null, wallClient=null, clientY=null, peakClientY=-Infinity, remoteFrames=0, remoteQueued=0, remoteAnchored=0; const errors=[];
    await installSampleClock(page);
    if (process.env.TEST_LAG_MS) await page.addInitScript(delay => {
      const send=WebSocket.prototype.send;
      WebSocket.prototype.send=function(data) {
        const socket=this, copy=data instanceof Uint8Array ? data.slice() : data;
        setTimeout(() => { if(socket.readyState===1) send.call(socket,copy); },delay);
      };
    },Number(process.env.TEST_LAG_MS));
    page.on('pageerror', e=>errors.push(e.message));
    page.on('console',msg=>{
      if(!process.env.TEST_DEBUG_POS) return;
      const m=/\[PD\] recv .*peer=client .*remote=(\d+) anchored=(\d+) applied=\d+ ineffective=\d+ queued=(\d+)/.exec(msg.text());
      if(m) {remoteFrames+=+m[1]; remoteAnchored+=+m[2]; remoteQueued+=+m[3];}
    });
    page.on('console', msg=>{const line=msg.text(); if(line.includes('[READY]'))ready=true; if(line.includes('[RESPAWNED]'))respawned=true; if(process.env.DEBUG_SERVER && /\[PILLARINFO\]|\[CLIENT\]|\[RCSEND\]|\[TOOLCLIENT\]/.test(line)) console.log('CLIDBG '+line); let m=/\[CLIENT\] ([-+\d.eE]+),([-+\d.eE]+)/.exec(line); if(m){client=[+m[1],+m[2]];clientHistory.push([browserSampleTime(line),...client]);} m=/\[WALLCLIENT\] ([-+\d.eE]+),([-+\d.eE]+)/.exec(line); if(m)wallClient=[+m[1],+m[2]]; m=/\[PTC\] ([-+\d.eE]+),([-+\d.eE]+),([-+\d.eE]+)/.exec(line); if(m)looseClient.push([browserSampleTime(line),+m[1],+m[2],+m[3]]); m=/\[PTX\] ([-+\d.eE]+),([-+\d.eE]+),([-+\d.eE]+)/.exec(line); if(m)looseLocal.push([browserSampleTime(line),+m[1],+m[2],+m[3]]);});
    page.on('console',msg=>{const line=msg.text(),m=/\[CLIENTY\] ([-+\d.eE]+)/.exec(line); if(m){clientY=+m[1]; clientHeights.push([browserSampleTime(line),clientY]); peakClientY=Math.max(peakClientY,clientY);}});
    page.on('console',msg=>{const m=/\[BOMBACTION\] ([-+\d.eE]+),([-+\d.eE]+)/.exec(msg.text()); if(m) bombAtAction=[+m[1],+m[2]];});
    await page.goto(`http://127.0.0.1:${webPort}/?mp=ws://127.0.0.1:${mpPort}/mp`);
    await page.waitForFunction(()=>window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready,null,{timeout:120000});
    const run=code=>page.evaluate(code=>{const m=window.__mod,p=m._malloc(m.lengthBytesUTF8(code)+1);m.stringToUTF8(code,p,m.lengthBytesUTF8(code)+1);m._rbx_exec_script(p);m._free(p);},code);
    if (process.env.TEST_DEBUG_POS) { page.on('console',msg=>{if(msg.text().includes('[PD]')) console.log('EARLY '+msg.text());}); await run('settings().Network.PrintPhysicsErrors = true'); }
    for(let i=0;i<90 && !ready;i++){await run("pcall(function() local t=game.Players.LocalPlayer.Character.Torso print('[READY] ' .. t.Position.x) end)");await sleep(1000);}
    if(!ready) throw new Error('Character did not spawn: '+errors.join('; '));
    if(!process.env.TEST_RENDER) await page.evaluate(()=>{window.__mod._rbx_render=()=>{};});
    await run("spawn(function() while true do wait(0.25) pcall(function() local t=game.Players.LocalPlayer.Character.Torso print('[CLIENT] ' .. t.Position.x .. ',' .. t.Position.z) end) end end)");
    if (process.env.TEST_LOOSE) {
      await run("local t=game.Players.LocalPlayer.Character.Torso local p=Instance.new('Part') p.Name='RCLooseC' p.Size=Vector3.new(2,2,2) p.Position=t.Position+Vector3.new(-8,10,0) p.Parent=workspace");
      await run("spawn(function() while true do wait(0.1) pcall(function() local a=workspace:FindFirstChild('RCLoose') local b=workspace:FindFirstChild('RCLooseC') if a then print('[PTC] ' .. a.Position.x .. ',' .. a.Position.y .. ',' .. a.Position.z) end if b then print('[PTX] ' .. b.Position.x .. ',' .. b.Position.y .. ',' .. b.Position.z) end end) end end)");
    }
    if (process.env.TEST_STAIRS) await run("spawn(function() while true do wait(0.25) pcall(function() print('[CLIENTY] ' .. game.Players.LocalPlayer.Character.Torso.Position.y) end) end end)");
    if (process.env.TEST_REMOTE_VIEW || process.env.TEST_REVERSE_VIEW) {
      let floorReady=false;
      page.on('console',msg=>{if(msg.text().includes('[VIEWFLOOR]')) floorReady=true;});
      for(let i=0;i<40 && !floorReady;i++) { await run("if workspace:FindFirstChild('RCViewFloor') then print('[VIEWFLOOR]') end"); await sleep(250); }
      if(!floorReady) throw new Error('Remote-view floor did not replicate');
      await run("game.Players.LocalPlayer.Character:MoveTo(Vector3.new(0,306,0))");
      await sleep(3000);
    }
    await page.click('#canvas',{position:{x:300,y:200},timeout:3000}).catch(()=>{});
    // The server creates the wall, so both peers test the same collision geometry.
    if (process.env.TEST_PILLAR) {
      let wallReady=false;
      page.on('console',msg=>{if(msg.text().includes('[WALLREADY]')) wallReady=true;});
      for(let i=0;i<40 && !wallReady;i++) { await run("pcall(function() if workspace:FindFirstChild('RCWall') then print('[WALLREADY]') end end)"); await sleep(250); }
      if(!wallReady) throw new Error('Server-created wall did not replicate to the client');
      // The client owns its character, so seed both peers at the same platform.
      await run("game.Players.LocalPlayer.Character:MoveTo(Vector3.new(0,306,0))");
      await sleep(2500);
    } else if (!process.env.TEST_SKIP_TOOL) {
      // Wait for the replicated backpack instead of assuming slot 5 is ready at join.
      let equipped=false;
      page.on('console',msg=>{if(msg.text().includes('[TOOLEQUIPPED]')) equipped=true;});
      for(let i=0;i<40 && !equipped;i++) {
        const tool='LinkedTimebomb';
        await run(`pcall(function() local p=game.Players.LocalPlayer local c=p.Character local b=p:FindFirstChild('Backpack') local t=(c and c:FindFirstChild('${tool}')) or (b and b:FindFirstChild('${tool}')) if t and c then t.Parent=c print('[TOOLEQUIPPED]') end end)`);
        await sleep(250);
      }
      if(!equipped) throw new Error('Requested tool did not appear in the backpack or character');
      if (process.env.DEBUG_SERVER) await run("local c=game.Players.LocalPlayer.Character for _,t in ipairs(c:GetChildren()) do if t.className=='Tool' then t.Activated:connect(function() print('[TOOLCLIENT] activated ' .. t.Name) end) end end");
    }
    await sleep(2500);
    if (process.env.TEST_PILLAR) {
      // Wait until the teleport and landing have settled; otherwise the initial wall
      // may end up next to the moving torso instead of fifteen studs ahead of it.
      let placed=false;
      for(let attempt=0;attempt<6 && !placed;attempt++) {
        const before=client && client.slice();
        await sleep(1200);
        if(!before || !client || Math.hypot(client[0]-before[0],client[1]-before[1])>0.6) continue;
        wallServer=null; wallClient=null;
        const wallDistance=process.env.TEST_STAIRS ? 45 : 15;
        await run(`local t=game.Players.LocalPlayer.Character.Torso local w=workspace:FindFirstChild('RCWall') w.Position=t.Position+Vector3.new(${wallOffset},0,-${wallDistance}) print('[WALLCLIENT] ' .. w.Position.x .. ',' .. w.Position.z)`);
        await sleep(1000);
        placed=!!(wallServer && wallClient && client && Math.hypot(wallServer[0]-wallClient[0],wallServer[1]-wallClient[1])<0.2 && Math.abs((client[1]-wallClient[1])-wallDistance)<2);
      }
      if(!placed) throw new Error(`Could not place wall ahead of settled character: server=${wallServer} client=${wallClient} torso=${client}`);
      if (process.env.TEST_STAIRS) {
        await run(`local t=game.Players.LocalPlayer.Character.Torso local floor=workspace:FindFirstChild('RCFloor') for i=1,7 do local h=i*${stairRise} local p=Instance.new('Part') p.Name='RCStep'..i p.Size=Vector3.new(80,h,5) p.Anchored=true p.Position=Vector3.new(t.Position.x,floor.Position.y+0.5+h/2,t.Position.z-i*5) p.Parent=workspace end`);
        for(let i=0;i<30 && !stairServer;i++) await sleep(250);
        if(!stairServer) throw new Error('Stair geometry did not replicate to the server');
        await sleep(500);
      }
    }
    // Do not walk until both sides have reported at least one sample: a missing sample used to
    // surface as a confusing "Missing samples" failure after the run.
    for(let i=0;i<40 && (!client || !latestServer);i++) {
      if(!client) await run("pcall(function() local t=game.Players.LocalPlayer.Character.Torso print('[CLIENT] ' .. t.Position.x .. ',' .. t.Position.z) end)");
      await sleep(250);
    }
    if(!client || !latestServer) throw new Error(`Samples not ready before walk: client=${client} server=${latestServer}`);
    if (process.env.TEST_CLIENT_WARP) {
      const before=client.slice();
      await run("local c=game.Players.LocalPlayer.Character local t=c.Torso c:MoveTo(t.Position+Vector3.new(8,0,0))");
      await sleep(3000);
      if (!client || !latestServer || Math.hypot(client[0]-before[0],client[1]-before[1])<4)
        throw new Error(`Client position change did not take effect: before=${before} after=${client}`);
      const warpGap=Math.hypot(client[0]-latestServer[0],client[1]-latestServer[1]);
      console.log(`client position change: server/client gap ${warpGap.toFixed(1)} studs`);
      if (warpGap>2) throw new Error('Server did not follow client position change');
    }
    await run("local t=game.Players.LocalPlayer.Character.Torso print('[CLIENT] ' .. t.Position.x .. ',' .. t.Position.z)");
    if (process.env.TEST_PILLAR) await run("local t=game.Players.LocalPlayer.Character.Torso local w=workspace:FindFirstChild('RCWall') print('[PILLARINFO] torso=' .. tostring(t.Position) .. ' wall=' .. tostring(w and w.Position))");
    await sleep(300);
    const initial=client.slice();
    const initialY=clientY; peakClientY=clientY === null ? -Infinity : clientY;
    const measureStart=Date.now();
    if((!process.env.TEST_REMOTE_VIEW && !process.env.TEST_REVERSE_VIEW) || process.env.TEST_PILLAR) await page.keyboard.down('w');
    await sleep(2000);
    if (process.env.TEST_NO_STALL) { resumed=true; }
    else {
      fs.writeFileSync(flag,'1');
      for(let i=0;i<30 && !stalled;i++) await sleep(50);
      if(!stalled) throw new Error('Server stall did not start');
    }
    await sleep(500);
    if(!process.env.TEST_SKIP_TOOL && !process.env.TEST_PILLAR) {
      await run("local t=game.Players.LocalPlayer.Character.Torso print('[BOMBACTION] ' .. t.Position.x .. ',' .. t.Position.z)");
      await page.locator('#canvas').click({position:{x:300,y:200},timeout:5000});
    }
    // Keep pressing into the obstacle long enough to detect a persistent
    // mismatch, even when the browser or host runs a little slowly.
    await sleep(process.env.TEST_PILLAR ? 3500 : 1000); await page.keyboard.up('w');
    await sleep(4000);
    if(server.exitCode!==null || server.signalCode!==null)
      throw new Error(`Server stopped during movement: exit=${server.exitCode} signal=${server.signalCode}; ${serverError.slice(-1000)}`);
    const now=Date.now(), lastServerSample=serverHistory.at(-1), lastClientSample=clientHistory.at(-1);
    if(!lastServerSample || now-lastServerSample[0]>1500 || !lastClientSample || now-lastClientSample[0]>1500)
      throw new Error(`Position samples stopped: server age=${lastServerSample ? now-lastServerSample[0] : 'missing'} ms, client age=${lastClientSample ? now-lastClientSample[0] : 'missing'} ms`);
    // The console sampler can miss if its coroutine started before the character existed: read the
    // client torso once more so the comparison always has a client sample.
    if (!client) { await run("local c=game.Players.LocalPlayer.Character local t=c and c:FindFirstChild('Torso') if t then print('[CLIENT] ' .. t.Position.x .. ',' .. t.Position.z) else print('[CLIENTNX]') end"); await sleep(500); }
    if(errors.length) throw new Error('Browser error: '+errors.join('; '));
    if(!resumed || (!bomb && !process.env.TEST_PILLAR && !process.env.TEST_SKIP_TOOL) || !client || !latestServer || !initial) throw new Error(`Missing samples: resumed=${resumed} bomb=${bomb} client=${client} server=${latestServer} initial=${initial}; browser=${errors.join('; ')}`);
    const distance=(a,b)=>Math.hypot(a[0]-b[0],a[1]-b[1]);
    const moved=distance(initial,client), gap=distance(client,latestServer);
    console.log(`moved ${moved.toFixed(1)} studs; server/client gap ${gap.toFixed(1)} studs`);
    if (process.env.TEST_PILLAR || process.env.TEST_SKIP_TOOL) {
      // Catch abrupt local snaps independently of the final server/client gap.
      // Allow extra distance for normal movement and contact impulses; samples
      // separated by more than 500 ms cannot establish a sudden jump.
      const samples=clientHistory.filter(s=>s[0]>=measureStart);
      let maxStep=0, longestSampleGap=0;
      for(let i=1;i<samples.length;i++) {
        const a=samples[i-1],b=samples[i], dt=b[0]-a[0];
        longestSampleGap=Math.max(longestSampleGap,dt);
        if(dt<=0 || dt>500) continue;
        const step=Math.hypot(b[1]-a[1],b[2]-a[2]);
        maxStep=Math.max(maxStep,step);
        if(!process.env.TEST_REVERSE_VIEW && step>8+24*dt/1000) throw new Error(`Abrupt local position jump: ${step.toFixed(1)} studs in ${(dt/1000).toFixed(2)} s`);
      }
      console.log(`largest sampled local step ${maxStep.toFixed(1)} studs; longest client sample interval ${(longestSampleGap/1000).toFixed(2)} s`);
      if(longestSampleGap>=1500) throw new Error('Client position samples stopped for at least 1.5 seconds');
    }
    if (!process.env.TEST_SKIP_TOOL && !process.env.TEST_PILLAR) {
      if(!bombAtAction) throw new Error('Missing client position at bomb activation');
      const bombGap=distance(bomb,bombAtAction);
      console.log(`bomb spawn distance from client at activation ${bombGap.toFixed(1)} studs`);
      if(bombGap>8) throw new Error('Bomb spawned far from the client activation position');
    }
    if (process.env.TEST_PILLAR) {
      console.log(`pillar start=${initial} finish=${client} wall=${wallClient}`);
      if (!process.env.TEST_STAIRS && (initial[1]-client[1] < 8 || client[1] < wallClient[1]+1 || client[1] > wallClient[1]+6))
        throw new Error('Player did not reach and stop at the shared wall');
      if(Math.abs(client[0]-wallClient[0])>wallWidth/2+3) throw new Error('Player missed the pillar horizontally');
      const gaps=[];
      for (const [when,x,z] of clientHistory) {
        if (when < measureStart) continue;
        let nearest=null;
        for (const sample of serverHistory) if (!nearest || Math.abs(sample[0]-when)<Math.abs(nearest[0]-when)) nearest=sample;
        if (nearest && Math.abs(nearest[0]-when)<300) gaps.push([when,Math.hypot(nearest[1]-x,nearest[2]-z)]);
      }
      if (gaps.length<5) throw new Error('Too few paired positions during pillar test');
      const maxGap=Math.max(...gaps.map(s=>s[1]));
      console.log(`pillar peak sampled gap ${maxGap.toFixed(1)} studs (${gaps.length} pairs)`);
      // Also keep the last server report during missing samples. Nearest-time pairs
      // alone omit the server stall and would hide long stretches with no updates.
      let lastServer=null, serverIndex=0, lastGapStart=null, lastGapLongest=0, lastGapPeak=0, lastClientTime=null;
      for(const [when,x,z] of clientHistory) {
        while(serverIndex<serverHistory.length && serverHistory[serverIndex][0]<=when) lastServer=serverHistory[serverIndex++];
        if(when<measureStart || !lastServer) continue;
        const lastGap=Math.hypot(lastServer[1]-x,lastServer[2]-z);
        lastGapPeak=Math.max(lastGapPeak,lastGap);
        // At walking speed a 250 ms reporting interval alone can account for
        // four studs. Use eight here to avoid treating sampling delay as desync.
        if(lastGap>8) {
          if(lastGapStart===null || (lastClientTime!==null && when-lastClientTime>500)) lastGapStart=when;
          lastGapLongest=Math.max(lastGapLongest,when-lastGapStart);
        } else lastGapStart=null;
        lastClientTime=when;
      }
      console.log(`last-reported server position: peak horizontal gap ${lastGapPeak.toFixed(1)} studs; longest over 8 studs ${(lastGapLongest/1000).toFixed(2)} s`);
      if(lastGapLongest>=2000) throw new Error('Last-reported server position was over 8 studs away for at least 2 seconds');
      for(const threshold of [2,5]) {
        let longest=0, start=null, previous=null, aboveCount=0;
        for(const [when,gap] of gaps) {
          if(gap>threshold) {
            aboveCount++;
            if(start===null || (previous!==null && when-previous>500)) start=when;
            longest=Math.max(longest,when-start);
          } else start=null;
          previous=when;
        }
        console.log(`horizontal gap over ${threshold} studs: ${aboveCount} samples; longest span between samples ${(longest/1000).toFixed(2)} s (roughly 250 ms sampling; a single sample has unknown duration)`);
        if(threshold===5 && longest>=2000) throw new Error('Horizontal gap exceeded 5 studs for at least 2 seconds');
      }
      if(stallEndedAt!==null) {
        const after=gaps.filter(s=>s[0]>=stallEndedAt);
        const recovered=after.findIndex((s,i)=>i+2<after.length && s[1]<=2 && after[i+1][1]<=2 && after[i+2][1]<=2 && after[i+2][0]-s[0]<1000);
        if(recovered>=0) {
          const seconds=Math.max(0,after[recovered][0]-stallEndedAt)/1000;
          console.log(`recovered within 2 studs ${seconds.toFixed(2)} s after stall ended (three samples)`);
          if(seconds>=2) throw new Error('Horizontal gap took at least 2 seconds to recover after the stall');
        } else throw new Error('No three-sample recovery within 2 studs observed after the stall');
      }
      if(maxGap>12) throw new Error('Player diverged from server during the pillar test');
      if (process.env.TEST_STAIRS) {
        if(initialY===null || serverY===null || clientY===null) throw new Error('Missing stair height samples');
        const heightGaps=[];
        for (const [when,y] of clientHeights) {
          if(when<measureStart) continue;
          let nearest=null;
          for(const sample of serverHeights) if(!nearest || Math.abs(sample[0]-when)<Math.abs(nearest[0]-when)) nearest=sample;
          if(nearest && Math.abs(nearest[0]-when)<300) heightGaps.push(Math.abs(y-nearest[1]));
        }
        if(heightGaps.length<5) throw new Error('Too few paired stair height samples');
        const peakHeightGap=Math.max(...heightGaps);
        console.log(`stairs climb ${(peakClientY-initialY).toFixed(1)} studs; final height gap ${Math.abs(clientY-serverY).toFixed(1)} studs; peak sampled height gap ${peakHeightGap.toFixed(1)} studs`);
        if(peakClientY-initialY<2) throw new Error('Player did not climb the stairs');
        if(Math.abs(clientY-serverY)>2) throw new Error('Server and client stair heights diverged');
        if(peakHeightGap>4) throw new Error('Server and client stair heights diverged while climbing');
      }
    }
    if(!process.env.TEST_OWNER_ONLY && moved<(process.env.TEST_PILLAR?2:8)) throw new Error('Player did not move enough to exercise recovery');
    if(!process.env.TEST_OWNER_ONLY && gap>9) throw new Error('Player remains out of sync with server after stall');
    if (process.env.TEST_OWNERS) {
      const joinDelay=Math.max(0,Math.min(180000,Number(process.env.TEST_LATE_JOIN_DELAY_MS)||0));
      if(joinDelay) { console.log(`Waiting ${joinDelay} ms before late player joins`); await sleep(joinDelay); }
      const second=await browser.newPage({viewport:{width:800,height:600}}); let secondReady=false;
      await installSampleClock(second);
      if(process.env.TEST_LATE_LAG_MS) await second.addInitScript(delay=>{
        const send=WebSocket.prototype.send;
        WebSocket.prototype.send=function(data) {
          const socket=this, copy=data instanceof ArrayBuffer ? data.slice(0) : ArrayBuffer.isView(data) ? new Uint8Array(data.buffer,data.byteOffset,data.byteLength).slice() : data;
          setTimeout(()=>{if(socket.readyState===1) send.call(socket,copy);},delay);
        };
      },Number(process.env.TEST_LATE_LAG_MS));
      second.on('console',msg=>{const line=msg.text(); if(line.includes('[SECONDREADY]')) secondReady=true; const m=/\[PTO\] ([-+\d.eE]+),([-+\d.eE]+),([-+\d.eE]+)/.exec(line); if(m) looseObserver.push([browserSampleTime(line),+m[1],+m[2],+m[3]]);});
      await second.goto(`http://127.0.0.1:${webPort}/?mp=ws://127.0.0.1:${mpPort}/mp`);
      await second.waitForFunction(()=>window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready,null,{timeout:120000});
      const runSecond=code=>second.evaluate(code=>{const m=window.__mod,p=m._malloc(m.lengthBytesUTF8(code)+1);m.stringToUTF8(code,p,m.lengthBytesUTF8(code)+1);m._rbx_exec_script(p);m._free(p);},code);
      if (process.env.TEST_DEBUG_POS) { second.on('console',msg=>{if(msg.text().includes('[PD]')) console.log('LATE '+msg.text());}); await runSecond('settings().Network.PrintPhysicsErrors = true'); }
      for(let i=0;i<90 && !secondReady;i++){await runSecond("pcall(function() local t=game.Players.LocalPlayer.Character.Torso print('[SECONDREADY] ' .. t.Position.x) end)");await sleep(1000);}
      if(!secondReady) throw new Error('Second player did not spawn');
      if (process.env.TEST_LOOSE) await runSecond("spawn(function() while true do wait(0.1) pcall(function() local a=workspace:FindFirstChild('RCLoose') if a then print('[PTO] ' .. a.Position.x .. ',' .. a.Position.y .. ',' .. a.Position.z) end end) end end)");
      for(let i=0;i<30 && new Set(owners).size<2;i++) await sleep(500);
      if(new Set(owners).size<2) throw new Error(`Connections are not bound to distinct players: ${owners}`);
      console.log('MP_DISTINCT_OWNERS_PASS');
      if (process.env.TEST_REMOTE_VIEW) {
        const remote=[];
        second.on('console',msg=>{const line=msg.text(),m=/\[REMOTE\] ([-+\d.eE]+),([-+\d.eE]+)/.exec(line); if(m) remote.push([browserSampleTime(line),+m[1],+m[2]]);});
        if(!process.env.TEST_RENDER) await second.evaluate(()=>{window.__mod._rbx_render=()=>{};});
        await runSecond("game.Players.LocalPlayer.Character:MoveTo(Vector3.new(60,306,0))");
        await runSecond("spawn(function() while true do wait(0.1) pcall(function() local me=game.Players.LocalPlayer for _,p in ipairs(game.Players:GetChildren()) do if p~=me and p.Character then local t=p.Character:FindFirstChild('Torso') if t then print('[REMOTE] ' .. t.Position.x .. ',' .. t.Position.z) return end end end end) end end)");
        for(let i=0;i<60 && remote.length<2;i++) await sleep(250);
        if(remote.length<2) throw new Error('Observer did not receive the other player character');
        await page.bringToFront();
        const start=Date.now(), initialRemote=remote.at(-1), initialClient=client.slice();
        await page.keyboard.down('w'); await sleep(4000); await page.keyboard.up('w'); await sleep(3000);
        const own=clientHistory.filter(s=>s[0]>=start), observed=remote.filter(s=>s[0]>=start);
        if(own.length<5 || observed.length<5) throw new Error(`Not enough remote-view samples: own=${own.length}, observer=${observed.length}`);
        const movedLocal=distance(initialClient,client), movedRemote=Math.hypot(remote.at(-1)[1]-initialRemote[1],remote.at(-1)[2]-initialRemote[2]);
        const finalGap=Math.hypot(remote.at(-1)[1]-client[0],remote.at(-1)[2]-client[1]);
        const gaps=[];
        for(const sample of observed) {
          let nearest=null;
          for(const s of own) if(!nearest || Math.abs(s[0]-sample[0])<Math.abs(nearest[0]-sample[0])) nearest=s;
          if(nearest && Math.abs(nearest[0]-sample[0])<300) gaps.push(Math.hypot(nearest[1]-sample[1],nearest[2]-sample[2]));
        }
        const steps=[];
        for(let i=1;i<observed.length;i++) if(observed[i][0]-observed[i-1][0]<500) steps.push(Math.hypot(observed[i][1]-observed[i-1][1],observed[i][2]-observed[i-1][2]));
        let stillSince=null, longestMovingPause=0;
        for(let i=1;i<observed.length;i++) {
          const a=observed[i-1],b=observed[i], dt=b[0]-a[0];
          if(dt>500 || Math.hypot(b[1]-a[1],b[2]-a[2])>=0.05) { stillSince=null; continue; }
          if(stillSince===null) stillSince=a[0];
          const duration=b[0]-stillSince;
          const during=own.filter(s=>s[0]>=stillSince-150 && s[0]<=b[0]+150);
          if(during.length>=2 && Math.hypot(during.at(-1)[1]-during[0][1],during.at(-1)[2]-during[0][2])>=4) longestMovingPause=Math.max(longestMovingPause,duration);
        }
        console.log(`remote view moved: owner ${movedLocal.toFixed(1)}, observer ${movedRemote.toFixed(1)} studs; final gap ${finalGap.toFixed(1)}; peak matched gap ${Math.max(...gaps).toFixed(1)}; largest observed step ${Math.max(...steps).toFixed(1)} (${gaps.length} pairs)`);
        console.log(`longest observed pause while owner moved at least 4 studs ${(longestMovingPause/1000).toFixed(2)} s`);
        if(movedLocal<8) throw new Error('Owner did not move enough for remote-view test');
        if(gaps.length<5 || movedRemote<8 || finalGap>8) throw new Error('Observer did not follow the other player');
        if(Math.max(...gaps)>15 || Math.max(...steps)>12) throw new Error('Observer view jumped or diverged');
        if(longestMovingPause>=700) throw new Error('Observer view paused while the owner kept moving');
        console.log('MP_REMOTE_VIEW_PASS');
      }
      if (process.env.TEST_REVERSE_VIEW) {
        // User report: the LATE joiner's character is frozen on the EARLY client's screen,
        // while the server still sees it (hits and bombs land). Measure the early client's
        // view of the second player while the second player moves.
        const remote2=[], self2=[], remotePose=[], selfPose=[]; let remote2Name=null, localName=null, localName2=null;
        page.on('console',msg=>{const line=msg.text(),m=/\[REMOTE2\] (.+?) ([-+\d.eE]+),([-+\d.eE]+)\s*$/.exec(line); if(m){remote2Name=m[1]; remote2.push([browserSampleTime(line),+m[2],+m[3]]);} const p=/\[POSE2\] ([-+\d.eE]+)/.exec(line); if(p) remotePose.push(+p[1]); const n=/\[LOCALNAME\] (.+)/.exec(line); if(n) localName=n[1];});
        second.on('console',msg=>{const line=msg.text(),m=/\[SELF2\] ([-+\d.eE]+),([-+\d.eE]+)/.exec(line); if(m) self2.push([browserSampleTime(line),+m[1],+m[2]]); const p=/\[POSESELF\] ([-+\d.eE]+)/.exec(line); if(p) selfPose.push(+p[1]); const n=/\[LOCALNAME2\] (.+)/.exec(line); if(n) localName2=n[1];});
        await run("print('[LOCALNAME] ' .. game.Players.LocalPlayer.Name)");
        await runSecond("print('[LOCALNAME2] ' .. game.Players.LocalPlayer.Name)");
        await sleep(300);
        await run("spawn(function() while true do wait(0.1) pcall(function() local me=game.Players.LocalPlayer for _,p in ipairs(game.Players:GetChildren()) do if p~=me and p.Character then local t=p.Character:FindFirstChild('Torso') local h=p.Character:FindFirstChild('Head') if t then print('[REMOTE2] ' .. p.Name .. ' ' .. t.Position.x .. ',' .. t.Position.z) if h then print('[POSE2] ' .. (t.Position-h.Position).magnitude) end return end end end end) end end)");
        await runSecond("spawn(function() while true do wait(0.1) pcall(function() local c=game.Players.LocalPlayer.Character local t=c.Torso local h=c:FindFirstChild('Head') print('[SELF2] ' .. t.Position.x .. ',' .. t.Position.z) if h then print('[POSESELF] ' .. (t.Position-h.Position).magnitude) end end) end end)");
        // The server also relocates the late joiner on spawn. Wait for that work
        // and both observers to settle before counting a discrepancy.
        await runSecond("game.Players.LocalPlayer.Character:MoveTo(Vector3.new(60,306,0))");
        await sleep(3500);
        let settled=false;
        for(let i=0;i<40 && !settled;i++) {
          if(remote2.length && self2.length) { const a=remote2.at(-1),b=self2.at(-1); settled=Math.hypot(a[1]-b[1],a[2]-b[2])<8; }
          if(!settled) await sleep(250);
        }
        if(!settled) throw new Error('Late joiner did not synchronize after the test spawn');
        remote2.length=0; self2.length=0; remotePose.length=0; selfPose.length=0; const reverseStartTime=Date.now();
        for(let i=1;i<=10;i++){ await runSecond(`game.Players.LocalPlayer.Character:MoveTo(Vector3.new(${60+i*6},306,0))`); await sleep(500); }
        await sleep(1500);
        // Teleports may bypass the physics sender; also drive a real walk and see whether the
        // server copy follows it.
        await second.bringToFront();
        await second.click('#canvas',{position:{x:300,y:200},timeout:3000}).catch(()=>{});
        console.log(`browser visibility during late walk: observer=${await page.evaluate(()=>document.visibilityState)} owner=${await second.evaluate(()=>document.visibilityState)}`);
        const readPerf=page=>page.evaluate(()=>window.__perf ? {frames:window.__perf.nFrames,steps:window.__perf.nSteps,stepMs:window.__perf.stepMs,renderMs:window.__perf.renderMs} : null);
        const renderBefore=process.env.TEST_RENDER ? await Promise.all([readPerf(page),readPerf(second)]) : null;
        const walkStartTime=Date.now();
        await second.keyboard.down('w'); await sleep(Math.max(1000,Math.min(7000,Number(process.env.TEST_WALK_MS)||3000))); await second.keyboard.up('w'); await sleep(2000);
        if(renderBefore) {
          const renderAfter=await Promise.all([readPerf(page),readPerf(second)]);
          if(renderBefore.some(x=>!x) || renderAfter.some(x=>!x)) throw new Error('Missing renderer performance counters');
          const deltas=renderAfter.map((x,i)=>{
            const frames=x.frames-renderBefore[i].frames, steps=x.steps-renderBefore[i].steps;
            return {frames,steps,meanStepMs:steps ? +((x.stepMs-renderBefore[i].stepMs)/steps).toFixed(2) : null,meanRenderMs:frames ? +((x.renderMs-renderBefore[i].renderMs)/frames).toFixed(2) : null};
          });
          console.log(`renderer activity during walk: observer=${JSON.stringify(deltas[0])}, owner=${JSON.stringify(deltas[1])}`);
          if(deltas.some(x=>x.frames<5 || x.steps<5)) throw new Error('A client did not render or simulate during the walk');
        }
        if(remote2.length<5 || self2.length<5) throw new Error(`Not enough reverse-view samples: early=${remote2.length}, late=${self2.length}`);
        if(remotePose.length<5 || selfPose.length<5) throw new Error(`Not enough character pose samples: observer=${remotePose.length}, owner=${selfPose.length}`);
        console.log(`maximum head-to-torso distance: observer ${Math.max(...remotePose).toFixed(1)} studs, owner ${Math.max(...selfPose).toFixed(1)} studs`);
        if(remotePose.filter(x=>x>8).length>=5 || selfPose.filter(x=>x>8).length>=5) throw new Error('Character head separated from torso in repeated samples');
        if(missingBrowserClocks) throw new Error(`Missing source timestamps on ${missingBrowserClocks} browser samples`);
        const lastSelf=self2.at(-1), lastRemote=remote2.at(-1);
        const finalGap=Math.hypot(lastRemote[1]-lastSelf[1],lastRemote[2]-lastSelf[2]);
        const gaps=[];
        for(const sample of remote2){
          let nearest=null;
          for(const s of self2) if(!nearest || Math.abs(s[0]-sample[0])<Math.abs(nearest[0]-sample[0])) nearest=s;
          if(nearest && Math.abs(nearest[0]-sample[0])<300) gaps.push([sample[0],Math.hypot(nearest[1]-sample[1],nearest[2]-sample[2])]);
        }
        let frozenFor=0, stillSince=null;
        for(let i=1;i<remote2.length;i++){
          const a=remote2[i-1],b=remote2[i],dt=b[0]-a[0];
          if(dt>500 || Math.hypot(b[1]-a[1],b[2]-a[2])>=0.05){stillSince=null;continue;}
          if(stillSince===null) stillSince=a[0];
          frozenFor=Math.max(frozenFor,b[0]-stillSince);
        }
        let serverFrozen=0, sStill=null;
        const serverSeries = remote2Name ? (serverByName[remote2Name]||[]).filter(s=>s[0]>=reverseStartTime) : [];
        if(gaps.length<5 || serverSeries.length<5) throw new Error(`Not enough matched late-joiner samples: paired=${gaps.length}, server=${serverSeries.length}`);
        if(process.env.TEST_DEBUG_POS) {
          for(const sample of remote2) {
            let local=null, serverPoint=null;
            for(const s of self2) if(!local || Math.abs(s[0]-sample[0])<Math.abs(local[0]-sample[0])) local=s;
            for(const s of serverSeries) if(!serverPoint || Math.abs(s[0]-sample[0])<Math.abs(serverPoint[0]-sample[0])) serverPoint=s;
            if(local && serverPoint && Math.abs(local[0]-sample[0])<200 && Math.abs(serverPoint[0]-sample[0])<200 && Math.hypot(local[1]-sample[1],local[2]-sample[2])>4)
              console.log(`[VIEWTRACE] t=${((sample[0]-reverseStartTime)/1000).toFixed(2)} owner=${local[1].toFixed(1)},${local[2].toFixed(1)} server=${serverPoint[1].toFixed(1)},${serverPoint[2].toFixed(1)} observer=${sample[1].toFixed(1)},${sample[2].toFixed(1)}`);
          }
        }
        for(let i=1;i<serverSeries.length;i++){
          const a=serverSeries[i-1],b=serverSeries[i],dt=b[0]-a[0];
          if(dt>500 || Math.hypot(b[1]-a[1],b[2]-a[2])>=0.05){sStill=null;continue;}
          if(sStill===null) sStill=a[0];
          serverFrozen=Math.max(serverFrozen,b[0]-sStill);
        }
        let serverPeakGap=0;
        for(const sample of serverSeries){
          let nearest=null;
          for(const s of self2) if(!nearest || Math.abs(s[0]-sample[0])<Math.abs(nearest[0]-sample[0])) nearest=s;
          if(nearest && Math.abs(nearest[0]-sample[0])<300) serverPeakGap=Math.max(serverPeakGap,Math.hypot(sample[1]-nearest[1],sample[2]-nearest[2]));
        }
        let gapStart=null, gapLongest=0, gapPrev=null;
        for(const [when,gap] of gaps) { if(gap>8) { if(gapStart===null || (gapPrev!==null && when-gapPrev>500)) gapStart=when; gapLongest=Math.max(gapLongest,when-gapStart); } else gapStart=null; gapPrev=when; }
        function stillWhileBehind(series) {
          let start=null,longest=0;
          for(let i=1;i<series.length;i++) {
            const a=series[i-1],b=series[i];
            if(b[0]-a[0]>500 || Math.hypot(b[1]-a[1],b[2]-a[2])>=0.05) {start=null;continue;}
            let owner=null;
            for(const s of self2) if(!owner || Math.abs(s[0]-b[0])<Math.abs(owner[0]-b[0])) owner=s;
            if(!owner || Math.abs(owner[0]-b[0])>200 || Math.hypot(owner[1]-b[1],owner[2]-b[2])<4) {start=null;continue;}
            if(start===null) start=a[0];
            longest=Math.max(longest,b[0]-start);
          }
          return longest;
        }
        const remoteMovingFreeze=stillWhileBehind(remote2), serverMovingFreeze=stillWhileBehind(serverSeries);
        const longestInterval=series=>series.slice(1).reduce((max,s,i)=>Math.max(max,s[0]-series[i][0]),0);
        console.log(`reverse view: early client sees late joiner at gap ${finalGap.toFixed(1)}; peak matched gap ${Math.max(...gaps.map(s=>s[1])).toFixed(1)}; over 8 studs for ${(gapLongest/1000).toFixed(2)} s; still while over 4 studs away ${(remoteMovingFreeze/1000).toFixed(2)} s; longest still including idle ${(frozenFor/1000).toFixed(2)} s; late moved ${Math.hypot(lastSelf[1]-self2[0][1],lastSelf[2]-self2[0][2]).toFixed(1)} studs`);
        console.log(`reverse server view of ${remote2Name}: ${serverSeries.length} samples; peak matched gap ${serverPeakGap.toFixed(1)}; still while over 4 studs away ${(serverMovingFreeze/1000).toFixed(2)} s; longest still including idle ${(serverFrozen/1000).toFixed(2)} s`);
        console.log(`longest source sample intervals: owner ${(longestInterval(self2)/1000).toFixed(2)} s, server ${(longestInterval(serverSeries)/1000).toFixed(2)} s, observer ${(longestInterval(remote2)/1000).toFixed(2)} s`);
        console.log(`local players: early=${localName} late=${localName2} server-bound=${owners.join('|')}`);
        const walkSelf=self2.filter(s=>s[0]>=walkStartTime), walkSrv=serverSeries.filter(s=>s[0]>=walkStartTime);
        const distinctSrv=new Set(walkSrv.map(s=>s[1].toFixed(1)+','+s[2].toFixed(1))).size;
        if(walkSelf.length<5 || walkSrv.length<5 || distinctSrv<3) throw new Error(`Late-joiner walk lacked movement samples: self=${walkSelf.length}, server=${walkSrv.length}, distinct=${distinctSrv}`);
        const walkDistance=Math.hypot(walkSelf.at(-1)[1]-walkSelf[0][1],walkSelf.at(-1)[2]-walkSelf[0][2]);
        const walkEndGap=Math.hypot(walkSrv.at(-1)[1]-walkSelf.at(-1)[1],walkSrv.at(-1)[2]-walkSelf.at(-1)[2]);
        let maxWalkStep=0;
        for(let i=1;i<walkSelf.length;i++) {
          const a=walkSelf[i-1],b=walkSelf[i],dt=b[0]-a[0];
          if(dt<=0 || dt>500) continue;
          const step=Math.hypot(b[1]-a[1],b[2]-a[2]);
          maxWalkStep=Math.max(maxWalkStep,step);
          if(step>8+24*dt/1000) throw new Error(`Late joiner jumped locally by ${step.toFixed(1)} studs in ${(dt/1000).toFixed(2)} s`);
        }
        console.log(`walk: self moved ${walkDistance.toFixed(1)} studs (${walkSelf.length} samples); server ${walkSrv.length} samples, ${distinctSrv} distinct positions; end gap ${walkEndGap.toFixed(1)}; largest local step ${maxWalkStep.toFixed(1)}`);
        console.log(`walk path: start=${walkSelf[0].slice(1).map(x=>x.toFixed(1))}, midpoint=${walkSelf[Math.floor(walkSelf.length/2)].slice(1).map(x=>x.toFixed(1))}, end=${walkSelf.at(-1).slice(1).map(x=>x.toFixed(1))}`);
        if(walkDistance<8) throw new Error('Late joiner did not walk far enough to validate movement');
        if(walkEndGap>8) throw new Error('Late-joiner walk did not remain synchronized');
        if(finalGap>8) throw new Error('Early client lost the late joiner');
        if(gapLongest>=1500 || remoteMovingFreeze>=1500 || serverMovingFreeze>=1500) throw new Error('Late joiner stayed out of sync while moving');
        if(process.env.TEST_DEBUG_POS) {
          console.log(`observer torso frames: remote=${remoteFrames}, queued=${remoteQueued}, anchored-discard=${remoteAnchored}`);
          if(remoteFrames<5 || remoteQueued<5) throw new Error('Observer did not queue remote torso frames');
          if(remoteAnchored>=remoteFrames) throw new Error('Observer discarded all remote torso frames as anchored');
        }
        console.log('MP_REVERSE_VIEW_PASS');
      }
      if (process.env.TEST_OWNER_FORGE) {
        let attempted=false;
        second.on('console',msg=>{if(msg.text().includes('[PLAYERFORGE]')) attempted=true;});
        await runSecond("pcall(function() local p=Instance.new('Player') p.Name='ForgedExtraPlayer' p.Parent=game.Players print('[PLAYERFORGE]') end)");
        for(let i=0;i<20 && !rejectedPlayer;i++) await sleep(500);
        if(!attempted) throw new Error('Could not attempt a second player on the same connection');
        if(!rejectedPlayer) throw new Error('Server did not reject an extra Player from one connection');
        console.log('MP_EXTRA_PLAYER_REJECTED');
      }
      await second.close();
      await sleep(5000);
      console.log('server alive 5 s after late client left: ' + (server.exitCode === null && server.signalCode === null));
      if (server.exitCode !== null || server.signalCode !== null) console.log('server died after late leave: exit=' + server.exitCode + ' signal=' + server.signalCode + ' ' + serverError.slice(-500));
    }
    if (process.env.TEST_RESPAWN) {
      await run("local p=game.Players.LocalPlayer _G.rcTestOldCharacter=p.Character p.Character.Humanoid.Health=0");
      for(let i=0;i<40 && !respawned;i++) {
        await sleep(1000);
        await run("pcall(function() local c=game.Players.LocalPlayer.Character if c and c~=_G.rcTestOldCharacter and c:FindFirstChild('Torso') then print('[RESPAWNED]') end end)");
      }
      if(!respawned) throw new Error('A new character did not spawn');
      await sleep(1000);
      console.log('MP_POSITION_RESPAWN_PASS');
    }
    if (process.env.TEST_FORGE) {
      const before = client, attacker = await browser.newPage({viewport:{width:800,height:600}});
      let attackerReady=false, forged=false;
      attacker.on('console', msg => { const line=msg.text(); if(line.includes('[ATTACKERREADY]')) attackerReady=true; if(line.includes('[FORGED]')) forged=true; });
      await attacker.goto(`http://127.0.0.1:${webPort}/?mp=ws://127.0.0.1:${mpPort}/mp`);
      await attacker.waitForFunction(()=>window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready,null,{timeout:120000});
      const attack=code=>attacker.evaluate(code=>{const m=window.__mod,p=m._malloc(m.lengthBytesUTF8(code)+1);m.stringToUTF8(code,p,m.lengthBytesUTF8(code)+1);m._rbx_exec_script(p);m._free(p);},code);
      for(let i=0;i<90 && !attackerReady;i++){await attack("pcall(function() local t=game.Players.LocalPlayer.Character.Torso print('[ATTACKERREADY] ' .. t.Position.x) end)");await sleep(1000);}
      if(!attackerReady) throw new Error('Attacker client did not join');
      await attacker.evaluate(()=>{window.__mod._rbx_render=()=>{};});
      for(let i=0;i<30 && !forged;i++) {
        await attack("pcall(function() local me=game.Players.LocalPlayer for _,p in ipairs(game.Players:GetChildren()) do if p~=me and p.Character then for _,o in ipairs(p.Character:GetChildren()) do if o.className=='Message' and o.Name:match('^__RCPosition ') then o.Name='__RCPosition 999999 9000.000 100.000 9000.000' print('[FORGED]') return end end end end end)");
        await sleep(500);
      }
      if(!forged) throw new Error('Attacker could not find victim position update');
      await sleep(2500);
      if(!rejected) throw new Error('Server did not reject forged position update');
      if(!client || distance(before,client)>30) throw new Error('Forged update moved the victim');
      await attacker.close();
      console.log('MP_POSITION_FORGERY_REJECTED');
    }
    if (process.env.TEST_LOOSE) {
      const nearest=(series,when)=>{let best=null;for(const s of series) if(!best||Math.abs(s[0]-when)<Math.abs(best[0]-when)) best=s; return best;};
      const report=(label,series)=>{
        if(series.length<5){console.log(`${label}: only ${series.length} samples`);return;}
        let maxStep=0;
        for(let i=1;i<series.length;i++){const dt=series[i][0]-series[i-1][0];if(dt>0&&dt<=400) maxStep=Math.max(maxStep,Math.hypot(series[i][1]-series[i-1][1],series[i][2]-series[i-1][2],series[i][3]-series[i-1][3]));}
        const xs=series.map(s=>s[1]), ys=series.map(s=>s[2]), zs=series.map(s=>s[3]);
        console.log(`${label}: ${series.length} samples, max step ${maxStep.toFixed(2)} studs, x [${Math.min(...xs).toFixed(1)}, ${Math.max(...xs).toFixed(1)}] y [${Math.min(...ys).toFixed(1)}, ${Math.max(...ys).toFixed(1)}] z [${Math.min(...zs).toFixed(1)}, ${Math.max(...zs).toFixed(1)}]`);
      };
      report('loose server', looseServer); report('loose owner view', looseClient); report('loose local part', looseLocal); report('loose observer view', looseObserver);
      let opposed=0, compared=0, maxGap=0, worst=null;
      for(let i=1;i<looseClient.length;i++){
        const a=looseClient[i-1], b=looseClient[i], dt=b[0]-a[0];
        if(dt<=0||dt>400) continue;
        const s0=nearest(looseServer,a[0]), s1=nearest(looseServer,b[0]);
        if(!s0||!s1||s0===s1) continue;
        const cv=[b[1]-a[1],b[2]-a[2],b[3]-a[3]], sv=[s1[1]-s0[1],s1[2]-s0[2],s1[3]-s0[3]];
        const cs=Math.hypot(...cv), ss=Math.hypot(...sv);
        if(cs<0.05||ss<0.05) continue;
        compared++;
        if(cv[0]*sv[0]+cv[1]*sv[1]+cv[2]*sv[2] < -0.25*cs*ss) opposed++;
        const gap=Math.hypot(b[1]-s1[1],b[2]-s1[2],b[3]-s1[3]);
        if(gap>maxGap){maxGap=gap;worst={client:b.slice(1).map(v=>+v.toFixed(1)),server:s1.slice(1).map(v=>+v.toFixed(1))};}
      }
      if(compared) console.log(`loose owner vs server: ${opposed}/${compared} opposed steps, max matched gap ${maxGap.toFixed(2)} studs at client ${JSON.stringify(worst && worst.client)} server ${JSON.stringify(worst && worst.server)}`);
    }
    console.log(`server received anchored-assembly physics lines from clients: ${anchoredIn}`);
    console.log(process.env.TEST_OWNER_ONLY ? 'MP_OWNER_CHECK_COMPLETE' : 'MP_PLAYER_DESYNC_PASS');
  } finally {
    if(browser) await browser.close();
    if(server && server.exitCode===null) server.kill();
    site.closeAllConnections(); site.close();
    for(const file of [flag,preload,path.join(temp,'bans.json')]) if(fs.existsSync(file)) fs.unlinkSync(file);
    fs.rmdirSync(temp);
  }
}
main().catch(e=>{console.error(e.stack || e);process.exitCode=1;});
