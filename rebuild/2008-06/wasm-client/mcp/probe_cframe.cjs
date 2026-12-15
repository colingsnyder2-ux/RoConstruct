// Probe: is Lua CFrame (rotation-preserving) an exact Position setter in 2008?
const { spawn } = require('child_process');
const path = require('path');
const readline = require('readline');
const HERE = __dirname;
const ROOT = path.resolve(HERE, '..', '..', '..', '..');
const BUILD = process.env.BANLAND_BUILD || path.join(ROOT, 'work/wasm-client/stable-build');
const PLACE = path.join(BUILD, 'games/uploads/5dbde872119dce1a/ragdoll-simulator-eb4114.rbxl');
const proc = spawn(process.execPath, [path.join(HERE, 'server.cjs')], {
  stdio: ['pipe', 'pipe', 'inherit'],
  env: { ...process.env, BANLAND_BUILD: BUILD },
});
const pending = new Map();
let nextId = 1;
readline.createInterface({ input: proc.stdout }).on('line', (line) => {
  if (!line.trim()) return;
  let msg;
  try { msg = JSON.parse(line); } catch (e) { return; }
  const p = pending.get(msg.id);
  if (p) { pending.delete(msg.id); p(msg); }
});
function rpc(method, params) {
  const id = nextId++;
  return new Promise((resolve, reject) => {
    pending.set(id, resolve);
    proc.stdin.write(JSON.stringify({ jsonrpc: '2.0', id, method, params }) + '\n');
    setTimeout(() => { if (pending.has(id)) { pending.delete(id); reject(new Error('timeout')); } }, 240000);
  });
}
async function call(name, args) {
  const msg = await rpc('tools/call', { name, arguments: args || {} });
  const r = msg.result || {};
  if (r.isError) throw new Error(`${name} error: ${r.content && r.content[0] && r.content[0].text}`);
  return JSON.parse(r.content[0].text);
}
const q = async (expr) => (await call('lua_query', { expr })).value;
(async () => {
  await rpc('initialize', { protocolVersion: '2024-11-05', capabilities: {}, clientInfo: { name: 'cf-probe', version: '1' } });
  proc.stdin.write(JSON.stringify({ jsonrpc: '2.0', method: 'notifications/initialized' }) + '\n');
  await call('place_open', { file: PLACE });

  await call('instance_create', { parentPath: 'Workspace', className: 'Part', name: 'ProbeCF', props: { Size: [4, 168, 4], Position: [500, 84, 500] } });
  console.log('after create  pos=', await q(`tostring(workspace:FindFirstChild('ProbeCF').Position)`), ' size=', await q(`tostring(workspace:FindFirstChild('ProbeCF').Size)`));

  // Rotate it 0.5 rad about Y via CFrame, then set position via rotation-preserving CFrame.
  await call('lua_exec', { code: `local o = workspace:FindFirstChild('ProbeCF') o.CFrame = o.CFrame * (CFrame.Angles or CFrame.fromEulerAnglesXYZ)(0, 0.5, 0)`, stepSeconds: 0.2 });
  console.log('after rotate  cf=', await q(`tostring(workspace:FindFirstChild('ProbeCF').CFrame)`));
  const r1 = await call('lua_exec', { code: `local o = workspace:FindFirstChild('ProbeCF') local cf = o.CFrame o.CFrame = CFrame.new(520, 90, 520) * (cf - cf.p) print('done')`, stepSeconds: 0.2 });
  console.log('rot-preserving set result:', JSON.stringify(r1));
  console.log('after CF set  pos=', await q(`tostring(workspace:FindFirstChild('ProbeCF').Position)`), ' cf=', await q(`tostring(workspace:FindFirstChild('ProbeCF').CFrame)`));

  // Resize via props (bottom-anchor drift), then CF-reset position, read back.
  try { await call('instance_set', { path: 'Workspace/ProbeCF', prop: 'Size', value: [4, 20, 4] }); }
  catch (e) { console.log('resize via instance_set failed (continuing):', e.message.slice(0, 120)); }
  console.log('after resize  pos=', await q(`tostring(workspace:FindFirstChild('ProbeCF').Position)`), ' size=', await q(`tostring(workspace:FindFirstChild('ProbeCF').Size)`));
  await call('lua_exec', { code: `local o = workspace:FindFirstChild('ProbeCF') local cf = o.CFrame o.CFrame = CFrame.new(520, 90, 520) * (cf - cf.p)`, stepSeconds: 0.2 });
  console.log('after CF fix  pos=', await q(`tostring(workspace:FindFirstChild('ProbeCF').Position)`));

  // SpawnLocation reliability of Lua CFrame set.
  await call('instance_create', { parentPath: 'Workspace', className: 'SpawnLocation', name: 'ProbeSpawn', props: { Size: [6, 1, 6], Position: [530, 2, 530] } });
  console.log('spawn after create pos=', await q(`tostring(workspace:FindFirstChild('ProbeSpawn').Position)`));
  const r2 = await call('lua_exec', { code: `local o = workspace:FindFirstChild('ProbeSpawn') o.CFrame = CFrame.new(540, 3, 540) print('done')`, stepSeconds: 0.2 });
  console.log('spawn CF set result:', JSON.stringify(r2));
  console.log('spawn after CF set pos=', await q(`tostring(workspace:FindFirstChild('ProbeSpawn').Position)`));

  proc.kill();
  process.exit(0);
})().catch((e) => { console.error(e); proc.kill(); process.exit(2); });
