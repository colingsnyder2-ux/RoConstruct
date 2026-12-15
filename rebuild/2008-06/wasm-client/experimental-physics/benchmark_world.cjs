// Compare shadow throughput on the same loaded world in separate processes.
'use strict';
const fs = require('fs');
const path = require('path');
const { performance } = require('perf_hooks');
const root = path.resolve(__dirname, '../../../..');
const build = path.resolve(root, process.argv[2]);
const mode = Number(process.argv[3]);
const map = path.resolve(root, process.argv[4]);
const frames = Number(process.argv[5] || 60);
const warmup = Number(process.argv[6] || 20);
(async () => {
  const mod = await require(path.join(build, 'roconstruct2008.js'))({
    wasmBinary: fs.readFileSync(path.join(build, 'roconstruct2008.wasm')),
    locateFile: n => path.join(build, n), print: () => {}, printErr: () => {},
  });
  if (!mod._rbx_init_headless()) throw Error('init failed');
  const xml = fs.readFileSync(map), ptr = mod._malloc(xml.length);
  mod.HEAPU8.set(xml, ptr);
  if (!mod._rbx_load_rbxl(ptr, xml.length)) throw Error('map load failed');
  mod._free(ptr);
  const script = "game:GetService('RunService'):Run()";
  const sp = mod._malloc(mod.lengthBytesUTF8(script) + 1);
  mod.stringToUTF8(script, sp, mod.lengthBytesUTF8(script) + 1);
  if (!mod._rbx_exec_script(sp)) throw Error('run failed');
  mod._free(sp);
  if (!mod._rc_set_physics_mode(mode)) throw Error('mode failed');
  for (let i = 0; i < warmup; i++) mod._rbx_step(1 / 60);
  const before = Number(mod._rc_world2008_jolt_tick_calls());
  const start = performance.now();
  for (let i = 0; i < frames; i++) mod._rbx_step(1 / 60);
  const ms = performance.now() - start;
  const ticks = Number(mod._rc_world2008_jolt_tick_calls()) - before;
  console.log(JSON.stringify({ mode, frames, ticks, ms: +ms.toFixed(1), msPerFrame: +(ms / frames).toFixed(2), msPerTick: ticks ? +(ms / ticks).toFixed(2) : null }));
})().catch(e => { console.error(e); process.exitCode = 1; });
