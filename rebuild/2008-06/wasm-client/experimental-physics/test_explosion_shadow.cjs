// Exercise the actual Explosion service, including joint destruction and its
// accumulated impulses, rather than simulating a direct Velocity assignment.
'use strict';
const assert = require('assert');
const fs = require('fs');
const path = require('path');
const build = path.resolve(process.argv[2]);
const mode = Number(process.argv[3] || 0);
(async () => {
  const mod = await require(path.join(build, 'roconstruct2008.js'))({
    wasmBinary: fs.readFileSync(path.join(build, 'roconstruct2008.wasm')),
    locateFile: n => path.join(build, n), print: () => {}, printErr: () => {},
  });
  assert.equal(mod._rbx_init_headless(), 1);
  if (process.argv[4]) {
    const xml = fs.readFileSync(path.resolve(process.argv[4])), p = mod._malloc(xml.length);
    mod.HEAPU8.set(xml, p); assert.equal(mod._rbx_load_rbxl(p, xml.length), 1); mod._free(p);
  }
  function run(code) {
    const p = mod._malloc(mod.lengthBytesUTF8(code) + 1);
    mod.stringToUTF8(code, p, mod.lengthBytesUTF8(code) + 1);
    const result = mod._rbx_exec_script(p); mod._free(p); assert.equal(result, 1);
  }
  run("local a=Instance.new('Part') a.Name='BlastA' a.Size=Vector3.new(2,2,2) a.Position=Vector3.new(1003,100,1000) a.Parent=workspace " +
      "local b=Instance.new('Part') b.Name='BlastB' b.Size=Vector3.new(2,2,2) b.Position=Vector3.new(1005,100,1000) b.Parent=workspace " +
      "local w=Instance.new('Weld') w.Name='BlastWeld' w.Part0=a w.Part1=b w.C0=CFrame.new(2,0,0) w.Parent=workspace " +
      "game:GetService('RunService'):Run()");
  assert.equal(mod._rc_set_physics_mode(mode), 1);
  const ws = JSON.parse(mod.UTF8ToString(mod._rbx_tree_children(0))).find(x => x.cls === 'Workspace');
  const cp = mod._malloc(4);
  function snapshot() {
    assert.equal(mod._rc_world2008_snapshot(ws.id, 0, 0, cp), 1);
    const count = mod.HEAP32[cp / 4], p = mod._malloc(count * 120), out = [];
    assert.equal(mod._rc_world2008_snapshot(ws.id, p, count, cp), 1);
    for (let i = 0; i < count; i++) {
      const n = p / 4 + i * 30;
      out.push({id: mod.HEAP32[n] >>> 0, x: mod.HEAPF32[n+9], y: mod.HEAPF32[n+10], z: mod.HEAPF32[n+11], vx: mod.HEAPF32[n+21]});
    }
    mod._free(p); return out;
  }
  for (let i = 0; i < 5; i++) assert.equal(mod._rbx_step(1/60), 1);
  const before = snapshot().find(p => p.x > 1002 && p.x < 1004 && Math.abs(p.z - 1000) < 1);
  assert.ok(before, 'blast target exists');
  assert.equal(mod._rc_world2008_joints(ws.id, 0, 0, cp), 1);
  const jointsBefore = mod.HEAP32[cp / 4];
  assert.ok(jointsBefore > 0, 'target begins welded');
  run("local e=Instance.new('Explosion') e.Position=Vector3.new(1000,100,1000) e.BlastRadius=12 e.BlastPressure=500000 e.Parent=workspace");
  let peak = 0, last;
  for (let i = 0; i < 30; i++) {
    assert.equal(mod._rbx_step(1/60), 1);
    last = snapshot().find(p => p.id === before.id);
    assert.ok(last, 'blast target survived');
    peak = Math.max(peak, last.vx);
  }
  console.log(`explosion mode ${mode}: peak outward velocity ${peak.toFixed(2)}, displacement ${(last.x-before.x).toFixed(2)}`);
  assert.equal(mod._rc_world2008_joints(ws.id, 0, 0, cp), 1);
  assert.ok(mod.HEAP32[cp / 4] < jointsBefore, 'explosion broke the weld');
  assert.ok(peak > 2 && last.x > before.x + 0.5, 'actual explosion propels the part outward');
  assert.ok(peak < 100, 'the explosion impulse is consumed once, not reapplied every tick');
  mod._free(cp);
})().catch(e => { console.error(e.stack || e); process.exitCode = 1; });
