// End-to-end bridge test: spawns bridge.cjs (anyone mode) and drives a real
// Banland browser tab (already open in Studio on the test place, with
// localStorage rc2008.mcpCode = BANLAND_MCP_CODE).
//   BANLAND_MCP_CODE=bridge-test-code-01 node mcp/test_bridge.cjs
const fs = require('fs');
const path = require('path');
const readline = require('readline');
const { spawn } = require('child_process');

const CODE = process.env.BANLAND_MCP_CODE || 'bridge-test-code-01';
const BASE = process.env.BANLAND_BASE || 'https://banland.dev';
let failures = 0;
const check = (n, ok, d) => { console.log(`${ok ? 'PASS' : 'FAIL'} ${n}${d ? ' -- ' + d : ''}`); if (!ok) failures++; };

const proc = spawn(process.execPath, [path.join(__dirname, 'bridge.cjs')], {
  stdio: ['pipe', 'pipe', 'inherit'],
  env: { ...process.env, BANLAND_MCP_CODE: CODE, BANLAND_BASE: BASE },
});
const pending = new Map();
let nextId = 1;
readline.createInterface({ input: proc.stdout }).on('line', (line) => {
  if (!line.trim()) return;
  let msg;
  try { msg = JSON.parse(line); } catch (e) { console.log('[bridge-stdout]', line); return; }
  const p = pending.get(msg.id);
  if (p) { pending.delete(msg.id); p(msg); }
});
function rpc(method, params) {
  const id = nextId++;
  return new Promise((resolve, reject) => {
    pending.set(id, resolve);
    proc.stdin.write(JSON.stringify({ jsonrpc: '2.0', id, method, params }) + '\n');
    setTimeout(() => { if (pending.has(id)) { pending.delete(id); reject(new Error('timeout: ' + method)); } }, 240000);
  });
}
async function call(name, args) {
  const msg = await rpc('tools/call', { name, arguments: args || {} });
  const r = msg.result || {};
  if (r.isError) throw new Error(`${name} error: ${r.content && r.content[0] && r.content[0].text}`);
  return r;
}
const text = (r) => JSON.parse(r.content[0].text);

(async () => {
  await rpc('initialize', { protocolVersion: '2024-11-05', capabilities: {}, clientInfo: { name: 'bridge-test', version: '1' } });
  proc.stdin.write(JSON.stringify({ jsonrpc: '2.0', method: 'notifications/initialized' }) + '\n');
  const summary = text(await call('place_summary', {}));
  check('bridge place_summary (tab)', summary.nodes > 100, `${summary.label}: ${summary.nodes} nodes`);
  const found = text(await call('script_find', { query: 'RGTool' }));
  check('bridge script_find', found.scripts.length >= 1, JSON.stringify(found.scripts[0] || {}));
  const q = text(await call('lua_query', { expr: '1+2' }));
  check('bridge lua_query', q.value === '3', JSON.stringify(q));
  const created = text(await call('instance_create', {
    parentPath: 'Workspace', className: 'Part', name: 'MCPBridgePart', props: { Size: [6, 2, 6] },
  }));
  check('bridge instance_create', !!created.path, created.path);
  const got = text(await call('instance_get', { path: created.path }));
  const size = got.props.find((p) => p.n === 'Size');
  check('bridge instance_get Size', !!size && size.v.startsWith('6'), size && size.v);
  const shot = await call('studio_screenshot', { waitMs: 600 });
  const img = shot.content.find((c) => c.type === 'image');
  check('bridge canvas screenshot', !!img && img.data.length > 5000, img ? `${img.data.length} b64 chars` : 'none');
  if (img) {
    const outPng = path.join(__dirname, 'out', 'bridge_screenshot.png');
    fs.mkdirSync(path.dirname(outPng), { recursive: true });
    fs.writeFileSync(outPng, Buffer.from(img.data, 'base64'));
    console.log('  saved', outPng);
  }
  const del = text(await call('instance_delete', { path: created.path }));
  check('bridge instance_delete', del.gone === true, JSON.stringify(del));
  const started = text(await call('play_start', {}));
  check('bridge play_start', !!started.torso, JSON.stringify(started.torso));
  const moved = text(await call('play_assert_torso_moved', { seconds: 2, key: 'KeyW' }));
  console.log('  moved:', JSON.stringify(moved));
  check('bridge play KeyW assertion (auto play_start in tab)', moved.distance > 2, `${moved.distance} studs`);
  const cam = text(await call('camera_set', { position: [150, 25, -20], lookAt: [143, 18, -34] }));
  check('bridge camera_set', !!cam.ok && String(cam.position).includes('150'), JSON.stringify(cam).slice(0, 200));
  const mouse = text(await call('input_mouse', { action: 'down', button: 1, x: 100, y: 100 }));
  await call('input_mouse', { action: 'up', button: 1, x: 100, y: 100 });
  check('bridge input_mouse', mouse.type === 3, JSON.stringify(mouse));
  const waited = text(await call('wait_until', { expr: '1+1==2', timeoutSeconds: 5 }));
  check('bridge wait_until', waited.satisfied === true, JSON.stringify(waited));
  // place_open by raw file content (tiny baseplate) — destructive to the tab doc, so last.
  const tiny = '<roblox version="4"><Item class="Workspace"><Properties><string name="Name">Workspace</string></Properties>' +
    '<Item class="Part"><Properties><bool name="Anchored">true</bool><CoordinateFrame name="CFrame"><X>0</X><Y>-0.6</Y><Z>0</Z>' +
    '<R00>1</R00><R01>0</R01><R02>0</R02><R10>0</R10><R11>1</R11><R12>0</R12><R20>0</R20><R21>0</R21><R22>1</R22></CoordinateFrame>' +
    '<string name="Name">Baseplate</string><Vector3 name="size"><X>512</X><Y>1.2</Y><Z>512</Z></Vector3></Properties></Item></Item></roblox>';
  const opened = text(await call('place_open', { contentBase64: Buffer.from(tiny).toString('base64'), filename: 'tiny.rbxl' }));
  check('bridge place_open contentBase64', !!opened.opened, JSON.stringify(opened).slice(0, 200));
  const tinySummary = text(await call('place_summary', {}));
  check('content place loaded (small)', tinySummary.nodes < 100, `${tinySummary.nodes} nodes`);

  console.log(failures ? `\nFAIL (${failures})` : '\nALL PASS');
  proc.kill();
  process.exit(failures ? 1 : 0);
})().catch((e) => { console.error('TEST ERROR', e); proc.kill(); process.exit(2); });
