// Relay delivery order (mp_server.cjs, --relay-only): a raw-socket receiver pauses while a client floods it, then
// another client's marker frames are sent. The 2008 relay delivers strict FIFO (markers last), even to an old page
// that still asks for ?netmode=2. Runs its own throwaway relay-only server on scratch ports.
const assert = require('node:assert/strict');
const { spawn } = require('node:child_process');
const net = require('node:net');
const path = require('node:path');

const sleep = ms => new Promise(r => setTimeout(r, ms));
const FLOOD = 1500, SIZE = 65536;   // ~98 MB: exceeds loopback kernel buffers so relay backpressure engages
const OWNER = 24567, FLOODER = 24568, RECEIVER = 24569;

async function startRelay(httpPort, gamePort) {
  const server = spawn(process.execPath, [path.join(__dirname, 'mp_server.cjs'),
    '--relay-only', '--host-token', 'a'.repeat(32), '--map', 'crossroads',
    '--port', String(httpPort), '--game-port', String(gamePort)],
    { cwd: path.join(__dirname, '..', '..', '..'), stdio: ['ignore', 'pipe', 'pipe'] });
  let log = '';
  server.stdout.on('data', d => { log += d; });
  server.stderr.on('data', d => { log += d; });
  const deadline = Date.now() + 30000;
  for (;;) {
    try {
      const res = await fetch(`http://127.0.0.1:${httpPort}/players`);
      if (res.ok) return { server, log: () => log };
    } catch (e) {}
    if (Date.now() > deadline) throw new Error('relay did not come up:\n' + log.slice(-2000));
    await sleep(250);
  }
}
function wsConnect(httpPort, port, netmode) {
  return new Promise((resolve, reject) => {
    const ws = new WebSocket(`ws://127.0.0.1:${httpPort}/mp?port=${port}&netmode=${netmode}&physmode=0`);
    ws.addEventListener('open', () => resolve(ws), { once: true });
    ws.addEventListener('error', reject, { once: true });
  });
}
// Raw WebSocket client that pauses reading, forcing relay backpressure.
function rawReceiver(httpPort, port) {
  return new Promise((resolve, reject) => {
    const sock = net.connect(httpPort, '127.0.0.1', () => {
      sock.write('GET /mp?port=' + port + '&netmode=0&physmode=0 HTTP/1.1\r\n' +
        'Host: 127.0.0.1\r\nUpgrade: websocket\r\nConnection: Upgrade\r\n' +
        'Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\nSec-WebSocket-Version: 13\r\n\r\n');
    });
    let buf = Buffer.alloc(0), handshaken = false;
    const received = [];
    sock.on('data', (chunk) => {
      buf = Buffer.concat([buf, chunk]);
      if (!handshaken) {
        const end = buf.indexOf('\r\n\r\n');
        if (end < 0) return;
        assert.match(buf.subarray(0, end).toString(), /101/);
        buf = buf.subarray(end + 4);
        handshaken = true;
        sock.pause();   // stop reading: relay outbound queue must back up
        resolve({ sock, received });
      }
      for (;;) {   // parse server->client frames (unmasked)
        if (buf.length < 2) break;
        let len = buf[1] & 127, off = 2;
        if (len === 126) { if (buf.length < 4) break; len = buf.readUInt16BE(2); off = 4; }
        else if (len === 127) { if (buf.length < 10) break; len = Number(buf.readBigUInt64BE(2)); off = 10; }
        if (buf.length < off + len) break;
        const payload = buf.subarray(off, off + len);
        if ((buf[0] & 15) === 2 && payload.length >= 6)
          received.push({ from: payload.readUInt16LE(0), seq: payload.readUInt32BE(2) });
        buf = buf.subarray(off + len);
      }
    });
    sock.on('error', reject);
  });
}
function frame(dstPort, seq, size) {
  const b = Buffer.alloc(size, 0x42);
  b.writeUInt16LE(dstPort, 0);
  b.writeUInt32BE(seq, 2);
  return b;
}
async function scenario(httpPort, gamePort, netmode) {
  const { server } = await startRelay(httpPort, gamePort);
  const clients = [];
  try {
    const owner = await wsConnect(httpPort, OWNER, netmode); clients.push(owner);
    const flooder = await wsConnect(httpPort, FLOODER, 0); clients.push(flooder);
    const info = await (await fetch(`http://127.0.0.1:${httpPort}/players`)).json();
    assert.equal(info.owner, OWNER, 'first joiner owns the physics mode');
    assert.equal(info.networking, 0, 'netmode ignored');
    const { sock, received } = await rawReceiver(httpPort, RECEIVER);
    clients.push({ close: () => sock.destroy() });
    for (let i = 0; i < FLOOD; i++) flooder.send(frame(RECEIVER, i, SIZE));
    await sleep(2000);   // flood reaches the relay and queues behind the paused receiver
    for (let k = 0; k < 5; k++) owner.send(frame(RECEIVER, 900001 + k, 16));
    await sleep(300);
    sock.resume();
    const deadline = Date.now() + 20000;
    while (received.length < FLOOD + 5 && Date.now() < deadline) await sleep(100);
    assert.equal(received.length, FLOOD + 5, `all frames delivered, got ${received.length}`);
    const firstMarker = received.findIndex(r => r.seq >= 900001);
    assert.ok(firstMarker >= 0, 'owner markers delivered');
    return firstMarker;
  } finally {
    for (const c of clients) try { c.close(); } catch (e) {}
    server.kill('SIGKILL');
    await sleep(300);
  }
}

(async () => {
  const first = await scenario(19398, 55398, 2);
  assert.ok(first > 1200, `FIFO: owner markers last (index ${first})`);
  console.log(`relay FIFO: first owner marker at ${first}/${FLOOD + 5}`);
})().catch(err => { console.error(err); process.exitCode = 1; });
