// Banland Studio MCP bridge (anyone mode): a tiny stdio MCP server with no
// engine files of its own. Tool calls are forwarded over HTTPS to the relay
// in serve.py (/mcp/call), which delivers them to a Banland browser tab
// running the MCP panel with the same pairing code; the tab executes the
// tool in its real Studio/Play Solo session and posts the result back.
//
//   BANLAND_MCP_CODE=<code from the page's MCP panel> node bridge.cjs
//   BANLAND_BASE=https://banland.dev   (default; use http://127.0.0.1:8795 locally)
console.log = (...a) => console.error(...a); // stdout is the MCP channel
const { TOOLS } = require('./tools.cjs');
const { serveStdio } = require('./protocol.cjs');

const CODE = process.env.BANLAND_MCP_CODE || '';
const BASE = (process.env.BANLAND_BASE || 'https://banland.dev').replace(/\/$/, '');

if (CODE) {   // heartbeat so the page panel can show "bridge connected"
  const beat = async () => {
    try { await fetch(`${BASE}/mcp/heartbeat?code=${encodeURIComponent(CODE)}`); } catch (e) { /* relay down: tools will surface it */ }
  };
  beat();
  setInterval(beat, 15000).unref();
}

async function handle(tool, args) {
  if (!CODE) {
    throw new Error('BANLAND_MCP_CODE is not set: open banland.dev, click MCP at the top, copy the pairing code (or config snippet)');
  }
  const ctl = new AbortController();
  const timer = setTimeout(() => ctl.abort(), 180000);
  try {
    const r = await fetch(`${BASE}/mcp/call`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ code: CODE, tool, args }),
      signal: ctl.signal,
    });
    const body = await r.text();
    let j;
    try { j = JSON.parse(body); } catch (e) { throw new Error(`bridge relay ${r.status} (non-JSON response; Cloudflare timeout?)`); }
    if (!r.ok) throw new Error((j && j.error) || `bridge relay ${r.status}`);
    return j; // already an MCP result ({content:[...]})
  } finally { clearTimeout(timer); }
}

serveStdio({ name: 'banland-studio-bridge', version: '1.0.0', tools: TOOLS, handle });
