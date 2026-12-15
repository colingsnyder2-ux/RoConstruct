// Minimal MCP stdio transport (JSON-RPC 2.0, newline-delimited), shared by
// the headless server (server.cjs) and the browser bridge forwarder
// (bridge.cjs). Stdout is protocol-only; log to stderr.
const readline = require('readline');

function textResult(value) {
  return {
    content: [{
      type: 'text',
      text: typeof value === 'string' ? value : JSON.stringify(value, null, 1),
    }],
  };
}

function imageResult(base64) {
  return { content: [{ type: 'image', data: base64, mimeType: 'image/png' }] };
}

function serveStdio({ name, version, tools, handle }) {
  const rl = readline.createInterface({ input: process.stdin, terminal: false });
  const send = (obj) => process.stdout.write(JSON.stringify(obj) + '\n');
  rl.on('line', async (line) => {
    if (!line.trim()) return;
    let msg;
    try { msg = JSON.parse(line); } catch (e) { return; }
    const id = msg.id;
    const reply = (result) => send({ jsonrpc: '2.0', id, result });
    const replyErr = (code, message) => send({ jsonrpc: '2.0', id, error: { code, message } });
    if (id === undefined || id === null) return; // notification (e.g. initialized)
    try {
      if (msg.method === 'initialize') {
        reply({
          protocolVersion: (msg.params && msg.params.protocolVersion) || '2024-11-05',
          capabilities: { tools: {} },
          serverInfo: { name, version },
        });
      } else if (msg.method === 'ping') {
        reply({});
      } else if (msg.method === 'tools/list') {
        reply({ tools });
      } else if (msg.method === 'tools/call') {
        const { name: tool, arguments: args } = msg.params || {};
        try {
          const result = await handle(tool, args || {});
          reply(result && result.content ? result : textResult(result));
        } catch (e) {
          reply({ content: [{ type: 'text', text: String((e && e.stack) || e) }], isError: true });
        }
      } else {
        replyErr(-32601, `method not found: ${msg.method}`);
      }
    } catch (e) {
      replyErr(-32603, String((e && e.stack) || e));
    }
  });
}

module.exports = { serveStdio, textResult, imageResult };
