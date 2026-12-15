// Long Humanoid stability run per physics mode (0 = 2008 kernel reference):
// stand, walk/turn/stop, jumps (single, held), wall bumps, loose parts, and a
// free roam from spawn on the loaded map. Reports per phase the max torso tilt
// (deg from world up), max rise above the pre-phase height and max up speed.
// Usage: node test_humanoid_stability.cjs BUILD_DIR MODE [crossroads|physics] [phases,csv]
// Prints one "R {json}" line. Compare modes with: ... --table FILE...
'use strict';
const fs = require('fs'), path = require('path');
const ROOT = path.resolve(__dirname, '../../../..');
const NAMES = ['2008', 'PGS', 'Jolt', 'Bullet'];
const MAPS = {
  crossroads: 'work/wasm-client/stable-build/maps/2006m-crossroads.rbxl',
  physics: (() => {   // uploads move between owner folders
    const up = 'work/wasm-client/stable-build/games/uploads';
    for (const d of fs.readdirSync(path.join(ROOT, up)))
      if (fs.existsSync(path.join(ROOT, up, d, 'physics-test-6ae8f1.rbxl'))) return `${up}/${d}/physics-test-6ae8f1.rbxl`;
  })(),
};

if (process.argv[2] === '--table') {
  const rows = process.argv.slice(3).flatMap(f => fs.readFileSync(f, 'utf8').split('\n').filter(l => l.startsWith('R ')).map(l => JSON.parse(l.slice(2))));
  for (const map of [...new Set(rows.map(r => r.map))]) {
    console.log(`\n${map}: tilt deg / rise studs`);
    const rs = rows.filter(r => r.map === map).sort((a, b) => a.mode - b.mode);
    console.log('phase'.padEnd(12) + rs.map(r => NAMES[r.mode].padStart(14)).join(''));
    for (const p of Object.keys(rs[0].phases))
      console.log(p.padEnd(12) + rs.map(r => { const q = r.phases[p]; return (q ? `${q.tilt.toFixed(1)}/${q.rise.toFixed(1)}` : '-').padStart(14); }).join(''));
  }
  process.exit(0);
}

const BUILD = path.resolve(ROOT, process.argv[2]);
const MODE = +process.argv[3];
const MAP = process.argv[4] || 'crossroads';
const ONLY = process.argv[5] && process.argv[5].split(',');
const DT = 1 / 60;

(async () => {
  const lines = [];
  const mod = await require(path.join(BUILD, 'roconstruct2008.js'))({
    wasmBinary: fs.readFileSync(path.join(BUILD, 'roconstruct2008.wasm')),
    locateFile: n => path.join(BUILD, n),
    print: s => { if (s.includes('[W]')) lines.push(s.slice(s.indexOf('[W]') + 3).trim()); else if (process.env.VERBOSE) console.log(s); },
    printErr: s => { if (process.env.VERBOSE) console.log('E', s); },
  });
  const exec = s => { const n = mod.lengthBytesUTF8(s) + 1, p = mod._malloc(n); mod.stringToUTF8(s, p, n); mod._rbx_exec_script(p); mod._free(p); };
  mod._rbx_init_headless(); mod._rbx_set_play_solo(1);
  const xml = fs.readFileSync(path.join(ROOT, MAPS[MAP])), xp = mod._malloc(xml.length); mod.HEAPU8.set(xml, xp);
  mod._rbx_load_rbxl(xp, xml.length); mod._free(xp);
  mod._rc_set_physics_mode(MODE);
  exec(`game:GetService('RunService'):Run()
    _G.P = game:GetService('Players'):CreateLocalPlayer(0)
    pcall(function() _G.P:LoadCharacter() end)`);
  const steps = n => { for (let i = 0; i < n; i++) mod._rbx_step(DT); };
  steps(120);

  const sample = () => {
    lines.length = 0;
    exec(`local c = game.Players.LocalPlayer.Character local t = c and c:FindFirstChild('Torso') local h = c and c:FindFirstChild('Humanoid')
      if not t or not h then print('[W] S nil') return end
      local p = t.Position local x,y,z,r00,r01,r02,r10,r11,r12 = t.CFrame:components() local v = t.Velocity
      print(string.format('[W] S %.3f %.3f %.3f %.5f %.3f %.3f %.3f %.3f', p.x, p.y, p.z, r11, h.Health, v.x, v.y, v.z))`);
    const l = lines.find(l => l.startsWith('S '));
    if (!l || l === 'S nil') return null;
    const [x, y, z, up, hp, vx, vy, vz] = l.slice(2).split(' ').map(Number);
    return { x, y, z, hp, vy, hs: Math.hypot(vx, vz), tilt: Math.acos(Math.max(-1, Math.min(1, up))) * 180 / Math.PI };
  };

  const out = { mode: MODE, map: MAP, phases: {} };
  let cur = null, base = 0;
  // Advance n frames, sampling every other frame into the current phase.
  const run = (n, each) => {
    let s = null;
    for (let i = 0; i < n; i += 2) {
      if (each) each(i);
      steps(2); s = sample();
      if (!s) { cur.lost = true; continue; }
      if (s.tilt > cur.tilt) { cur.tilt = s.tilt; cur.tiltAt = +(cur.frames / 60).toFixed(2); }
      cur.rise = Math.max(cur.rise, s.y - base);
      cur.vy = Math.max(cur.vy, s.vy);
      cur.hp = Math.min(cur.hp, s.hp);
      cur.frames += 2;
      if (process.env.TRACE) console.log('T', (cur.frames / 60).toFixed(2), s.x.toFixed(2), s.y.toFixed(2), s.z.toFixed(2), 'tilt', s.tilt.toFixed(1), 'vy', s.vy.toFixed(1), 'hs', s.hs.toFixed(1));
    }
    return s;
  };
  const lua = s => exec(`local c = game.Players.LocalPlayer.Character local h = c.Humanoid local t = c.Torso local O = _G.WO ${s}`);
  const moveTo = (x, z) => lua(`h:MoveTo(O + Vector3.new(${x}, 0, ${z}), workspace.WalkPlate)`);
  const stop = () => lua(`h:MoveTo(t.Position + Vector3.new(0.3, 0, 0.3), workspace.WalkPlate)`);   // MoveTo(own position) is NaN in the kernel
  const jump = () => lua(`h.Jump = true`);
  const home = () => lua(`for _, x in pairs(workspace:GetChildren()) do if x.Name == 'Obstacle' then x:Remove() end end
    t.CFrame = CFrame.new(O) t.Velocity = Vector3.new(0,0,0) t.RotVelocity = Vector3.new(0,0,0) h:MoveTo(O + Vector3.new(0.3, 0, 0.3), workspace.WalkPlate)`);
  // Isolated baseplate (the map stays loaded).
  exec(`local f = Instance.new('Part') f.Name = 'WalkPlate' f.Anchored = true f.Size = Vector3.new(200, 2, 200)
    f.Position = Vector3.new(2000, -1, 2000) f.Parent = workspace _G.WO = Vector3.new(2000, 3, 2000)`);
  const block = (x, y, z, sx, sy, sz, anchored) => lua(`local p = Instance.new('Part') p.Name = 'Obstacle' p.Anchored = ${anchored}
    p.formFactor = Enum.FormFactor.Custom p.Size = Vector3.new(${sx}, ${sy}, ${sz}) p.CFrame = CFrame.new(2000 + ${x}, ${y}, 2000 + ${z}) p.Parent = workspace`);

  // Small deterministic generator for the roam phases.
  let seed = 7; const rnd = () => (seed = (seed * 48271) % 2147483647) / 2147483647;

  const phases = {
    // Free roam from the spawn on the loaded map itself.
    roam() {
      for (let i = 0; i < 24; i++) {
        const a = rnd() * Math.PI * 2;
        lua(`h:MoveTo(t.Position + Vector3.new(${(Math.cos(a) * 30).toFixed(2)}, 0, ${(Math.sin(a) * 30).toFixed(2)}), workspace:FindFirstChild('WalkPlate'))`);
        const s = run(60); if (s) base = Math.min(base, s.y);
        if (rnd() < 0.5) { const q = sample(); if (q && Math.abs(q.vy) < 1) base = q.y; jump(); run(50); }
      }
    },
    stand() { run(300); },
    walk() {
      for (const [x, z] of [[20, 0], [20, 20], [0, 20], [0, 0], [20, 20], [0, 0], [-20, 0], [20, 0], [0, 0]]) { moveTo(x, z); run(90); }
      for (let i = 0; i < 12; i++) { moveTo(i % 2 ? -10 : 10, 0); run(20); }     // rapid reversals
      for (let i = 0; i < 6; i++) { moveTo(20, 0); run(20); stop(); run(20); }   // start / stop
    },
    jump() { for (let i = 0; i < 4; i++) { jump(); run(90); } },
    jumpHeld() { run(360, () => jump()); run(90); },
    jumpRun() { for (const x of [25, -25, 25]) { moveTo(x, 0); run(30); jump(); run(80); } },
    wall() {
      block(12, 10, 0, 2, 20, 40, true);
      moveTo(30, 0); run(180); jump(); run(90); run(180, () => jump()); run(60);
      moveTo(30, 25); run(120);   // slide along it
    },
    ledge() {   // hip-height block: hover ray and hips hit it
      block(10, 1, 0, 4, 2, 12, true);
      moveTo(30, 0); run(90); jump(); run(120); moveTo(0, 0); run(150);
    },
    loose() {
      for (let i = 0; i < 8; i++) block(8 + (i % 4) * 1.5, 0.7 + Math.floor(i / 4) * 1.3, (i % 3) - 1, 2, 1.2, 2, false);
      run(30); moveTo(30, 0); run(150); jump(); run(60); moveTo(0, 0); run(150); jump(); run(90);
    },
    onParts() {   // jump while standing on a loose pile
      for (let i = 0; i < 6; i++) block(0, 0.6 + i * 0.05, -3 + i * 1.2 + 10, 6, 1.2, 1.2, false);
      moveTo(0, 10); run(120); stop(); for (let i = 0; i < 3; i++) { jump(); run(80); }
    },
  };
  for (const [name, fn] of Object.entries(phases)) {
    if (ONLY && !ONLY.includes(name)) continue;
    if (name !== 'roam') { home(); run_quiet(60); }
    cur = { tilt: 0, rise: -1e9, vy: 0, hp: 100, frames: 0 };
    const s0 = sample(); if (!s0) { out.phases[name] = { tilt: 180, rise: 0, vy: 0, hp: 0, lost: true }; continue; }
    base = s0.y;
    fn();
    const end = sample(); if (end) { cur.end = [+end.x.toFixed(1), +end.y.toFixed(2), +end.z.toFixed(1)]; cur.endTilt = +end.tilt.toFixed(1); }
    out.phases[name] = cur;
    if (process.env.PROGRESS) console.log(name, JSON.stringify(cur));
  }
  function run_quiet(n) {
    for (let i = 0; i < n; i++) { steps(1); if (process.env.TRACE) { const s = sample(); if (s) console.log("H", i, s.x.toFixed(2), s.y.toFixed(2), s.z.toFixed(2), "tilt", s.tilt.toFixed(1), "vy", s.vy.toFixed(1), "hs", s.hs.toFixed(1)); } }
  }
  console.log('R ' + JSON.stringify(out));
  process.exit(0);
})();
