// Headless Humanoid walk regression across physics modes (0 = 2008 kernel,
// 1 = 2016 PGS, 2 = Jolt, 3 = Bullet). Play Solo character on a flat anchored
// baseplate (Crossroads loaded, then teleported to an isolated plate):
// stand 5 s (upright, no drift), walk a 20-stud square via Humanoid:MoveTo,
// jump once. PASS = every waypoint reached, upright (torso up . world up >
// 0.9) throughout, health 100.
// Usage: node test_humanoid_walk.cjs [BUILD_DIR] [modes=0,1,2,3] [--crossroads | --bare]
// (--bare removes the Crossroads map for fast iteration; PGS on the full map
// takes ~35 min of wall time.)
'use strict';
const fs = require('fs'), path = require('path');
const ROOT = path.resolve(__dirname, '../../../..');
const BUILD = path.resolve(ROOT, process.argv[2] || 'work/wasm-client/experimental-solvers-link-only');
const MODES = (process.argv[3] || '0,1,2,3').split(',').map(Number);
const ON_MAP = process.argv.includes('--crossroads');
const MAP = path.join(ROOT, 'work/wasm-client/stable-build/maps/2006m-crossroads.rbxl');
const DT = 1 / 60, TOL = 3, LEG_TIMEOUT = 8, MIN_UP = 0.9;

async function runMode(mode) {
  const lines = [];
  const mod = await require(path.join(BUILD, 'roconstruct2008.js'))({
    wasmBinary: fs.readFileSync(path.join(BUILD, 'roconstruct2008.wasm')),
    locateFile: n => path.join(BUILD, n),
    print: s => { if (s.includes('[W]')) lines.push(s.slice(s.indexOf('[W]') + 3).trim()); else if (/rror/.test(s) && process.env.VERBOSE) console.log(s); },
    printErr: s => { if (process.env.VERBOSE) console.log('E', s); },
  });
  const exec = s => { const n = mod.lengthBytesUTF8(s) + 1, p = mod._malloc(n); mod.stringToUTF8(s, p, n); mod._rbx_exec_script(p); mod._free(p); };
  mod._rbx_init_headless(); mod._rbx_set_play_solo(1);
  const xml = fs.readFileSync(MAP), xp = mod._malloc(xml.length); mod.HEAPU8.set(xml, xp);
  mod._rbx_load_rbxl(xp, xml.length); mod._free(xp);
  mod._rc_set_physics_mode(mode);
  for (let i = 0; i < 30; i++) mod._rbx_step(DT);
  // Origin: isolated plate far from the map, or the live spawn on Crossroads.
  exec(`
    local c = game.Players.LocalPlayer.Character
    local O
    if ${ON_MAP ? 'true' : 'false'} then O = c.Torso.Position else
      local f = Instance.new('Part') f.Name = 'WalkPlate' f.Anchored = true f.Size = Vector3.new(120, 2, 120)
      f.Position = Vector3.new(2000, -1, 2000) f.Parent = workspace
      O = Vector3.new(2000, 3, 2000)
      c.Torso.CFrame = CFrame.new(O)
    end
    if ${process.argv.includes('--bare') ? 'true' : 'false'} then   -- fast iteration: drop the map
      for _, x in pairs(workspace:GetChildren()) do
        if x ~= c and x.Name ~= 'WalkPlate' and x.className ~= 'Camera' and x.className ~= 'Terrain' then pcall(function() x:Remove() end) end
      end
    end
    _G.WO = O
    print('[W] origin ' .. O.x .. ' ' .. O.y .. ' ' .. O.z)`);
  const sample = () => {
    exec(`local c = game.Players.LocalPlayer.Character local t = c and c:FindFirstChild('Torso') local h = c and c:FindFirstChild('Humanoid')
      if not t or not h then print('[W] S nil') return end
      local p = t.Position local x,y,z,r00,r01,r02,r10,r11,r12,r20,r21,r22 = t.CFrame:components()
      print(string.format('[W] S %.3f %.3f %.3f %.4f %.3f %.3f %.3f %.3f', p.x, p.y, p.z, r11, h.Health, t.Velocity.magnitude, -r02, -r22))`);
    const l = lines.pop();
    if (!l || !l.startsWith('S ') || l === 'S nil') return null;
    const v = l.slice(2).split(' ').map(Number);
    return { x: v[0], y: v[1], z: v[2], up: v[3], hp: v[4], speed: v[5], lx: v[6], lz: v[7] };
  };
  const steps = n => { for (let i = 0; i < n; i++) mod._rbx_step(DT); };
  const origin = lines.find(l => l.startsWith('origin')).split(' ').slice(1).map(Number);
  const r = { mode, minUp: 1, minHp: 100, legs: [], jump: 0, drift: 0, notes: [] };
  const track = s => { if (!s) return; r.minUp = Math.min(r.minUp, s.up); r.minHp = Math.min(r.minHp, s.hp); };
  const t0 = Date.now();
  // 1. Stand 5 s.
  steps(30);
  const s0 = sample(); track(s0);
  let s = s0;
  for (let i = 0; i < 9; i++) { steps(30); s = sample(); track(s); }
  r.drift = s0 && s ? Math.hypot(s.x - s0.x, s.z - s0.z) : NaN;
  r.standUp = r.minUp;
  // 2. Square walk via MoveTo (turns at each corner).
  const sq = [[20, 0], [20, 20], [0, 20], [0, 0]];
  let headings = [];
  for (const [dx, dz] of sq) {
    const tx = origin[0] + dx, tz = origin[2] + dz;
    exec(`local h = game.Players.LocalPlayer.Character.Humanoid h:MoveTo(Vector3.new(${tx}, ${origin[1]}, ${tz}), workspace:FindFirstChild('WalkPlate') or workspace)`);
    let reached = false, t = 0, best = 1e9;
    while (t < LEG_TIMEOUT) {
      steps(6); t += 6 * DT;
      s = sample(); track(s);
      if (!s) break;
      const d = Math.hypot(s.x - tx, s.z - tz); best = Math.min(best, d);
      if (s.speed > 4) headings.push({ lx: s.lx, lz: s.lz, dx: tx, dz: tz, x: s.x, z: s.z });
      if (d < TOL) { reached = true; break; }
    }
    r.legs.push({ reached, t: +t.toFixed(2), best: +best.toFixed(1) });
  }
  // Facing: torso look vector should roughly follow the walk direction.
  const facing = headings.map(h => { const mx = h.dx - h.x, mz = h.dz - h.z, m = Math.hypot(mx, mz) || 1; return (h.lx * mx + h.lz * mz) / m; });
  r.facing = facing.length ? facing.filter(f => f > 0.7).length / facing.length : 0;
  // 3. Jump once.
  steps(30); const sj = sample(); track(sj);
  exec(`game.Players.LocalPlayer.Character.Humanoid.Jump = true`);
  let peak = sj ? sj.y : 0;
  for (let i = 0; i < 20; i++) { steps(3); const q = sample(); track(q); if (q) peak = Math.max(peak, q.y); }
  r.jump = sj ? peak - sj.y : 0;
  steps(90); s = sample(); track(s);
  r.wall = ((Date.now() - t0) / 1000).toFixed(1);
  r.pass = r.legs.every(l => l.reached) && r.minUp > MIN_UP && r.minHp >= 100 && r.drift < 1 && r.jump > 2;
  return r;
}

(async () => {
  const rows = [];
  for (const m of MODES) {
    let r;
    try { r = await runMode(m); } catch (e) { r = { mode: m, pass: false, err: String(e && e.message || e) }; }
    rows.push(r);
    console.log(JSON.stringify(r));
  }
  const name = ['2008', 'PGS', 'Jolt', 'Bullet'];
  console.log('\nmode     | stand minUp drift | legs reached (t/best)          | minUp  | hp  | facing | jump | wall s | result');
  for (const r of rows) {
    if (r.err) { console.log(`${r.mode} ${name[r.mode]} | ERROR ${r.err}`); continue; }
    const legs = r.legs.map(l => (l.reached ? 'Y' : 'N') + l.t + '/' + l.best).join(' ');
    console.log(`${r.mode} ${name[r.mode].padEnd(6)} | ${r.standUp.toFixed(3)} ${r.drift.toFixed(2).padStart(6)} | ${legs.padEnd(30)} | ${r.minUp.toFixed(3)} | ${r.minHp.toFixed(0).padStart(3)} | ${(r.facing * 100).toFixed(0).padStart(5)}% | ${r.jump.toFixed(1).padStart(4)} | ${String(r.wall).padStart(6)} | ${r.pass ? 'PASS' : 'FAIL'}`);
  }
  console.log(rows.every(r => r.pass) ? 'HUMANOID_WALK_PASS' : 'HUMANOID_WALK_FAIL');
  process.exitCode = rows.every(r => r.pass) ? 0 : 1;
})();
