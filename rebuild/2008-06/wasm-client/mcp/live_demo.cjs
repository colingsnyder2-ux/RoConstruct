// Live bridge demo: create a visible block in the open Studio tab via bridge.cjs.
const fs = require('fs');
const path = require('path');
const readline = require('readline');
const { spawn } = require('child_process');

const proc = spawn(process.execPath, [path.join(__dirname, 'bridge.cjs')], {
  stdio: ['pipe', 'pipe', 'inherit'],
  env: { ...process.env, BANLAND_MCP_CODE: 'bridge-test-code-01', BANLAND_BASE: 'https://banland.dev' },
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
    setTimeout(() => { if (pending.has(id)) { pending.delete(id); reject(new Error('timeout')); } }, 120000);
  });
}
async function call(name, args) {
  const msg = await rpc('tools/call', { name, arguments: args || {} });
  const r = msg.result || {};
  if (r.isError) throw new Error(`${name}: ${r.content && r.content[0] && r.content[0].text}`);
  return r;
}
const text = (r) => JSON.parse(r.content[0].text);

(async () => {
  await rpc('initialize', { protocolVersion: '2024-11-05', capabilities: {}, clientInfo: { name: 'live-demo', version: '1' } });
  proc.stdin.write(JSON.stringify({ jsonrpc: '2.0', method: 'notifications/initialized' }) + '\n');
  // Remove a previous demo block if present, then drop a fresh one above the tower.
  await call('instance_delete', { path: 'Workspace/LiveDemoBlock' }).catch(() => {});
  const made = text(await call('instance_create', {
    parentPath: 'Workspace', className: 'Part', name: 'LiveDemoBlock',
    props: { Size: [12, 12, 12], Position: [-70, 100, -70], BrickColor: 'Bright violet', Transparency: 0.15 },
  }));
  console.log('created:', made.path);
  const cam = text(await call('camera_set', { position: [-30, 95, -20], lookAt: [-70, 95, -70] }));
  console.log('camera:', JSON.stringify(cam));
  const shot = await call('studio_screenshot', { waitMs: 800 });
  const img = shot.content.find((c) => c.type === 'image');
  console.log('screenshot chars:', img ? img.data.length : 0);
  if (img) {
    const out = path.join(__dirname, 'out', 'bridge_live_demo.png');
    fs.mkdirSync(path.dirname(out), { recursive: true });
    fs.writeFileSync(out, Buffer.from(img.data, 'base64'));
    console.log('saved', out);
  }
  proc.kill();
  process.exit(0);
})().catch((e) => { console.error(e); proc.kill(); process.exit(1); });
