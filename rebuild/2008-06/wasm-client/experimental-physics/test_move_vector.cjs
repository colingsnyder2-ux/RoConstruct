// Headless check of the browser export rbx_set_move_vector(x, z, magnitude) (mobile stick).
// Play Solo on a flat plate: (0,1,1) for 3 s must walk along the camera's flattened look vector at ~16 studs/s,
// (1,0,0.5) must walk to the camera's right at ~8 studs/s, magnitude 0 must stop. Then W must still walk (keys
// unchanged). Usage: node test_move_vector.cjs BUILD_DIR [physmode=0]
'use strict';
const fs = require('fs'), path = require('path');
const ROOT = path.resolve(__dirname, '../../../..');
const BUILD = path.resolve(ROOT, process.argv[2] || 'work/wasm-client/experimental-solvers-link-only');
const MODE = +(process.argv[3] || 0), DT = 1 / 60;
(async () => {
  const lines = [];
  const mod = await require(path.join(BUILD, 'roconstruct2008.js'))({ wasmBinary: fs.readFileSync(path.join(BUILD, 'roconstruct2008.wasm')), locateFile: n => path.join(BUILD, n),
    print: s => { if (s.includes('[M]')) lines.push(s.slice(s.indexOf('[M]') + 3).trim()); }, printErr: () => {} });
  if (!mod._rbx_set_move_vector) { console.log('MOVE_VECTOR_FAIL: _rbx_set_move_vector not exported'); process.exitCode = 1; return; }
  const exec = s => { const n = mod.lengthBytesUTF8(s) + 1, p = mod._malloc(n); mod.stringToUTF8(s, p, n); mod._rbx_exec_script(p); mod._free(p); };
  mod._rbx_init_headless(); mod._rbx_set_play_solo(1);
  const xml = fs.readFileSync(path.join(ROOT, 'work/wasm-client/stable-build/maps/2006m-crossroads.rbxl')), xp = mod._malloc(xml.length);
  mod.HEAPU8.set(xml, xp); mod._rbx_load_rbxl(xp, xml.length); mod._free(xp);
  mod._rc_set_physics_mode(MODE);
  for (let i = 0; i < 30; i++) mod._rbx_step(DT);
  exec(`local c = game.Players.LocalPlayer.Character
    local f = Instance.new('Part') f.Name = 'MvPlate' f.Anchored = true f.Size = Vector3.new(200, 2, 200) f.Position = Vector3.new(2000, -1, 2000) f.Parent = workspace
    c.Torso.CFrame = CFrame.new(2000, 3, 2000)
    for _, x in pairs(workspace:GetChildren()) do if x ~= c and x.Name ~= 'MvPlate' and x.className ~= 'Camera' then pcall(function() x:Remove() end) end end`);
  const steps = n => { for (let i = 0; i < n; i++) mod._rbx_step(DT); };
  const sample = () => {
    exec(`local t = game.Players.LocalPlayer.Character.Torso local cf = workspace.CurrentCamera.CoordinateFrame
      local x,y,z,r00,r01,r02,r10,r11,r12,r20,r21,r22 = cf:components()
      print(string.format('[M] %.3f %.3f %.3f %.4f %.4f', t.Position.x, t.Position.y, t.Position.z, -r02, -r22))`);
    const v = lines.pop().split(' ').map(Number); return { x: v[0], y: v[1], z: v[2], lx: v[3], lz: v[4] };
  };
  steps(60);
  const phase = (label, args, secs) => {
    if (args) mod._rbx_set_move_vector(...args);
    steps(30);                                  // accelerate / settle
    // The follow camera swings as the character turns (same as A/D keys), so judge each 1/6 s interval against
    // the camera at that interval's start; speed = path length / time.
    let path = 0, along = 0, right = 0, n = 0, a = sample();
    for (let t = 0; t < secs * 60; t += 10) {
      steps(10); const b = sample();
      const dx = b.x - a.x, dz = b.z - a.z, d = Math.hypot(dx, dz);
      const f = Math.hypot(a.lx, a.lz) || 1, fx = a.lx / f, fz = a.lz / f;   // camera forward (flattened)
      path += d;
      if (d > 1e-3) { along += (dx * fx + dz * fz) / d; right += (dx * -fz + dz * fx) / d; n++; }   // right = (-fz, fx)
      a = b;
    }
    const speed = path / secs;
    return { label, speed: +speed.toFixed(2), along: +(n ? along / n : 0).toFixed(3), right: +(n ? right / n : 0).toFixed(3) };
  };
  const r = [];
  r.push(phase('fwd (0,1,1)', [0, 1, 1], 2.5));
  r.push(phase('right (1,0,0.5)', [1, 0, 0.5], 2.5));
  r.push(phase('stop (mag 0)', [0, 0, 0], 1.0));
  mod._rbx_input_key(119, 0, 1); r.push(phase('key W', null, 1.5)); mod._rbx_input_key(119, 0, 0);
  for (const p of r) console.log(JSON.stringify(p));
  const ok = r[0].speed > 14.5 && r[0].speed < 17.5 && r[0].along > 0.97 &&
             r[1].speed > 7 && r[1].speed < 9 && r[1].right > 0.97 &&
             r[2].speed < 0.5 && r[3].speed > 14.5 && r[3].along > 0.97;
  console.log(`physmode ${MODE}: ${ok ? 'MOVE_VECTOR_PASS' : 'MOVE_VECTOR_FAIL'}`);
  process.exitCode = ok ? 0 : 1;
})();
