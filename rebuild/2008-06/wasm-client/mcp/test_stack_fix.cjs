// Regression: instance_create must land parts at requested Position even when
// props list Position before Size (2008 bottom-anchored Size setter used to
// shift centres up by half the height delta -> parts stacked tens of studs off).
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
const near = (a, b, tol) => Math.abs(a - b) <= tol;
(async () => {
  await rpc('initialize', { protocolVersion: '2024-11-05', capabilities: {}, clientInfo: { name: 'stack-fix-test', version: '1' } });
  proc.stdin.write(JSON.stringify({ jsonrpc: '2.0', method: 'notifications/initialized' }) + '\n');
  await call('place_open', { file: PLACE });
  let fail = 0;
  const cases = [
    { name: 'StackTestTall', props: { Position: [500, 84, 500], Size: [4, 168, 4] } },
    { name: 'StackTestFlat', props: { Position: [520, 1, 500], Size: [20, 2, 20] } },
    { name: 'StackTestMid', props: { Position: [480, 10, 520], Size: [6, 12, 6] } },
  ];
  for (const c of cases) {
    const made = await call('instance_create', { parentPath: 'Workspace', className: 'Part', name: c.name, props: c.props });
    const pq = async (expr) => (await call('lua_query', { expr })).value;
    const pos = ((await pq(`tostring(workspace:FindFirstChild('${c.name}').Position)`)) || '').split(',').map(Number);
    const size = ((await pq(`tostring(workspace:FindFirstChild('${c.name}').Size)`)) || '').split(',').map(Number);
    const okP = pos.length === 3 && c.props.Position.every((v, i) => near(pos[i], v, 1));
    const okS = size.length === 3 && c.props.Size.every((v, i) => near(size[i], v, 1));
    console.log(`${okP && okS ? 'PASS' : 'FAIL'} ${c.name} wantPos=${c.props.Position} gotPos=${pos} wantSize=${c.props.Size} gotSize=${size} verify=${JSON.stringify(made.propsApplied && made.propsApplied.__verify)}`);
    if (!okP || !okS) fail++;
  }
  proc.kill();
  process.exit(fail ? 1 : 0);
})().catch((e) => { console.error(e); proc.kill(); process.exit(2); });
