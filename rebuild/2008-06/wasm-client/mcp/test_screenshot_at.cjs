// Quick check: screenshot_at (camera preset + capture in one call) headless.
const fs = require('fs');
const path = require('path');
const readline = require('readline');
const { spawn } = require('child_process');
const proc = spawn(process.execPath, [path.join(__dirname, 'server.cjs')], { stdio: ['pipe', 'pipe', 'inherit'] });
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
    setTimeout(() => { if (pending.has(id)) { pending.delete(id); reject(new Error('timeout')); } }, 180000);
  });
}
(async () => {
  await rpc('initialize', { protocolVersion: '2024-11-05', capabilities: {}, clientInfo: { name: 'shot-test', version: '1' } });
  proc.stdin.write(JSON.stringify({ jsonrpc: '2.0', method: 'notifications/initialized' }) + '\n');
  const list = await rpc('tools/list', {});
  console.log('has screenshot_at:', list.result.tools.some((t) => t.name === 'screenshot_at'), '| tools:', list.result.tools.length);
  const r = await rpc('tools/call', { name: 'screenshot_at', arguments: { path: '/studio/ragdoll_simulator', position: [-30, 95, -20], lookAt: [-70, 85, -70], waitMs: 5000 } });
  const img = r.result && r.result.content && r.result.content.find((c) => c.type === 'image');
  console.log('image chars:', img ? img.data.length : 0, 'isError:', !!(r.result && r.result.isError));
  if (img) {
    const out = path.join(__dirname, 'out', 'screenshot_at_test.png');
    fs.mkdirSync(path.dirname(out), { recursive: true });
    fs.writeFileSync(out, Buffer.from(img.data, 'base64'));
    console.log('saved', out);
  }
  proc.kill();
  process.exit(img ? 0 : 1);
})().catch((e) => { console.error(e); proc.kill(); process.exit(2); });
