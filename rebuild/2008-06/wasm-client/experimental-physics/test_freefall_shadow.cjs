// Check that solver time and gravity agree with the 2008 world clock.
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
  const code = "local p=Instance.new('Part') p.Size=Vector3.new(2,2,2) p.Position=Vector3.new(1000,100,1000) p.Parent=workspace game:GetService('RunService'):Run()";
  const s = mod._malloc(mod.lengthBytesUTF8(code) + 1);
  mod.stringToUTF8(code, s, mod.lengthBytesUTF8(code) + 1);
  assert.equal(mod._rbx_exec_script(s), 1); mod._free(s);
  assert.equal(mod._rc_set_physics_mode(mode), 1);
  for (let i = 0; i < 24; ++i) assert.equal(mod._rbx_step(1 / 60), 1);
  const ws = JSON.parse(mod.UTF8ToString(mod._rbx_tree_children(0))).find(x => x.cls === 'Workspace');
  const count = mod._malloc(4);
  assert.equal(mod._rc_world2008_snapshot(ws.id, 0, 0, count), 1);
  const n = mod.HEAP32[count / 4], buf = mod._malloc(n * 120);
  assert.equal(mod._rc_world2008_snapshot(ws.id, buf, n, count), 1);
  let y;
  for (let i = 0; i < n; ++i) {
    const p = buf / 4 + i * 30;
    if (Math.abs(mod.HEAPF32[p + 9] - 1000) < 1 && Math.abs(mod.HEAPF32[p + 11] - 1000) < 1) y = mod.HEAPF32[p + 10];
  }
  mod._free(buf); mod._free(count);
  console.log(`freefall mode ${mode}: y=${y}`);
  assert.ok(y > 80 && y < 89, 'gravity moves the part about 16 studs in 0.4 seconds');
})().catch(e => { console.error(e.stack || e); process.exitCode = 1; });
