// Scripted MCP test client (no LLM): spawns server.cjs over stdio and runs
// the P1/P2 scenario against the Ragdoll Simulator place.
//   node mcp/test_client.cjs [--publish] [--screenshot] [place.rbxl]
const { spawn } = require('child_process');
const fs = require('fs');
const path = require('path');
const readline = require('readline');

const HERE = __dirname;
const ROOT = path.resolve(HERE, '..', '..', '..', '..');
const BUILD = process.env.BANLAND_BUILD || path.join(ROOT, 'work/wasm-client/stable-build');
const PLACE = process.argv.find((a) => a.endsWith('.rbxl')) ||
  path.join(BUILD, 'games/uploads/5dbde872119dce1a/ragdoll-simulator-eb4114.rbxl');
const PUBLISH = process.argv.includes('--publish');
const SCREENSHOT = process.argv.includes('--screenshot');
const BASE = (process.env.BANLAND_BASE || 'http://127.0.0.1:8795').replace(/\/$/, '');

let failures = 0;
function check(name, ok, detail) {
  console.log(`${ok ? 'PASS' : 'FAIL'} ${name}${detail ? ' -- ' + detail : ''}`);
  if (!ok) failures++;
}

const proc = spawn(process.execPath, [path.join(HERE, 'server.cjs')], {
  stdio: ['pipe', 'pipe', 'inherit'],
  env: { ...process.env, BANLAND_BUILD: BUILD, BANLAND_UID: process.env.BANLAND_UID || '5dbde872119dce1a' },
});
const pending = new Map();
let nextId = 1;
readline.createInterface({ input: proc.stdout }).on('line', (line) => {
  if (!line.trim()) return;
  let msg;
  try { msg = JSON.parse(line); } catch (e) { console.log('[server-stdout]', line); return; }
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
  const init = await rpc('initialize', { protocolVersion: '2024-11-05', capabilities: {}, clientInfo: { name: 'mcp-test', version: '1' } });
  check('initialize', !!(init.result && init.result.serverInfo), JSON.stringify(init.result && init.result.serverInfo));
  proc.stdin.write(JSON.stringify({ jsonrpc: '2.0', method: 'notifications/initialized' }) + '\n');
  const list = await rpc('tools/list', {});
  const names = list.result.tools.map((t) => t.name);
  check('tools/list has core tools', ['place_open', 'script_write', 'play_start', 'studio_screenshot'].every((n) => names.includes(n)), `${names.length} tools`);

  // P1: open + explore + edit + save/reload
  const opened = text(await call('place_open', { file: PLACE }));
  check('place_open', opened.nodes > 100, `${opened.label}: ${opened.nodes} nodes`);
  const found = text(await call('script_find', { query: 'RGServerMain' }));
  check('script_find RGServerMain', found.scripts.length === 1, JSON.stringify(found.scripts[0] || {}));
  if (found.scripts[0]) {
    const read0 = text(await call('script_read', { path: found.scripts[0].path }));
    check('script_read RGServerMain', read0.source.includes('makeDummy'), `${read0.source.length} chars`);
  }
  const createdPart = text(await call('instance_create', {
    parentPath: 'Workspace', className: 'Part', name: 'MCPTestPart',
    props: { Size: [6, 2, 6], Position: [0, 80, 0], Transparency: 0.5 },
  }));
  check('instance_create Part', !!createdPart.path, createdPart.path);
  const partProps = text(await call('instance_get', { path: createdPart.path }));
  const sizeProp = partProps.props.find((p) => p.n === 'Size');
  check('created Part Size applied', !!sizeProp && sizeProp.v.startsWith('6'), sizeProp && sizeProp.v);
  const createdScript = text(await call('instance_create', { parentPath: 'Workspace', className: 'Script', name: 'MCPTestScript' }));
  const src = "-- mcp test script\nprint('mcp-test-marker')\n";
  text(await call('script_write', { path: createdScript.path, source: src }));
  const readBack = text(await call('script_read', { path: createdScript.path }));
  check('script_write/read round-trip', readBack.source === src, createdScript.path);
  const q = text(await call('lua_query', { expr: '1+2' }));
  check('lua_query in edit mode', q.value === '3', JSON.stringify(q));
  const del = text(await call('instance_delete', { path: createdPart.path }));
  check('instance_delete', del.gone === true, JSON.stringify(del));
  fs.mkdirSync(path.join(HERE, 'out'), { recursive: true });
  const savedPath = path.join(HERE, 'out', 'mcp_test_out.rbxl');
  const saved = text(await call('place_save', { out: savedPath }));
  check('place_save', fs.existsSync(savedPath) && saved.bytes > 10000, `${saved.bytes} bytes`);
  text(await call('place_open', { file: savedPath }));
  const stillScript = text(await call('script_read', { path: createdScript.path }));
  check('saved script survives reopen', stillScript.source === src);
  const hist = text(await call('history_info'));
  console.log(`  history: ${JSON.stringify(hist)}`);

  // P2: playtest — move, then ragdoll tool equip/unequip
  text(await call('place_open', { file: PLACE }));
  const started = text(await call('play_start', {}));
  check('play_start torso', !!started.torso, JSON.stringify(started.torso));
  const moved = text(await call('play_assert_torso_moved', { seconds: 2, key: 'KeyW' }));
  console.log(`  moved: ${JSON.stringify(moved)}`);
  check('play W moves torso >2 studs', moved.distance > 2, `${moved.distance} studs`);
  const boolExpr = `(function() local c = game.Players.LocalPlayer.Character if not c then return 'none' end for _, o in ipairs(c:GetChildren()) do if o.Name == 'Ragdoll' and o.className == 'BoolValue' then return tostring(o.Value) end end return 'none' end)()`;
  text(await call('lua_exec', {
    code: `local p = game.Players.LocalPlayer local bp = p:FindFirstChild('Backpack') local t = bp and bp:FindFirstChild('Ragdoll') if t and p.Character then t.Parent = p.Character end`,
    stepSeconds: 1,
  }));
  const ragOn = text(await call('lua_query', { expr: boolExpr }));
  check('equip Ragdoll tool -> Ragdoll bool true', ragOn.value === 'true', JSON.stringify(ragOn));
  text(await call('lua_exec', {
    code: `local p = game.Players.LocalPlayer local c = p.Character local t = nil if c then for _, o in ipairs(c:GetChildren()) do if o.Name == 'Ragdoll' and (o.className == 'Tool' or o.className == 'HopperBin') then t = o end end end if t then t.Parent = p:FindFirstChild('Backpack') end`,
    stepSeconds: 1,
  }));
  // Poll: the diver may die/respawn mid-check; the bool must read false once settled.
  let ragOff = { value: null };
  for (let i = 0; i < 6 && ragOff.value !== 'false'; i++) {
    ragOff = text(await call('lua_query', { expr: boolExpr, stepSeconds: 1 }));
    if (ragOff.value !== 'false') text(await call('play_step', { seconds: 1 }));
  }
  check('unequip Ragdoll tool -> Ragdoll bool false', ragOff.value === 'false', JSON.stringify(ragOff));
  const out = text(await call('get_output', { since: 0, limit: 2000 }));
  const errLines = out.lines.filter((l) => /error/i.test(l));
  console.log(`  output lines=${out.lines.length}, error-ish=${errLines.length}${errLines.length ? ' e.g. ' + errLines[0].slice(0, 160) : ''}`);
  const cam = text(await call('camera_set', { position: [150, 25, -20], lookAt: [143, 18, -34] }));
  check('camera_set moves camera', !!cam.position && cam.position.includes('150'), JSON.stringify(cam));
  const mouseDown = text(await call('input_mouse', { action: 'down', button: 1 }));
  text(await call('input_mouse', { action: 'up', button: 1 }));
  check('input_mouse down/up', mouseDown.type === 3, JSON.stringify(mouseDown));
  const waited = text(await call('wait_until', { expr: '1==1', timeoutSeconds: 5 }));
  check('wait_until true', waited.satisfied === true, JSON.stringify(waited));
  const waitedTimeout = text(await call('wait_until', { expr: '1==2', timeoutSeconds: 1 }));
  check('wait_until timeout', waitedTimeout.satisfied === false, JSON.stringify(waitedTimeout));
  text(await call('play_stop', {}));

  // P3: publish (optional, cleans up after itself)
  if (PUBLISH) {
    const entry = text(await call('place_save_upload', { title: 'MCP Spike Test (delete me)' }));
    check('place_save_upload new', !!entry.file, entry.file);
    const r = await fetch(`${BASE}/upload/delete`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ uid: '5dbde872119dce1a', game: entry.file }),
    });
    check('cleanup delete upload', r.ok, String(r.status));
  }

  // P4: screenshot (optional)
  if (SCREENSHOT) {
    const shot = await call('studio_screenshot', { path: '/studio/ragdoll_simulator', waitMs: 5000 });
    const img = shot.content.find((c) => c.type === 'image');
    check('studio_screenshot returns image', !!img && img.data.length > 10000, img ? `${img.data.length} b64 chars` : 'no image');
    if (img) {
      const outPng = path.join(HERE, 'out', 'studio_screenshot.png');
      fs.writeFileSync(outPng, Buffer.from(img.data, 'base64'));
      console.log(`  screenshot saved: ${outPng}`);
    }
  }

  console.log(failures ? `\nFAIL (${failures} checks)` : '\nALL PASS');
  proc.kill();
  process.exit(failures ? 1 : 0);
})().catch((e) => { console.error('TEST ERROR', e); proc.kill(); process.exit(2); });
