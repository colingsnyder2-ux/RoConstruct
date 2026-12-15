// BrowserNetworkCompat send path (rbx_mp_js_send): every datagram is sent immediately, even when the socket is backed up
// and an old page still sets Module.rbxNetMode. Exercises the real EM_JS bodies in a vm with a fake WebSocket, like
// test_browser_network_queue.cjs.
const assert = require('node:assert/strict');
const fs = require('node:fs');
const vm = require('node:vm');
const path = require('node:path');
const source = fs.readFileSync(path.join(__dirname, 'BrowserNetworkCompat.cpp'), 'utf8');
function body(name) {
  const start = source.indexOf(`EM_JS(int, ${name},`);
  assert.notEqual(start, -1, name);
  const first = source.indexOf(' {', start) + 2;
  const end = source.indexOf('\n});', first);
  assert.ok(end > first);
  return source.slice(first, end);
}
function bodyVoid(name) {
  const start = source.indexOf(`EM_JS(void, ${name},`);
  assert.notEqual(start, -1, name);
  const first = source.indexOf(' {', start) + 2;
  const end = source.indexOf('\n});', first);
  assert.ok(end > first);
  return source.slice(first, end);
}
class FakeWS {
  constructor(url) { this.url = url; this.sent = []; this.bufferedAmount = 0; FakeWS.last = this; }
  send(m) { this.sent.push(m); }
}
const memory = new ArrayBuffer(4096);
let fakeNow = 1000;   // deterministic clock for the latest-wins windows
const context = vm.createContext({
  Module: { rbxMpUrl: 'ws://example/mp' },
  WebSocket: FakeWS, ArrayBuffer, Uint8Array, Math, Date: { now: () => fakeNow },
  HEAPU8: new Uint8Array(memory), HEAP32: new Int32Array(memory), queueMicrotask,
});
const open = vm.compileFunction(body('rbx_mp_js_open'), ['port'], { parsingContext: context });
const send = vm.compileFunction(bodyVoid('rbx_mp_js_send'), ['handle', 'port', 'data', 'length'], { parsingContext: context });
const handle = open(24567);
const ws = FakeWS.last;
ws.onopen();
const sock = () => context.Module.rbxMp.sockets[handle];
function burst(n, port = 24599) {
  context.HEAPU8.fill(7, 100, 108);
  for (let i = 0; i < n; i++) send(handle, port, 100, 8);
}

// Backed-up socket, stale rbxNetMode from an old page: nothing is shed.
context.Module.rbxNetMode = 2;
ws.bufferedAmount = 8000000;
burst(50);
assert.equal(ws.sent.length, 50, 'immediate send despite backlog');
console.log('send path: immediate, nothing shed');
