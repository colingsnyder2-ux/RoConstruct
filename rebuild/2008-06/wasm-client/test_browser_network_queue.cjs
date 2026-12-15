// Exercise the actual EM_JS socket callbacks without booting the game server.
const assert = require('node:assert/strict');
const fs = require('node:fs');
const vm = require('node:vm');
const path = require('node:path');
const source = fs.readFileSync(path.join(__dirname, 'BrowserNetworkCompat.cpp'), 'utf8');
function body(name) {
  const start = source.indexOf(`EM_JS(int, ${name},`);
  assert.notEqual(start, -1);
  const first = source.indexOf(' {', start) + 2;
  const end = source.indexOf('\n});', first);
  assert.ok(end > first);
  return source.slice(first, end);
}
class Socket {
  constructor() { Socket.last = this; }
  send() {}
}
const memory = new ArrayBuffer(4096);
let wakes = 0;
const context = vm.createContext({
  Module: { rbxMpUrl: 'ws://example/mp', _rbx_mp_pump: () => { wakes++; } },
  WebSocket: Socket, ArrayBuffer, Uint8Array, Math,
  HEAPU8: new Uint8Array(memory), HEAP32: new Int32Array(memory), queueMicrotask,
});
const open = vm.compileFunction(body('rbx_mp_js_open'), ['port'], { parsingContext: context });
const recv = vm.compileFunction(body('rbx_mp_js_recv'), ['handle', 'buffer', 'capacity', 'port'], { parsingContext: context });
const handle = open(24567);
Socket.last.onmessage({data: new ArrayBuffer(1)});
assert.equal(recv(handle, 100, 100, 0), -1);
for (let i = 0; i < 3000; i++) {
  const frame = new Uint8Array([i & 255, i >> 8, i & 255, (i >> 8) & 255]);
  Socket.last.onmessage({data: frame.buffer});
}
for (let i = 0; i < 3000; i++) {
  assert.equal(recv(handle, 100, 100, 0), 2);
  assert.equal(context.HEAP32[0], i);
  assert.equal(context.HEAPU8[100] | (context.HEAPU8[101] << 8), i);
}
assert.equal(recv(handle, 100, 100, 0), -1);
assert.equal(context.Module.rbxMp.sockets[handle].queueHead, 0);
queueMicrotask(() => { assert.equal(wakes, 1); console.log('receive queue: 3000 packets ordered, malformed frame ignored, wake coalesced'); });
