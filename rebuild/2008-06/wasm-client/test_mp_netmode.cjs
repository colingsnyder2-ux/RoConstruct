// Join parameters: old pages still send ?netmode= on the relay WebSocket upgrade; the server ignores it (2008 relay only,
// /players networking is always 0) and still records physmode, clamped, with first-player ownership sticky. Runs its own
// throwaway server on scratch ports; never touches the live game servers.
const assert = require('node:assert/strict');
const { spawn } = require('node:child_process');
const path = require('node:path');

const HTTP_PORT = 19397, GAME_PORT = 55397;
const server = spawn(process.execPath, [path.join(__dirname, 'mp_server.cjs'),
  '--map', 'crossroads', '--port', String(HTTP_PORT), '--game-port', String(GAME_PORT)],
  { cwd: path.join(__dirname, '..', '..', '..'), stdio: ['ignore', 'pipe', 'pipe'] });
let serverLog = '';
server.stdout.on('data', d => { serverLog += d; });
server.stderr.on('data', d => { serverLog += d; });

const sleep = ms => new Promise(r => setTimeout(r, ms));
async function players() {
  const res = await fetch(`http://127.0.0.1:${HTTP_PORT}/players`);
  assert.equal(res.status, 200);
  return res.json();
}
async function waitUp() {
  const deadline = Date.now() + 60000;
  for (;;) {
    try { return await players(); } catch (e) {
      if (Date.now() > deadline) throw new Error('mp_server did not come up:\n' + serverLog.slice(-2000));
      await sleep(500);
    }
  }
}
function connect(port, netmode, physmode = 0) {
  return new Promise((resolve, reject) => {
    const ws = new WebSocket(`ws://127.0.0.1:${HTTP_PORT}/mp?port=${port}&netmode=${netmode}&physmode=${physmode}`);
    ws.addEventListener('open', () => resolve(ws), { once: true });
    ws.addEventListener('error', reject, { once: true });
  });
}

(async () => {
  const sockets = [];
  try {
    await waitUp();
    sockets.push(await connect(24567, 2, 2));   // old client on a removed netmode still joins
    let info = await players();
    assert.deepEqual(info.physmodes, [2], 'Jolt physmode recorded');
    assert.equal(info.owner, 24567, 'first player owns the server physics mode');
    assert.equal(info.physics, 2, 'owner physics = first player physmode');
    assert.equal(info.networking, 0, 'netmode ignored');
    sockets.push(await connect(24568, 1, 0));
    info = await players();
    assert.equal(info.players, 2);
    assert.equal(info.owner, 24567, 'ownership stays with the first player');
    assert.equal(info.physics, 2, 'owner physics unchanged by later joiner');
    sockets.push(await connect(24569, 9, 9));
    assert.deepEqual((await players()).physmodes, [0, 2], 'invalid physmode clamps to 2008 (0)');
    sockets[0].close();
    await sleep(300);
    info = await players();
    assert.equal(info.owner, 24567, 'ownership is sticky even after the owner leaves');
    assert.equal(info.physics, 2, 'owner physics sticky after owner leaves');
    console.log('join parameters: netmode ignored, physmode recorded and clamped, first-player ownership sticky');
  } finally {
    for (const ws of sockets) try { ws.close(); } catch (e) {}
    server.kill('SIGKILL');
  }
})().catch(err => { console.error(err); process.exitCode = 1; });
