// Checks that a private engine build can instantiate both linked solver APIs.
// It intentionally doesn't boot a place or touch the live server.
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');

async function main() {
  const build = path.resolve(process.argv[2] || 'work/wasm-client/experimental-solvers-build');
  const create = require(path.join(build, 'roconstruct2008.js'));
  const wasmBinary = fs.readFileSync(path.join(build, 'roconstruct2008.wasm'));
  const outLines = [];
  const mod = await create({wasmBinary, locateFile: name => path.join(build, name),
    print: text => { outLines.push(String(text)); }, printErr: text => console.error(text)});
  assert.equal(typeof mod._rc_pgs2016_solve, 'function');
  assert.equal(typeof mod._rc_pgs2016_contact_rows, 'function');
  assert.equal(typeof mod._rc_replication2016_priority, 'function');
  assert.equal(mod._rc_pgs2016_solve(0, 0, 0, 0, 0, 0, 20), 0);
  // wasm32 layouts from pgs2016_backend.h: body = 20 floats, row = 22
  // floats, and constraint = 3 uint32s + 2 bytes (4-byte aligned).
  const body = mod._malloc(160), constraint = mod._malloc(16), row = mod._malloc(88);
  try {
    mod.HEAPU8.fill(0, body, body + 160);
    mod.HEAPU8.fill(0, constraint, constraint + 16);
    mod.HEAPU8.fill(0, row, row + 88);
    const f = mod.HEAPF32, u = mod.HEAP32;
    f[body / 4] = 1; f[body / 4 + 7] = 1; f[body / 4 + 27] = 1;
    u[constraint / 4 + 1] = 1; mod.HEAPU8[constraint + 12] = 1;
    f[row / 4 + 1] = 1; f[row / 4 + 7] = -1;
    f[row / 4 + 12] = 3; f[row / 4 + 15] = 2; f[row / 4 + 17] = 2;
    f[row / 4 + 20] = 1; f[row / 4 + 21] = 1;
    assert.equal(mod._rc_pgs2016_solve(body, 2, constraint, 1, row, 1, 20), 1);
    assert.ok(Math.abs(f[row / 4 + 18] - 2) < 0.001);
    assert.ok(Math.abs(f[body / 4 + 9] - 2) < 0.001);
  } finally { mod._free(row); mod._free(constraint); mod._free(body); }
  const input = mod._malloc(52), priority = mod._malloc(8);
  try {
    mod.HEAPU8.fill(0, input, input + 52);
    mod.HEAPF32[input / 4] = 10;
    mod.HEAPF32[input / 4 + 3] = 9;
    mod.HEAPF32[input / 4 + 9] = 1;
    mod.HEAPF32[input / 4 + 11] = 10;
    mod.HEAPU8[input + 48] = 1;
    assert.equal(mod._rc_replication2016_priority(input, priority), 1);
    assert.ok(Math.abs(mod.HEAPF32[priority / 4] - 4 / 99) < 0.0001);
    assert.equal(mod.HEAPU8[priority + 4], 1);
  } finally { mod._free(priority); mod._free(input); }
  assert.equal(typeof mod._rc_jolt_create, 'function');
  assert.equal(typeof mod._rc_jolt_drain_contacts, 'function');
  // Solver/networking mode selection: defaults are the stock 2008 modes and
  // out-of-range values are rejected without changing the selection.
  assert.equal(typeof mod._rc_physics_mode, 'function');
  assert.equal(typeof mod._rc_set_physics_mode, 'function');
  assert.equal(typeof mod._rc_network_mode, 'function');
  assert.equal(typeof mod._rc_set_network_mode, 'function');
  assert.equal(typeof mod._rc_world2008_jolt_apply, 'function');
  assert.equal(typeof mod._rc_world2008_jolt_tick_calls, 'function');
  assert.equal(Number(mod._rc_world2008_jolt_tick_calls()), 0);
  assert.equal(mod._rc_physics_mode(), 0);
  assert.equal(mod._rc_set_physics_mode(99), 0);
  assert.equal(mod._rc_physics_mode(), 0);
  assert.equal(mod._rc_network_mode(), 0);
  assert.equal(mod._rc_set_network_mode(2), 1);
  assert.equal(mod._rc_network_mode(), 2);
  assert.equal(mod._rc_set_network_mode(0), 1);
  const world = mod._rc_jolt_create(-9.81);
  assert.notEqual(world, 0);
  const half = mod._malloc(12), floorPos = mod._malloc(12), boxPos = mod._malloc(12), state = mod._malloc(52);
  try {
    mod.HEAPF32.set([10, 0.5, 10], half / 4);
    mod.HEAPF32.set([0, -0.5, 0], floorPos / 4);
    mod.HEAPF32.set([0, 4, 0], boxPos / 4);
    const floor = mod._rc_jolt_add_box(world, half, floorPos, 0, 1);
    const sphere = mod._rc_jolt_add_sphere(world, 0.25, boxPos, 1, 0);
    assert.notEqual(floor >>> 0, 0xffffffff);
    assert.notEqual(sphere >>> 0, 0xffffffff);
    for (let i = 0; i < 120; i++) assert.equal(mod._rc_jolt_step(world, 1 / 60, 1), 1);
    assert.equal(mod._rc_jolt_get_state(world, sphere, state), 1);
    assert.ok(mod.HEAPF32[state / 4 + 1] > 0.15 && mod.HEAPF32[state / 4 + 1] < 0.35);
  } finally { mod._free(state); mod._free(boxPos); mod._free(floorPos); mod._free(half); }
  mod._rc_jolt_destroy(world);
  assert.equal(mod._rbx_init_headless(), 1, '2008 headless DataModel should initialize');
  const script = "local p=Instance.new('Part') p.Name='AnchoredProbe' p.Anchored=true p.Size=Vector3.new(4,2,6) p.Position=Vector3.new(5,10,15) p.Parent=workspace " +
    "local q=Instance.new('Part') q.Name='MovingProbe' q.Anchored=false q.CanCollide=false q.Position=Vector3.new(20,30,40) q.Velocity=Vector3.new(1,2,3) q.Parent=workspace";
  const scriptPtr = mod._malloc(mod.lengthBytesUTF8(script) + 1);
  mod.stringToUTF8(script, scriptPtr, mod.lengthBytesUTF8(script) + 1);
  assert.equal(mod._rbx_exec_script(scriptPtr), 1);
  mod._free(scriptPtr);
  const workspace = JSON.parse(mod.UTF8ToString(mod._rbx_tree_children(0))).find(item => item.cls === 'Workspace');
  assert.ok(workspace);
  const countPtr = mod._malloc(4);
  assert.equal(mod._rc_world2008_snapshot(workspace.id, 0, 0, countPtr), 1);
  const count = mod.HEAP32[countPtr / 4];
  assert.equal(count, 2);
  const snapshot = mod._malloc(count * 120);
  try {
    assert.equal(mod._rc_world2008_snapshot(workspace.id, snapshot, 1, countPtr), 0);
    assert.equal(mod._rc_world2008_snapshot(workspace.id, snapshot, count, countPtr), 1);
    const records = [];
    for (let i = 0; i < count; ++i) {
      const p = snapshot / 4 + i * 30;
      records.push({id: mod.HEAP32[p] >>> 0, geometry: mod.HEAP32[p + 2], anchored: mod.HEAP32[p + 3], collide: mod.HEAP32[p + 4], joints: mod.HEAP32[p + 5],
        size: Array.from(mod.HEAPF32.slice(p + 6, p + 9)), position: Array.from(mod.HEAPF32.slice(p + 9, p + 12)),
        velocity: Array.from(mod.HEAPF32.slice(p + 21, p + 24)), mass: mod.HEAPF32[p + 29]});
    }
    const a = records.find(item => Math.abs(item.position[0] - 5) < 0.001);
    const b = records.find(item => Math.abs(item.position[0] - 20) < 0.001);
    assert.ok(a && b);
    assert.equal(a.geometry, 2); assert.equal(a.anchored, 1); assert.equal(a.collide, 1);
    assert.equal(a.size[0], 4); assert.equal(a.size[2], 6);
    assert.equal(b.anchored, 0); assert.equal(b.collide, 0);
    assert.ok(b.velocity.every((v, i) => Math.abs(v - (i + 1)) < 0.001));
    assert.ok(b.mass > 0);
    // The Jolt shadow refuses to start until Jolt physics mode is selected.
    assert.equal(mod._rc_world2008_jolt_create(workspace.id, 0), 0, 'shadow refused outside Jolt mode');
    assert.equal(mod._rc_set_physics_mode(2), 1);
    const shadow = mod._rc_world2008_jolt_create(workspace.id, 0);
    assert.notEqual(shadow, 0, 'simple workspace should be supported in the detached shadow');
    const shadowState = mod._malloc(52);
    try {
      for (let i = 0; i < 60; ++i) assert.equal(mod._rc_world2008_jolt_step(shadow, 1 / 60, 1), 1);
      assert.equal(mod._rc_world2008_jolt_state(shadow, b.id, shadowState), 1);
      const x = mod.HEAPF32[shadowState / 4];
      assert.ok(x > 20.8 && x < 21.1, `shadow body moved with its 2008 velocity: ${x}`);
    } finally { mod._free(shadowState); mod._rc_world2008_jolt_destroy(shadow); }
    const weldScript = "workspace.AnchoredProbe.Anchored=false local w=Instance.new('Weld') w.Part0=workspace.AnchoredProbe w.Part1=workspace.MovingProbe w.Parent=workspace";
    const weldPtr = mod._malloc(mod.lengthBytesUTF8(weldScript) + 1);
    mod.stringToUTF8(weldScript, weldPtr, mod.lengthBytesUTF8(weldScript) + 1);
    assert.equal(mod._rbx_exec_script(weldPtr), 1);
    mod._free(weldPtr);
    assert.equal(mod._rc_world2008_snapshot(workspace.id, snapshot, count, countPtr), 1);
    assert.ok(mod.HEAP32[snapshot / 4 + 5] > 0 || mod.HEAP32[snapshot / 4 + 35] > 0);
    assert.equal(mod._rc_world2008_joints(workspace.id, 0, 0, countPtr), 1);
    assert.ok(mod.HEAP32[countPtr / 4] > 0);
    const welded = mod._rc_world2008_jolt_create(workspace.id, 0);
    assert.notEqual(welded, 0, 'welded workspace should be supported in the detached shadow');
    const stateA = mod._malloc(52), stateB = mod._malloc(52);
    try {
      assert.equal(mod._rc_world2008_jolt_state(welded, a.id, stateA), 1);
      assert.equal(mod._rc_world2008_jolt_state(welded, b.id, stateB), 1);
      const distance = () => Math.hypot(...[0, 1, 2].map(i => mod.HEAPF32[stateA / 4 + i] - mod.HEAPF32[stateB / 4 + i]));
      const before = distance();
      for (let i = 0; i < 60; ++i) assert.equal(mod._rc_world2008_jolt_step(welded, 1 / 60, 1), 1);
      assert.equal(mod._rc_world2008_jolt_state(welded, a.id, stateA), 1);
      assert.equal(mod._rc_world2008_jolt_state(welded, b.id, stateB), 1);
      assert.ok(Math.abs(distance() - before) < 0.1, 'weld keeps its initial separation');
    } finally { mod._free(stateA); mod._free(stateB); mod._rc_world2008_jolt_destroy(welded); }
    // Rotate + Motor joints: snapshot hinge data, Jolt hinge/motor shadow,
    // and write-back of the shadow pose into the real 2008 primitives.
    const hingeScript = "local ha=Instance.new('Part') ha.Name='HingeAnchor' ha.Anchored=true ha.Size=Vector3.new(2,2,2) ha.Position=Vector3.new(0,10,0) ha.Parent=workspace " +
      "local wall=Instance.new('Part') wall.Name='HingeWall' wall.Size=Vector3.new(2,2,2) wall.Position=Vector3.new(0,13,0) wall.Parent=workspace " +
      "local weld=Instance.new('Weld') weld.Part0=ha weld.Part1=wall weld.C0=CFrame.new(0,3,0) weld.Parent=workspace " +
      "local hb=Instance.new('Part') hb.Name='HingeArm' hb.Size=Vector3.new(4,1,1) hb.Position=Vector3.new(4,10,0) hb.Parent=workspace " +
      "local mo=Instance.new('Motor') mo.Name='HingeMotor' mo.Part0=ha mo.Part1=hb mo.C1=CFrame.new(-4,0,0) mo.MaxVelocity=3 mo.DesiredAngle=100 mo.Parent=workspace " +
      "local ra=Instance.new('Part') ra.Name='RotAnchor' ra.Anchored=true ra.Size=Vector3.new(2,2,2) ra.Position=Vector3.new(0,20,0) ra.Parent=workspace " +
      "local rb=Instance.new('Part') rb.Name='RotArm' rb.Size=Vector3.new(4,1,1) rb.Position=Vector3.new(4,20,0) rb.Parent=workspace " +
      "local ro=Instance.new('Rotate') ro.Name='RotJoint' ro.Part0=ra ro.Part1=rb ro.C1=CFrame.new(-4,0,0) ro.Parent=workspace";
    const hingePtr = mod._malloc(mod.lengthBytesUTF8(hingeScript) + 1);
    mod.stringToUTF8(hingeScript, hingePtr, mod.lengthBytesUTF8(hingeScript) + 1);
    assert.equal(mod._rbx_exec_script(hingePtr), 1);
    mod._free(hingePtr);
    assert.equal(mod._rc_world2008_snapshot(workspace.id, 0, 0, countPtr), 1);
    const count2 = mod.HEAP32[countPtr / 4];
    assert.equal(count2, 7);
    const snapshot2 = mod._malloc(count2 * 120);
    const jointsBuf = mod._malloc(8 * 56);
    try {
      assert.equal(mod._rc_world2008_snapshot(workspace.id, snapshot2, count2, countPtr), 1);
      const byPos = (x, y) => { for (let i = 0; i < count2; ++i) { const p = snapshot2 / 4 + i * 30; if (Math.abs(mod.HEAPF32[p + 9] - x) < 0.001 && Math.abs(mod.HEAPF32[p + 10] - y) < 0.001) return mod.HEAP32[p] >>> 0; } return 0; };
      const armId = byPos(4, 10);
      const wallId = byPos(0, 13);
      assert.notEqual(armId, 0);
      assert.notEqual(wallId, 0);
      assert.equal(mod._rc_world2008_joints(workspace.id, 0, 0, countPtr), 1);
      const jointTotal = mod.HEAP32[countPtr / 4];
      assert.ok(jointTotal >= 4, `weld + motor + rotate joints present: ${jointTotal}`);
      assert.equal(mod._rc_world2008_joints(workspace.id, jointsBuf, 8, countPtr), 1);
      const jointRecords = [];
      for (let i = 0; i < jointTotal; ++i) {
        const w = jointsBuf / 4 + i * 14;
        jointRecords.push({type: mod.HEAP32[w + 3], pivot: Array.from(mod.HEAPF32.slice(w + 4, w + 7)),
          axis: Array.from(mod.HEAPF32.slice(w + 7, w + 10)), desired: mod.HEAPF32[w + 10],
          maxVelocity: mod.HEAPF32[w + 11], enabled: mod.HEAP32[w + 13]});
      }
      const motor = jointRecords.find(j => j.type === 8);
      assert.ok(motor, 'motor joint (type 8) in snapshot');
      assert.equal(motor.enabled, 1);
      assert.ok(Math.abs(motor.maxVelocity - 3) < 0.001, `motor maxVelocity from 2008 joint: ${motor.maxVelocity}`);
      assert.ok(Math.abs(motor.desired - 100) < 0.001);
      assert.ok(Math.abs(Math.hypot(...motor.axis) - 1) < 0.01, `unit hinge axis: ${motor.axis}`);
      assert.ok(jointRecords.some(j => j.type === 1), 'rotate joint (type 1) in snapshot');
      // An anchored fixed island and its motor-driven neighbour must remain
      // separate: optimizing the fixed island must not freeze the arm.
      assert.equal(mod._rc_set_physics_mode(3), 1);
      const bulletHinge = mod._rc_world2008_bullet_create(workspace.id, 0);
      assert.notEqual(bulletHinge, 0, 'Bullet supports the motorized assembly');
      const bulletArm = mod._malloc(52);
      const bulletWall = mod._malloc(52);
      try {
        assert.equal(mod._rc_world2008_bullet_state(bulletHinge, armId, bulletArm), 1);
        const before = Array.from(mod.HEAPF32.slice(bulletArm / 4, bulletArm / 4 + 3));
        for (let i = 0; i < 60; ++i) assert.equal(mod._rc_world2008_bullet_step(bulletHinge, 1 / 60, 1), 1);
        assert.equal(mod._rc_world2008_bullet_state(bulletHinge, armId, bulletArm), 1);
        const after = Array.from(mod.HEAPF32.slice(bulletArm / 4, bulletArm / 4 + 3));
        assert.ok(Math.hypot(...after.map((v, i) => v - before[i])) > 0.5, 'Bullet motor moves its arm');
        assert.equal(mod._rc_world2008_bullet_state(bulletHinge, wallId, bulletWall), 1);
        assert.ok(Math.abs(mod.HEAPF32[bulletWall / 4 + 1] - 13) < 0.1, 'Bullet welded wall remains fixed');
      } finally { mod._free(bulletWall); mod._free(bulletArm); mod._rc_world2008_bullet_destroy(bulletHinge); }
      assert.equal(mod._rc_set_physics_mode(2), 1);
      const hinged = mod._rc_world2008_jolt_create(workspace.id, 0);
      assert.notEqual(hinged, 0, 'workspace with motor+rotate joints supported in the detached shadow');
      const armState = mod._malloc(52);
      try {
        assert.equal(mod._rc_world2008_jolt_state(hinged, armId, armState), 1);
        const before = Array.from(mod.HEAPF32.slice(armState / 4, armState / 4 + 3));
        const distToPivot = (pos) => Math.hypot(...pos.map((v, i) => v - motor.pivot[i]));
        const beforeDist = distToPivot(before);
        for (let i = 0; i < 60; ++i) assert.equal(mod._rc_world2008_jolt_step(hinged, 1 / 60, 1), 1);
        assert.equal(mod._rc_world2008_jolt_state(hinged, armId, armState), 1);
        const after = Array.from(mod.HEAPF32.slice(armState / 4, armState / 4 + 3));
        const moved = Math.hypot(...after.map((v, i) => v - before[i]));
        assert.ok(moved > 0.5, `motor hinge swung the arm: moved ${moved}`);
        assert.ok(Math.abs(distToPivot(after) - beforeDist) < 0.3, `hinge radius preserved: ${beforeDist} -> ${distToPivot(after)}`);
        const wallState = mod._malloc(52);
        try {
          assert.equal(mod._rc_world2008_jolt_state(hinged, wallId, wallState), 1);
          assert.ok(Math.abs(mod.HEAPF32[wallState / 4 + 1] - 13) < 0.1, 'Jolt welded wall remains fixed');
        } finally { mod._free(wallState); }
        // Write-back: real 2008 primitive takes the shadow pose.
        const applied = mod._rc_world2008_jolt_apply(hinged, workspace.id);
        assert.ok(applied >= 1, `apply wrote shadow poses back: ${applied}`);
        assert.equal(mod._rc_world2008_snapshot(workspace.id, snapshot2, count2, countPtr), 1);
        let appliedPos = null;
        for (let i = 0; i < count2; ++i) { const p = snapshot2 / 4 + i * 30; if ((mod.HEAP32[p] >>> 0) === armId) appliedPos = Array.from(mod.HEAPF32.slice(p + 9, p + 12)); }
        assert.ok(appliedPos, 'arm found after apply');
        const applyErr = Math.hypot(...appliedPos.map((v, i) => v - after[i]));
        assert.ok(applyErr < 0.05, `real primitive pose matches shadow after apply: err ${applyErr} real=${appliedPos} shadow=${after}`);
        assert.equal(mod._rc_world2008_jolt_apply(0, workspace.id), -1, 'apply rejects null shadow');
      } finally { mod._free(armState); mod._rc_world2008_jolt_destroy(hinged); }
    } finally { mod._free(jointsBuf); mod._free(snapshot2); }
    // Live step hook: _rbx_step -> DataModel::step -> World::step (needs
    // RunService:Run() to leave the headless idle state). The tick counter
    // distinguishes the solvers: it must stay flat while the 2008 kernel
    // steps (control) and advance on every World::step substep in Jolt mode.
    const fallScript = "local fl=Instance.new('Part') fl.Name='TickFloor' fl.Anchored=true fl.Size=Vector3.new(40,1,40) fl.Position=Vector3.new(100,-0.5,100) fl.Parent=workspace " +
      "local c=Instance.new('Part') c.Name='ControlFaller' c.Size=Vector3.new(2,2,2) c.Position=Vector3.new(90,50,100) c.Parent=workspace " +
      "local j=Instance.new('Part') j.Name='JoltFaller' j.Size=Vector3.new(2,2,2) j.Position=Vector3.new(110,50,100) j.Parent=workspace " +
      "pcall(function() game:GetService('RunService'):Run() end)";
    const fallPtr = mod._malloc(mod.lengthBytesUTF8(fallScript) + 1);
    mod.stringToUTF8(fallScript, fallPtr, mod.lengthBytesUTF8(fallScript) + 1);
    assert.equal(mod._rbx_exec_script(fallPtr), 1);
    mod._free(fallPtr);
    const findFaller = (x) => {
      assert.equal(mod._rc_world2008_snapshot(workspace.id, 0, 0, countPtr), 1);
      const n = mod.HEAP32[countPtr / 4];
      const buf = mod._malloc(n * 120);
      try {
        assert.equal(mod._rc_world2008_snapshot(workspace.id, buf, n, countPtr), 1);
        for (let i = 0; i < n; ++i) {
          const p = buf / 4 + i * 30;
          if (Math.abs(mod.HEAPF32[p + 9] - x) < 1 && Math.abs(mod.HEAPF32[p + 11] - 100) < 1)
            return {pos: Array.from(mod.HEAPF32.slice(p + 9, p + 12)), vel: Array.from(mod.HEAPF32.slice(p + 21, p + 24))};
        }
        return null;
      } finally { mod._free(buf); }
    };
    assert.equal(mod._rc_set_physics_mode(0), 1);
    const callsBeforeKernel = Number(mod._rc_world2008_jolt_tick_calls());
    for (let i = 0; i < 60; ++i) assert.equal(mod._rbx_step(1 / 60), 1);
    const control = findFaller(110);
    assert.ok(control && control.pos[1] < 49, `2008 kernel steps the live world once running (control y=${control && control.pos[1]})`);
    assert.equal(Number(mod._rc_world2008_jolt_tick_calls()), callsBeforeKernel, 'no Jolt ticks while the 2008 kernel owns World::step');
    // Teleport the faller back up (script pose write): the tick must resync
    // the shadow body instead of snapping it back to the floor. Zero the
    // velocity too (Position writes preserve the bounce velocity).
    const resetScript = "workspace.JoltFaller.Position=Vector3.new(110,50,100) workspace.JoltFaller.Velocity=Vector3.new(0,0,0)";
    const resetPtr = mod._malloc(mod.lengthBytesUTF8(resetScript) + 1);
    mod.stringToUTF8(resetScript, resetPtr, mod.lengthBytesUTF8(resetScript) + 1);
    assert.equal(mod._rbx_exec_script(resetPtr), 1);
    mod._free(resetPtr);
    assert.equal(mod._rc_set_physics_mode(2), 1);
    let falling = null;
    for (let i = 0; i < 40 && !(falling && falling.pos[1] < 47); ++i) { assert.equal(mod._rbx_step(1 / 60), 1); falling = findFaller(110); }
    assert.ok(Number(mod._rc_world2008_jolt_tick_calls()) > callsBeforeKernel, 'World::step ticks Jolt in mode 2');
    assert.ok(falling && falling.pos[1] < 47 && falling.pos[1] > 2, `resynced faller is falling again (y=${falling && falling.pos[1]})`);
    for (let i = 0; i < 210; ++i) assert.equal(mod._rbx_step(1 / 60), 1);
    const landed = findFaller(110);
    assert.ok(landed, 'jolt faller still findable after landing');
    assert.ok(landed.pos[1] > 0.2 && landed.pos[1] < 2.5, `free part landed on the floor under Jolt: y=${landed.pos[1]}`);
    assert.ok(Math.abs(landed.vel[1]) < 2, `landed part is at rest: vy=${landed.vel[1]}`);
    // BodyMovers in Jolt mode: the tick translates their kernel force laws.
    // BodyVelocity holds HoverPart at zero velocity against gravity;
    // BodyPosition pulls PullPart up to its target; FreePart falls freely.
    const moverScript = "local h=Instance.new('Part') h.Name='HoverPart' h.Size=Vector3.new(2,2,2) h.Position=Vector3.new(200,100,200) h.Parent=workspace " +
      "local bv=Instance.new('BodyVelocity') bv.velocity=Vector3.new(0,0,0) bv.maxForce=Vector3.new(100000,100000,100000) bv.Parent=h " +
      "local pu=Instance.new('Part') pu.Name='PullPart' pu.Size=Vector3.new(2,2,2) pu.Position=Vector3.new(220,50,200) pu.Parent=workspace " +
      "local bp=Instance.new('BodyPosition') bp.position=Vector3.new(220,80,200) bp.maxForce=Vector3.new(1000000,1000000,1000000) bp.Parent=pu " +
      "local fr=Instance.new('Part') fr.Name='FreePart' fr.Size=Vector3.new(2,2,2) fr.Position=Vector3.new(240,100,200) fr.Parent=workspace";
    const moverPtr = mod._malloc(mod.lengthBytesUTF8(moverScript) + 1);
    mod.stringToUTF8(moverScript, moverPtr, mod.lengthBytesUTF8(moverScript) + 1);
    assert.equal(mod._rbx_exec_script(moverPtr), 1);
    mod._free(moverPtr);
    const findAt = (x, z) => {
      assert.equal(mod._rc_world2008_snapshot(workspace.id, 0, 0, countPtr), 1);
      const n = mod.HEAP32[countPtr / 4];
      const buf = mod._malloc(n * 120);
      try {
        assert.equal(mod._rc_world2008_snapshot(workspace.id, buf, n, countPtr), 1);
        for (let i = 0; i < n; ++i) {
          const p = buf / 4 + i * 30;
          if (Math.abs(mod.HEAPF32[p + 9] - x) < 3 && Math.abs(mod.HEAPF32[p + 11] - z) < 3)
            return {pos: Array.from(mod.HEAPF32.slice(p + 9, p + 12)), vel: Array.from(mod.HEAPF32.slice(p + 21, p + 24))};
        }
        return null;
      } finally { mod._free(buf); }
    };
    for (let i = 0; i < 300; ++i) assert.equal(mod._rbx_step(1 / 60), 1);
    const hover = findAt(200, 200), pulled = findAt(220, 200), free = findAt(240, 200);
    assert.ok(hover && hover.pos[1] > 90 && hover.pos[1] < 110, `BodyVelocity holds the part against gravity: y=${hover && hover.pos[1]}`);
    assert.ok(pulled && pulled.pos[1] > 65 && pulled.pos[1] < 100, `BodyPosition pulled the part toward its target: y=${pulled && pulled.pos[1]}`);
    assert.ok(free && free.pos[1] < -50, `control part without a mover fell freely: y=${free && free.pos[1]}`);
    // Bullet (mode 3, Havok-class): direct shadow incl. a cylinder part, then
    // the live tick falling a fresh part onto the floor.
    assert.equal(typeof mod._rc_world2008_bullet_create, 'function');
    assert.equal(typeof mod._rc_world2008_bullet_create_world, 'function');
    const bulletScript = "local cp=Instance.new('Part') cp.Name='BulletCyl' cp.Shape=Enum.PartType.Cylinder cp.Size=Vector3.new(2,6,6) cp.Position=Vector3.new(300,50,300) cp.Parent=workspace " +
      "local bf=Instance.new('Part') bf.Name='BulletFaller' bf.Size=Vector3.new(2,2,2) bf.Position=Vector3.new(100,50,110) bf.Parent=workspace";
    const bulletPtr = mod._malloc(mod.lengthBytesUTF8(bulletScript) + 1);
    mod.stringToUTF8(bulletScript, bulletPtr, mod.lengthBytesUTF8(bulletScript) + 1);
    assert.equal(mod._rbx_exec_script(bulletPtr), 1);
    mod._free(bulletPtr);
    assert.equal(mod._rc_set_physics_mode(3), 1);
    assert.equal(mod._rc_physics_mode(), 3);
    const bshadow = mod._rc_world2008_bullet_create(workspace.id, -196.2);
    assert.notEqual(bshadow, 0, 'bullet shadow from real workspace (incl. cylinder part) must be supported');
    const bstate = mod._malloc(52);
    try {
      for (let i = 0; i < 60; ++i) assert.equal(mod._rc_world2008_bullet_step(bshadow, 1 / 60, 1), 1);
      const cyl = findAt(300, 300);
      assert.ok(cyl, 'cylinder prim in snapshot');
      assert.equal(mod._rc_world2008_snapshot(workspace.id, 0, 0, countPtr), 1);
      const bn = mod.HEAP32[countPtr / 4];
      const bbuf = mod._malloc(bn * 120);
      let cylId = 0, cylGeo = 0;
      try {
        assert.equal(mod._rc_world2008_snapshot(workspace.id, bbuf, bn, countPtr), 1);
        for (let i = 0; i < bn; ++i) { const p = bbuf / 4 + i * 30; if (Math.abs(mod.HEAPF32[p + 9] - 300) < 1 && Math.abs(mod.HEAPF32[p + 11] - 300) < 1) { cylId = mod.HEAP32[p] >>> 0; cylGeo = mod.HEAP32[p + 2]; } }
      } finally { mod._free(bbuf); }
      assert.equal(cylGeo, 4, 'cylinder part encoded as geometry_type 4');
      assert.notEqual(cylId, 0);
      assert.equal(mod._rc_world2008_bullet_state(bshadow, cylId, bstate), 1);
      assert.ok(mod.HEAPF32[bstate / 4 + 1] < 20, `bullet cylinder falling in shadow: y=${mod.HEAPF32[bstate / 4 + 1]}`);
    } finally { mod._free(bstate); mod._rc_world2008_bullet_destroy(bshadow); }
    const callsBeforeBullet = Number(mod._rc_world2008_jolt_tick_calls());
    for (let i = 0; i < 480; ++i) assert.equal(mod._rbx_step(1 / 60), 1);
    assert.ok(Number(mod._rc_world2008_jolt_tick_calls()) > callsBeforeBullet, 'World::step ticks Bullet in mode 3');
    const bland = findAt(100, 110);
    assert.ok(bland && bland.pos[1] > 0.2 && bland.pos[1] < 2.5, `free part landed on the floor under Bullet tick: y=${bland && bland.pos[1]}`);
    assert.equal(mod._rc_set_physics_mode(99), 0, 'mode 4+ rejected');
    assert.equal(mod._rc_physics_mode(), 3);
    assert.equal(mod._rc_set_physics_mode(0), 1);
    // 2016 PGS (mode 1): live tick dispatch — snapshot contacts/joints ->
    // contact rows -> solve -> write-back. Faller lands, BodyVelocity hover
    // holds, welded pair falls together at preserved separation.
    const pgsScript = "local pf=Instance.new('Part') pf.Name='PgsFaller' pf.Size=Vector3.new(2,2,2) pf.Position=Vector3.new(100,50,115) pf.Parent=workspace";
    const pgsPtr = mod._malloc(mod.lengthBytesUTF8(pgsScript) + 1);
    mod.stringToUTF8(pgsScript, pgsPtr, mod.lengthBytesUTF8(pgsScript) + 1);
    assert.equal(mod._rbx_exec_script(pgsPtr), 1);
    mod._free(pgsPtr);
    const pgsWeldScript = "local wf=Instance.new('Part') wf.Name='PgsWeldFloor' wf.Anchored=true wf.Size=Vector3.new(40,1,40) wf.Position=Vector3.new(320,-0.5,320) wf.Parent=workspace " +
      "local wa=Instance.new('Part') wa.Name='PgsWeldA' wa.Size=Vector3.new(2,2,2) wa.Position=Vector3.new(320,60,320) wa.Parent=workspace " +
      "local wb=Instance.new('Part') wb.Name='PgsWeldB' wb.Size=Vector3.new(2,2,2) wb.Position=Vector3.new(324,60,320) wb.Parent=workspace " +
      "local ww=Instance.new('Weld') ww.Part0=wa ww.Part1=wb ww.Parent=workspace";
    const pgsWeldPtr = mod._malloc(mod.lengthBytesUTF8(pgsWeldScript) + 1);
    mod.stringToUTF8(pgsWeldScript, pgsWeldPtr, mod.lengthBytesUTF8(pgsWeldScript) + 1);
    assert.equal(mod._rbx_exec_script(pgsWeldPtr), 1);
    mod._free(pgsWeldPtr);
    const weldIds = [];
    {
      assert.equal(mod._rc_world2008_snapshot(workspace.id, 0, 0, countPtr), 1);
      const n = mod.HEAP32[countPtr / 4];
      const buf = mod._malloc(n * 120);
      try {
        assert.equal(mod._rc_world2008_snapshot(workspace.id, buf, n, countPtr), 1);
        for (let i = 0; i < n; ++i) {
          const p = buf / 4 + i * 30;
          const x = mod.HEAPF32[p + 9];
          if (Math.abs(mod.HEAPF32[p + 10] - 60) < 1 && Math.abs(mod.HEAPF32[p + 11] - 320) < 1 && (Math.abs(x - 320) < 1 || Math.abs(x - 324) < 1)) weldIds.push(mod.HEAP32[p] >>> 0);
        }
      } finally { mod._free(buf); }
    }
    assert.equal(weldIds.length, 2, 'fresh weld pair present');
    const weldDist = () => {
      assert.equal(mod._rc_world2008_snapshot(workspace.id, 0, 0, countPtr), 1);
      const n = mod.HEAP32[countPtr / 4];
      const buf = mod._malloc(n * 120);
      try {
        assert.equal(mod._rc_world2008_snapshot(workspace.id, buf, n, countPtr), 1);
        const found = [];
        for (let i = 0; i < n; ++i) {
          const p = buf / 4 + i * 30;
          if (weldIds.includes(mod.HEAP32[p] >>> 0)) found.push(Array.from(mod.HEAPF32.slice(p + 9, p + 12)));
        }
        assert.equal(found.length, 2, 'welded pair present');
        return Math.hypot(...found[0].map((v, i) => v - found[1][i]));
      } finally { mod._free(buf); }
    };
    assert.equal(mod._rc_set_physics_mode(1), 1);
    const callsBeforePgs = Number(mod._rc_world2008_jolt_tick_calls());
    const weldBefore = weldDist();
    for (let i = 0; i < 480; ++i) assert.equal(mod._rbx_step(1 / 60), 1);
    assert.ok(Number(mod._rc_world2008_jolt_tick_calls()) > callsBeforePgs, 'World::step ticks 2016 PGS in mode 1');
    const planded = findAt(100, 115);
    assert.ok(planded && planded.pos[1] > 0.2 && planded.pos[1] < 3, `free part landed on the floor under 2016 PGS tick: y=${planded && planded.pos[1]}`);
    const hoverPgs = findAt(200, 200);
    assert.ok(hoverPgs && hoverPgs.pos[1] > 85 && hoverPgs.pos[1] < 115, `BodyVelocity holds under 2016 PGS tick: y=${hoverPgs && hoverPgs.pos[1]}`);
    const weldAfter = weldDist();
    assert.ok(Math.abs(weldAfter - weldBefore) < 1.5, `welded pair falls together under 2016 PGS: ${weldBefore.toFixed(2)} -> ${weldAfter.toFixed(2)}`);
    assert.equal(mod._rc_set_physics_mode(0), 1);
    // Touched events in shadow modes: a faller landing on a floor must fire
    // Part.Touched (both directions) under each solver mode.
    const touchScript = "local tf=Instance.new('Part') tf.Name='TouchFloor' tf.Anchored=true tf.Size=Vector3.new(40,1,40) tf.Position=Vector3.new(400,-0.5,400) tf.Parent=workspace " +
      "tf.Touched:connect(function(hit) print('[TOUCHFLOOR] ' .. hit.Name) end) " +
      "local function dropper(name, x, tag) local p=Instance.new('Part') p.Name=name p.Size=Vector3.new(2,2,2) p.Position=Vector3.new(x,10,400) p.Parent=workspace p.Touched:connect(function(hit) print('[TOUCHDROP] ' .. tag .. ' ' .. hit.Name) end) end " +
      "dropper('TouchFallJolt', 390, 'jolt') dropper('TouchFallPgs', 400, 'pgs') dropper('TouchFallBullet', 410, 'bullet')";
    const touchPtr = mod._malloc(mod.lengthBytesUTF8(touchScript) + 1);
    mod.stringToUTF8(touchScript, touchPtr, mod.lengthBytesUTF8(touchScript) + 1);
    assert.equal(mod._rbx_exec_script(touchPtr), 1);
    mod._free(touchPtr);
    const sawTouch = (tag) => outLines.some(l => l.includes(tag));
    assert.equal(mod._rc_set_physics_mode(2), 1);
    for (let i = 0; i < 240; ++i) assert.equal(mod._rbx_step(1 / 60), 1);
    assert.ok(sawTouch('[TOUCHDROP] jolt'), 'Jolt mode fires Part.Touched on the faller');
    assert.ok(sawTouch('[TOUCHFLOOR] TouchFallJolt'), 'Jolt mode fires Part.Touched on the floor (reverse)');
    assert.equal(mod._rc_set_physics_mode(1), 1);
    for (let i = 0; i < 480; ++i) assert.equal(mod._rbx_step(1 / 60), 1);
    assert.ok(sawTouch('[TOUCHDROP] pgs'), '2016 PGS mode fires Part.Touched on the faller');
    assert.ok(sawTouch('[TOUCHFLOOR] TouchFallPgs'), '2016 PGS mode fires Part.Touched on the floor (reverse)');
    assert.equal(mod._rc_set_physics_mode(3), 1);
    for (let i = 0; i < 480; ++i) assert.equal(mod._rbx_step(1 / 60), 1);
    assert.ok(sawTouch('[TOUCHDROP] bullet'), 'Bullet mode fires Part.Touched on the faller');
    assert.ok(sawTouch('[TOUCHFLOOR] TouchFallBullet'), 'Bullet mode fires Part.Touched on the floor (reverse)');
    assert.equal(mod._rc_set_physics_mode(0), 1);
  } finally { mod._free(snapshot); mod._free(countPtr); }
  console.log('Private 2008 engine ran 2016 PGS and priority, Jolt contact, and captured real workspace parts');
}
main().catch(err => { console.error(err); process.exitCode = 1; });
