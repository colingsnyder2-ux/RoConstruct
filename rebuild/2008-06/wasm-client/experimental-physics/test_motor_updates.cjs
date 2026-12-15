// A motor target is a runtime input, not a reason to rebuild the world.
'use strict';
const assert = require('assert');
const fs = require('fs');
const path = require('path');
const build = path.resolve(process.argv[2]), mode = Number(process.argv[3]);
(async () => {
  const mod = await require(path.join(build, 'roconstruct2008.js'))({
    wasmBinary: fs.readFileSync(path.join(build, 'roconstruct2008.wasm')),
    locateFile: n => path.join(build, n), print: () => {}, printErr: () => {},
  });
  assert.equal(mod._rbx_init_headless(), 1);
  function run(code) {
    const p = mod._malloc(mod.lengthBytesUTF8(code) + 1);
    mod.stringToUTF8(code, p, mod.lengthBytesUTF8(code) + 1);
    const result = mod._rbx_exec_script(p); mod._free(p); assert.equal(result, 1);
  }
  run("local a=Instance.new('Part') a.Name='MotorBase' a.Anchored=true a.Size=Vector3.new(2,2,2) a.Position=Vector3.new(100,100,100) a.Parent=workspace " +
      "local b=Instance.new('Part') b.Name='MotorArm' b.Size=Vector3.new(4,1,1) b.Position=Vector3.new(104,100,100) b.Parent=workspace " +
      "local m=Instance.new('Motor') m.Name='TestMotor' m.Part0=a m.Part1=b m.C1=CFrame.new(-4,0,0) m.MaxVelocity=3 m.DesiredAngle=0 m.Parent=workspace " +
      "game:GetService('RunService'):Run()");
  assert.equal(mod._rc_set_physics_mode(mode), 1);
  const ws = JSON.parse(mod.UTF8ToString(mod._rbx_tree_children(0))).find(x => x.cls === 'Workspace');
  const cp = mod._malloc(4);
  function arm() {
    assert.equal(mod._rc_world2008_snapshot(ws.id, 0, 0, cp), 1);
    const n = mod.HEAP32[cp/4], p = mod._malloc(n * 120);
    assert.equal(mod._rc_world2008_snapshot(ws.id, p, n, cp), 1);
    let result;
    for (let i = 0; i < n; i++) {
      const j = p/4+i*30, x = mod.HEAPF32[j+9], y = mod.HEAPF32[j+10], z = mod.HEAPF32[j+11];
      if (!mod.HEAP32[j+3] && Math.abs(z-100) < 10) result = [x,y,z];
    }
    mod._free(p); assert.ok(result, 'arm exists'); return result;
  }
  // Let the arm settle and the shadow enter its idle fast path first.
  for (let i = 0; i < 240; i++) assert.equal(mod._rbx_step(1/60), 1);
  const before = arm();
  run('workspace.TestMotor.DesiredAngle=2');
  for (let i = 0; i < 90; i++) assert.equal(mod._rbx_step(1/60), 1);
  const after = arm(), distance = Math.hypot(...after.map((v, i) => v-before[i]));
  console.log(`motor mode ${mode}: target change moved arm ${distance.toFixed(2)} studs`);
  assert.ok(distance > 0.5, 'changing motor target moves arm');
  mod._free(cp);
})().catch(e => { console.error(e.stack || e); process.exitCode = 1; });
