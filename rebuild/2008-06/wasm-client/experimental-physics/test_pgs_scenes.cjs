// Scripted physics scenes per solver mode (headless). Prints PASS/FAIL per
// scene x mode and an optional ms/step benchmark on real maps.
// usage: node test_pgs_scenes.cjs <buildDir> [modes=0,1,2,3] [--scenes=stack,weld,hinge,motor,car,ball,walk]
//        [--bench=crossroads,thrillville --warm=60 --n=30] [--steps=300]
// Timing runs must go through work/wasm-client/gpulock.py.
'use strict';
const fs = require('fs');
const path = require('path');
const ROOT = path.resolve(__dirname, '../../../..');
const build = path.resolve(process.argv[2] || 'work/wasm-client/phys-lanes/pgs/build');
const pos = process.argv.slice(3).filter(a => !a.startsWith('--'));
const opt = k => { const a = process.argv.find(x => x.startsWith(`--${k}=`)); return a && a.slice(k.length + 3); };
const modes = (pos[0] || '0,1,2,3').split(',').map(Number);
const SCENES = (opt('scenes') ?? 'stack,weld,hinge,motor,car,ball,walk').split(',').filter(Boolean);
const BENCH = (opt('bench') || '').split(',').filter(Boolean);
const MAPS = {
  crossroads: 'work/wasm-client/stable-build/maps/2006m-crossroads.rbxl',
  thrillville: 'work/wasm-client/stable-build/games/2007/2007L_-_Thrillville_park_(theme_park!)_V3.99-8.rbxl',
};

async function engine() {
  const lines = [];
  const mod = await require(path.join(build, 'roconstruct2008.js'))({
    wasmBinary: fs.readFileSync(path.join(build, 'roconstruct2008.wasm')),
    locateFile: n => path.join(build, n),
    print: s => { const m = /\[R\] (.*)/.exec(s); if (m) lines.push(m[1]); else if (/\[ERR\]|rror|^\[PGST\]/.test(s)) console.log('  ' + s.trim()); },
    printErr: () => {},
  });
  if (mod._rbx_init_headless() !== 1) throw new Error('init failed');
  const exec = s => { const n = mod.lengthBytesUTF8(s) + 1, p = mod._malloc(n); mod.stringToUTF8(s, p, n); const r = mod._rbx_exec_script(p); mod._free(p); return r; };
  // Lua query -> parsed `[R] k=v k=v` records
  const query = code => { lines.length = 0; exec(`local ok,e=pcall(function() ${code} end) if not ok then print('[ERR] '..tostring(e)) end`); return lines.map(l => Object.fromEntries(l.split(' ').map(kv => kv.split('=')).map(([k, v]) => [k, isNaN(+v) ? v : +v]))); };
  const load = file => { const xml = fs.readFileSync(path.join(ROOT, file)); const p = mod._malloc(xml.length); mod.HEAPU8.set(xml, p); const r = mod._rbx_load_rbxl(p, xml.length); mod._free(p); return r; };
  const step = n => { for (let i = 0; i < n; i++) mod._rbx_step(1 / 60); };
  return { mod, exec, query, load, step };
}

const LUA_LIB = `
local function part(name, size, cf, anchored, shape)
  local p = Instance.new('Part') p.Name = name p.Size = size p.CFrame = cf p.Anchored = anchored and true or false
  p.TopSurface = 'Smooth' p.BottomSurface = 'Smooth'
  if shape then p.Shape = shape end
  p.Parent = workspace return p
end
local function rz(a) local c,s=math.cos(a),math.sin(a) return CFrame.new(0,0,0, c,-s,0, s,c,0, 0,0,1) end
local function rx(a) local c,s=math.cos(a),math.sin(a) return CFrame.new(0,0,0, 1,0,0, 0,c,-s, 0,s,c) end
local function R(p, tag) local q = p.Position local v = p.Velocity local w = p.RotVelocity local _,_,_,r00,r01,r02,r10,r11,r12,r20,r21,r22 = p.CFrame:components() local l = Vector3.new(-r02,-r12,-r22) local u = Vector3.new(r01,r11,r21)
  print(string.format('[R] tag=%s x=%.3f y=%.3f z=%.3f vx=%.3f vy=%.3f vz=%.3f wx=%.3f wy=%.3f wz=%.3f lx=%.4f ly=%.4f lz=%.4f ux=%.4f uy=%.4f uz=%.4f', tag, q.x, q.y, q.z, v.x, v.y, v.z, w.x, w.y, w.z, l.x, l.y, l.z, u.x, u.y, u.z)) end
`;
// Each scene: setup Lua (world origin offset ox), probe Lua, verdict(samples) -> [pass, detail].
// Samples: array over time of query() results (records keyed by tag).
const BASE_Y = 50;
const plate = ox => `part('Plate${ox}', Vector3.new(60,2,60), CFrame.new(${ox},${BASE_Y},0), true)`;
const top = BASE_Y + 1;
const SC = {
  stack: {
    n: 8, setup: ox => `${plate(ox)} for i=0,7 do part('S'..i, Vector3.new(4,1.2,2), CFrame.new(${ox},${top}+0.6+1.2*i+0.02*i,0), false) end`,
    probe: () => `for i=0,7 do R(workspace['S'..i], 'S'..i) end`,
    verdict(t) {
      const last = t[t.length - 1]; let worst = 0, drift = 0, speed = 0;
      for (let i = 0; i < 8; i++) { const s = last['S' + i]; worst = Math.max(worst, Math.abs(s.y - (top + 0.6 + 1.2 * i))); drift = Math.max(drift, Math.hypot(s.x - t[0]['S' + i].x, s.z - t[0]['S' + i].z)); speed = Math.max(speed, Math.hypot(s.vx, s.vy, s.vz)); }
      // jitter: max |y change| of the top brick over the last second
      const tail = t.slice(-60).map(r => r.S7.y); const jit = Math.max(...tail) - Math.min(...tail);
      return [worst < 0.25 && drift < 0.5 && speed < 0.5 && jit < 0.1, `maxDy=${worst.toFixed(3)} drift=${drift.toFixed(3)} speed=${speed.toFixed(3)} jitterTop=${jit.toFixed(3)}`];
    },
  },
  weld: { // L-shaped welded pair dropped tilted: must keep relative pose, land on the plate
    setup: ox => `${plate(ox)} local a=part('WA', Vector3.new(6,1.2,2), CFrame.new(${ox},${top}+8,0)*rz(0.3), false)
      local b=part('WB', Vector3.new(2,4,2), a.CFrame*CFrame.new(2,2.6,0), false)
      local w=Instance.new('Weld') w.Part0=a w.Part1=b w.C0=a.CFrame:inverse()*b.CFrame w.Parent=a`,
    probe: () => `R(workspace.WA,'A') R(workspace.WB,'B') local rel = workspace.WA.CFrame:inverse()*workspace.WB.CFrame local p = rel.p print(string.format('[R] tag=rel x=%.3f y=%.3f z=%.3f', p.x, p.y, p.z))`,
    verdict(t) {
      let err = 0; for (const r of t) err = Math.max(err, Math.hypot(r.rel.x - 2, r.rel.y - 2.6, r.rel.z));
      const last = t[t.length - 1]; const fell = t[0].A.y - last.A.y; const rest = Math.hypot(last.A.vx, last.A.vy, last.A.vz);
      const above = Math.min(last.A.y, last.B.y) > top - 0.3;
      return [err < 0.1 && fell > 3 && rest < 1 && above, `relErr=${err.toFixed(3)} fell=${fell.toFixed(2)} restSpeed=${rest.toFixed(3)} minY=${Math.min(last.A.y, last.B.y).toFixed(2)}`];
    },
  },
  hinge: { // anchored post + horizontal bar on a Hinge surface (axis x): swings down under gravity
    setup: ox => `${plate(ox)} local m=Instance.new('Model') m.Parent=workspace
      local a=part('HA', Vector3.new(2,2,2), CFrame.new(${ox},${top}+20,0), true) a.RightSurface='Hinge' a.Parent=m
      local b=part('HB', Vector3.new(2,2,8), CFrame.new(${ox}+2,${top}+20,3), false) b.Parent=m m:MakeJoints()`,
    probe: () => `R(workspace.Model.HB,'B')`,
    verdict(t) {
      // pivot = right face center of HA at (ox+1, top+20, 0): the bar center stays 3 studs from the axis
      const dist = t.map(r => Math.hypot(r.B.y - (top + 20), r.B.z));
      const dspread = Math.max(...dist) - Math.min(...dist); const dx = Math.max(...t.map(r => Math.abs(r.B.x - t[0].B.x)));
      const swing = Math.max(...t.map(r => Math.asin(Math.max(-1, Math.min(1, Math.abs(r.B.ly))))));
      const low = Math.min(...t.map(r => r.B.y)) - (top + 20);
      return [swing > 1.2 && dspread < 0.3 && dx < 0.3 && low < -2.5, `maxSwing=${(swing * 57.3).toFixed(0)}deg lowest=${low.toFixed(2)} armSpread=${dspread.toFixed(3)} axialDrift=${dx.toFixed(3)}`];
    },
  },
  motor: { // free (unanchored) body driven by a Motor joint against a heavy base resting on the plate
    setup: ox => `${plate(ox)} local base=part('MB', Vector3.new(8,2,8), CFrame.new(${ox},${top}+1,0), false)
      local arm=part('MA', Vector3.new(1,1,6), CFrame.new(${ox},${top}+2.6,0), false)
      local m=Instance.new('Motor') m.Part0=base m.Part1=arm m.C0=CFrame.new(0,1.6,0)*rx(-math.pi/2) m.C1=rx(-math.pi/2)
      m.MaxVelocity=0.05 m.DesiredAngle=1000 m.Parent=base`,
    probe: () => `R(workspace.MA,'A') R(workspace.MB,'B')`,
    verdict(t) {
      const a0 = t[0].A, a1 = t[t.length - 1].A;
      const yaw = Math.acos(Math.max(-1, Math.min(1, a0.lx * a1.lx + a0.lz * a1.lz)));
      let maxSpin = 0; for (const r of t) maxSpin = Math.max(maxSpin, Math.abs(r.A.wy));
      const b = t[t.length - 1].B;
      return [yaw > 0.5 && Math.abs(b.y - (top + 1)) < 0.4 && Math.hypot(b.vx, b.vz) < 2, `armYaw=${(yaw * 57.3).toFixed(0)}deg baseY=${(b.y - top - 1).toFixed(3)} maxArmWy=${maxSpin.toFixed(2)}`];
    },
  },
  car: { // chassis + 4 ball wheels on Motor surfaces (RotateV, constant input): must drive
    setup: ox => `${plate(ox)} local m=Instance.new('Model') m.Name='Car' m.Parent=workspace
      local c=part('C', Vector3.new(4,1.2,6), CFrame.new(${ox},${top}+1.2,0), false) c.Parent=m
      for _,sx in ipairs({-1,1}) do for _,sz in ipairs({-2,2}) do local w=part('W', Vector3.new(2,2,2), CFrame.new(${ox}+sx*3,${top}+1.0,sz), false, 'Ball') w.Parent=m
        if sx<0 then w.RightSurface='Motor' w.RightSurfaceInput='Constant' w.RightParamB=0.1 else w.LeftSurface='Motor' w.LeftSurfaceInput='Constant' w.LeftParamB=-0.1 end end end
      m:MakeJoints()`,
    probe: () => `R(workspace.Car.C,'C')`,
    verdict(t) {
      const c0 = t[0].C, c1 = t[t.length - 1].C; const d = Math.hypot(c1.x - c0.x, c1.z - c0.z);
      return [d > 3 && d < 40 && c1.uy > 0.7 && c1.y > top && c1.y < top + 5, `driven=${d.toFixed(2)} (dx=${(c1.x - c0.x).toFixed(1)} dz=${(c1.z - c0.z).toFixed(1)}) up=${c1.uy.toFixed(2)} y=${(c1.y - top).toFixed(2)}`];
    },
  },
  ball: { // dropped bouncy ball, then rolling ball (sphere contact)
    setup: ox => `${plate(ox)} local b=part('BD', Vector3.new(2,2,2), CFrame.new(${ox},${top}+10,-10), false, 'Ball') b.Elasticity=0.8
      local r=part('BR', Vector3.new(2,2,2), CFrame.new(${ox}-20,${top}+1.0,10), false, 'Ball') r.Velocity=Vector3.new(20,0,0)`,
    probe: () => `R(workspace.BD,'D') R(workspace.BR,'R')`,
    verdict(t) {
      let firstHit = -1, rebound = 0;
      for (let i = 1; i < t.length; i++) { if (firstHit < 0 && t[i].D.vy > 0.5 && t[i - 1].D.vy < 0) firstHit = i; }
      if (firstHit > 0) rebound = Math.max(...t.slice(firstHit).map(r => r.D.y)) - (top + 1);
      const restY = t.slice(-30).reduce((a, r) => a + r.D.y, 0) / 30 - (top + 1);
      // rolling: after 1 s, |w| ~ |v|/r (r=1) and it still moves
      const k = Math.min(60, t.length - 1), r = t[k].R; const v = Math.hypot(r.vx, r.vz), w = Math.hypot(r.wx, r.wy, r.wz);
      const rollY = Math.max(...t.slice(0, 60).map(s => Math.abs(s.R.y - (top + 1))));
      const ok = rebound > 1 && Math.abs(restY) < 0.25 && v > 3 && Math.abs(w - v) < 0.5 * v && rollY < 0.3;
      return [ok, `rebound=${rebound.toFixed(2)} restDy=${restY.toFixed(3)} roll v=${v.toFixed(2)} w=${w.toFixed(2)} rollDy=${rollY.toFixed(3)}`];
    },
  },
};

async function runScenes(mode) {
  const e = await engine();
  const names = SCENES.filter(s => SC[s]);
  let lua = LUA_LIB;
  names.forEach((s, i) => { lua += `\ndo ${SC[s].setup(i * 100)} end`; });
  if (!e.exec(lua + `\nprint('[R] tag=ok')`)) throw new Error('setup script failed: ' + e.mod.UTF8ToString(e.mod._rbx_get_last_error()));
  if (e.mod._rc_set_physics_mode(mode) !== 1) throw new Error('set mode failed');
  e.exec("game:GetService('RunService'):Run()");
  const samples = Object.fromEntries(names.map(s => [s, []]));
  const steps = +(opt('steps') || 300);
  const t0 = Date.now();
  for (let i = 0; i <= steps; i++) {
    if (i) e.step(1);
    if (i % 2 === 0 || i === steps) for (const s of names) {
      const recs = e.query(LUA_LIB + SC[s].probe());
      samples[s].push(Object.fromEntries(recs.map(r => [r.tag, r])));
    }
  }
  const out = {};
  for (const s of names) {
    try { out[s] = SC[s].verdict(samples[s], names.indexOf(s) * 100); } catch (err) { out[s] = [false, 'probe error: ' + err.message]; }
  }
  out._ms = Date.now() - t0;
  return out;
}

async function runWalk(mode) {
  const e = await engine();
  e.mod._rbx_set_play_solo(1);
  if (e.mod._rc_set_physics_mode(mode) !== 1) throw new Error('set mode failed');
  if (e.load(MAPS.crossroads) !== 1) return [false, 'map load failed'];
  e.exec("pcall(function() game:GetService('RunService'):Run() end)");
  const torso = () => e.query(LUA_LIB + `local c=game.Players.LocalPlayer and game.Players.LocalPlayer.Character local t=c and c:FindFirstChild('Torso') if t then R(t,'T') end`)[0];
  let t = null;
  for (let i = 0; i < 40 && !(t = torso()); i++) e.step(15);
  if (!t) return [false, 'no character'];
  e.step(120);
  const spawn = torso();
  let maxY = spawn.y;
  for (let i = 0; i < 6; i++) { e.step(10); maxY = Math.max(maxY, torso().y); }
  const stand = torso();
  // Walk 30 studs along +x then -x (whichever is clear) using Humanoid:MoveTo.
  let best = 0, end = stand;
  for (const dx of [30, -30, 0, 0]) {
    const dz = dx ? 0 : (best ? 0 : 30);
    if (!dx && !dz) break;
    const s = torso();
    e.exec(`local c=game.Players.LocalPlayer.Character local m=workspace:FindFirstChild('WalkMark') or Instance.new('Part') m.Name='WalkMark' m.Anchored=true m.CanCollide=false m.Size=Vector3.new(1,1.2,1) m.Parent=workspace m.CFrame=CFrame.new(c.Torso.Position+Vector3.new(${dx},0,${dz})) c.Humanoid:MoveTo(m.Position, m)`);
    for (let i = 0; i < 12; i++) { e.step(10); const p = torso(); maxY = Math.max(maxY, p.y); end = p; }
    best = Math.max(best, Math.hypot(end.x - s.x, end.z - s.z));
    if (best > 8) break;
  }
  const upright = end.uy;
  const ok = best > 8 && upright > 0.8 && maxY < spawn.y + 3 && Math.abs(stand.y - spawn.y) < 1;
  return [ok, `spawnY=${spawn.y.toFixed(2)} standDy=${(stand.y - spawn.y).toFixed(2)} walked=${best.toFixed(2)} up=${upright.toFixed(2)} maxRise=${(maxY - spawn.y).toFixed(2)}`];
}

async function bench(mode, map) {
  const e = await engine();
  e.mod._rbx_set_play_solo(0);
  if (e.load(MAPS[map]) !== 1) return 'load failed';
  e.mod._rc_set_physics_mode(mode);
  e.exec("pcall(function() game:GetService('RunService'):Run() end)");
  e.step(+(opt('warm') || 60));
  // CPU time, not wall clock: agent-launched processes are CPU-throttled machine-side.
  const n = +(opt('n') || 30), c0 = Number(e.mod._rc_world2008_jolt_tick_calls()), t0 = process.hrtime.bigint(), u0 = process.cpuUsage();
  e.step(n);
  const wall = Number(process.hrtime.bigint() - t0) / 1e6, u = process.cpuUsage(u0), cpu = (u.user + u.system) / 1000;
  return `${(cpu / n).toFixed(2)} cpu-ms/step (wall ${(wall / n).toFixed(2)}, ticks ${Number(e.mod._rc_world2008_jolt_tick_calls()) - c0})`;
}

(async () => {
  const table = {};
  let fails = 0;
  for (const mode of modes) {
    const res = SCENES.some(s => SC[s]) ? await runScenes(mode) : {};
    if (SCENES.includes('walk')) res.walk = await runWalk(mode).catch(err => [false, 'error ' + err.message]);
    for (const [s, v] of Object.entries(res)) {
      if (s === '_ms') continue;
      console.log(`mode ${mode} ${s.padEnd(6)} ${v[0] ? 'PASS' : 'FAIL'}  ${v[1]}`);
      (table[s] = table[s] || {})[mode] = v[0] ? 'PASS' : 'FAIL';
      if (!v[0] && mode === 1) fails++;
    }
    for (const map of BENCH) console.log(`mode ${mode} bench ${map}: ${await bench(mode, map)}`);
  }
  console.log('\nscene  ' + modes.map(m => `m${m}  `).join(' '));
  for (const [s, r] of Object.entries(table)) console.log(s.padEnd(7) + modes.map(m => (r[m] || '-').padEnd(5)).join(' '));
  process.exitCode = fails ? 1 : 0;
})().catch(e => { console.error(e.stack || e); process.exitCode = 2; });
