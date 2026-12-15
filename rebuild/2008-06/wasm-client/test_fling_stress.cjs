// Fling stress replication (many attempts): repeated waves of overlapping,
// welded, partly anchored rubble; debris dropped on the character; the real
// character walks across it continuously. Torso speed/health sampled every
// frame; walking is verified by position tracking. Run: node test_fling_stress.cjs [seconds] [map]
'use strict';
const { chromium } = require('../../../work/codejock-wasm/browser-test/node_modules/playwright');
const http = require('http');
const fs = require('fs');
const path = require('path');
const ROOT = path.resolve(__dirname, '../../..');
const BUILD = path.join(ROOT, 'work/wasm-client/stable-build');
const SECONDS = +(process.argv[2] || 240);
const MAP = process.argv[3] || 'crossroads_2011_update';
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
    page.on('console', msg => { const t = msg.text(); lines.push(t); if (lines.length > 20000) lines.shift(); });
    await page.addInitScript(() => localStorage.setItem('rc2008.settings', JSON.stringify({ net: 0, physics: 0 })));
    await page.goto(`http://127.0.0.1:${webPort}/solo/${MAP}`);
    for (let i = 0; i < 60; i++) {
      if (await page.evaluate(() => !!(window.__ROCONSTRUCT_STATE && window.__ROCONSTRUCT_STATE.ready)).catch(() => false)) break;
      await sleep(1000);
    }
    const run = code => page.evaluate(code => { const m = window.__mod, p = m._malloc(m.lengthBytesUTF8(code) + 1); m.stringToUTF8(code, p, m.lengthBytesUTF8(code) + 1); const r = m._rbx_exec_script(p); m._free(p); return r; }, code);
    for (let i = 0; i < 60; i++) { await run("pcall(function() local c=game.Players.LocalPlayer.Character if c and c:FindFirstChild('Torso') then print('[FLREADY]') end end)"); if (lines.some(l => l.includes('[FLREADY]'))) break; await sleep(1000); }
    // Waves of rubble + continuous walking + sampling, all inside the game.
    const waveScript = `
      local torso = game.Players.LocalPlayer.Character.Torso
      local origin = torso.Position + Vector3.new(0, 0, -20)
      local floor = Instance.new('Part') floor.Anchored = true floor.Size = Vector3.new(120, 1, 120) floor.Position = origin + Vector3.new(0, -2, 0) floor.Parent = workspace
      math.randomseed(tick() * 1000 % 100000)
      local wave = 0
      local function spawnWave()
        wave = wave + 1
        local parts = {}
        for i = 1, 130 do
          local p = Instance.new('Part')
          local s = 1 + math.random() * 6
          -- overlapping rubble: positions crowded into a small volume
          p.Size = Vector3.new(s, 0.6 + math.random() * 3, s)
          p.Position = origin + Vector3.new((math.random() - 0.5) * 40, 1 + math.random() * 14, (math.random() - 0.5) * 40)
          p.CFrame = CFrame.new(p.Position) * CFrame.fromEulerAnglesXYZ(math.random() * 6, math.random() * 6, math.random() * 6)
          p.Parent = workspace
          parts[#parts + 1] = p
        end
        for i = 2, #parts, 3 do local w = Instance.new('Weld') w.Part0 = parts[i - 1] w.Part1 = parts[i] w.Parent = workspace end
        if #parts > 0 then parts[1].Anchored = true end
        -- drop a heavy welded chunk on the character
        local chunk = Instance.new('Part') chunk.Anchored = false chunk.Size = Vector3.new(8, 2, 8)
        chunk.Position = torso.Position + Vector3.new(0, 45, 0) chunk.Parent = workspace
        for i = 1, 12 do local extra = Instance.new('Part') extra.Size = Vector3.new(4, 2, 4) extra.Position = chunk.Position + Vector3.new(i * 4 - 12, 0, 0) extra.Parent = workspace local w2 = Instance.new('Weld') w2.Part0 = chunk w2.Part1 = extra w2.Parent = workspace end
        print('[FLSTRESS] wave ' .. wave .. ' parts ' .. #parts)
      end
      spawnWave()
      spawn(function()
        local t0 = time()
        local maxSeen, minHp = 0, 100
        local startPos = torso.Position
        while time() - t0 < ${SECONDS} do
          local c = game.Players.LocalPlayer.Character
          local t = c and c:FindFirstChild('Torso')
          local h = c and c:FindFirstChild('Humanoid')
          if t then
            local v = t.Velocity
            local sp = math.sqrt(v.x * v.x + v.y * v.y + v.z * v.z)
            if sp > maxSeen then maxSeen = sp end
            if h and h.Health < minHp then minHp = h.Health end
            if sp > 100 then
              print(string.format('[FLSPIKE] t=%.1f speed=%.1f y=%.1f hp=%.1f', time() - t0, sp, t.Position.y, h and h.Health or -1))
              local near = 0
              for _, q in ipairs(workspace:GetChildren()) do
                if q.className == 'Part' and near < 6 then
                  local d = (q.Position - t.Position).magnitude
                  if d < 10 then near = near + 1
                    local qv = q.Velocity
                    print(string.format('[FLSPIKE]  near d=%.1f v=%.1f anch=%s size=%.1fx%.1fx%.1f y=%.2f',
                      d, math.sqrt(qv.x^2 + qv.y^2 + qv.z^2), tostring(q.Anchored), q.Size.x, q.Size.y, q.Size.z, q.Position.y))
                  end
                end
              end
            end
          end
          wait(0.03)
        end
        local endPos = torso.Position
        print(string.format('[FLSTRESS] done maxSpeed=%.1f minHp=%.1f displacement=%.1f', maxSeen, minHp, (endPos - startPos).magnitude))
      end)
      spawn(function()
        local t0 = time()
        while time() - t0 < ${SECONDS} do
          local c = game.Players.LocalPlayer.Character
          local h = c and c:FindFirstChild('Humanoid')
          if h then h:MoveTo(origin + Vector3.new((math.random() - 0.5) * 90, 4, (math.random() - 0.5) * 90)) end
          wait(2)
        end
      end)
      spawn(function()
        local t0 = time()
        while time() - t0 < ${SECONDS} do
          wait(10)
          spawnWave()
        end
      end)
    `;
    const waveRc = await run(waveScript);
    if (!waveRc) { console.log('waveScript failed; tail:'); for (const l of lines.slice(-12)) console.log(l); }
    await sleep((SECONDS + 12) * 1000);
    const spikes = lines.filter(l => l.includes('[FLSPIKE]'));
    const finished = lines.filter(l => l.includes('[FLSTRESS] done')).pop();
    console.log(finished || '(stress loop did not finish)');
    console.log(`waves: ${lines.filter(l => l.includes('[FLSTRESS] wave')).length}, spike lines: ${spikes.length}`);
    for (const s of spikes.slice(0, 10)) console.log(s);
    console.log(spikes.length ? 'FLING_SPIKES_OBSERVED' : 'no spike above 100 studs/s');
  } finally {
    if (browser) await browser.close();
    site.closeAllConnections(); site.close();
  }
}
main().catch(e => { console.error(e.stack || e); process.exitCode = 1; });

