// Multiplayer host for the 2008-06 WebAssembly client: one Node process that is
//  1. the datagram relay: a WebSocket endpoint (/mp?port=N) per RakNet socket. Each binary message is one UDP
//     datagram framed [u16 port][payload]; the relay rewrites the destination port to the sender's port and forwards
//     it. It never looks inside the payload (RakNet + Replicator run unchanged in every peer).
//  2. the headless game server: the same roconstruct2008.wasm, no renderer (rbx_init_headless), running the place
//     and the real 2008 NetworkServer, connected to the relay like any browser tab.
// Usage: node mp_server.cjs [--map crossroads] [--port 8796] [--host 0.0.0.0] [--game-port 53640] [--mode play|edit] [--key <hex>]
// --mode edit (Team Create): NetworkServer only - no characters, RunService never runs (DataModel::doStep still raises
// Heartbeat, which pumps Peer/Replicator), so clients' Studio edits replicate through the server to every client.
// --key: WebSocket upgrades and GET /save need ?key=<key> (Team Create invite key).
// --relay-only --host-token <hex> (browser self-hosting, serve.py /selfhost/claim): no game server here; the game port can only be
// bound by the tab that claimed the game (?host=<token>), whose Worker runs the server (host_worker.js). Exits when that socket
// closes (or never opens within 90 s), so serve.py falls back to a Node server at once.
'use strict';
const http = require('http');
const crypto = require('crypto');
const fs = require('fs');
const path = require('path');
const os = require('os');

// Give every Node-hosted game server more CPU time under load, including
// servers launched on demand and after watchdog restarts. Realtime priority
// can starve the operating system, so use the highest normal scheduling class.
if (process.platform === 'win32') {
  try {
    os.setPriority(0, os.constants.priority.PRIORITY_HIGH);
  } catch (err) {
    console.warn(`[server] Could not set high process priority: ${err.message}`);
  }
}

const arg = (name, def) => { const i = process.argv.indexOf('--' + name); return i > 0 ? process.argv[i + 1] : def; };
const HTTP_PORT = +arg('port', 8796);
const GAME_PORT = +arg('game-port', 53640);
const MAP = arg('map', 'crossroads');
const MODE = arg('mode', 'play');
const DEBUG_POS = process.argv.includes('--debug-pos');   // print every character's server-side position (compare with the client's ?debugpos=1)
const KEY = arg('key', '');
if (KEY && !/^[a-f0-9]{32}$/.test(KEY)) { console.error('bad --key'); process.exit(2); }
const RELAY_ONLY = process.argv.includes('--relay-only');
const HOST_TOKEN = arg('host-token', '');
if (RELAY_ONLY && !/^[a-f0-9]{32}$/.test(HOST_TOKEN)) { console.error('--relay-only needs --host-token <32 hex>'); process.exit(2); }
const tokenOk = (t, want) => typeof t === 'string' && t.length === want.length && crypto.timingSafeEqual(Buffer.from(t), Buffer.from(want));
const keyOk = (k) => !KEY || tokenOk(k, KEY);
let game = null;   // the wasm module once the place is loaded (GET /save)
const BUILD = process.env.MP_BUILD || path.resolve(__dirname, '../../../work/wasm-client/browser-build');

// ---- relay (RFC 6455, binary frames only; ponytail: no fragmentation/extensions, RakNet datagrams are < 1.5 KB)
const peers = new Map();   // RakNet port -> socket
const peer_ips = new Map();   // RakNet port -> real external client IP (from serve.py X-Forwarded-For / Cloudflare)
let PLACE_FILE = '';

// ---- persistent bans: names, permanently recorded UIDs, real source IPs. Owner CLI: ban_tool.py
const BANS_FILE = process.env.BANS_FILE || path.resolve(__dirname, '../../../work/wasm-client/bans.json');
function readBans() {
  let d = {};
  try { d = JSON.parse(fs.readFileSync(BANS_FILE, 'utf8')); } catch (e) {}
  return {
    names: Array.isArray(d.names) ? d.names.map(String) : [],
    ips: Array.isArray(d.ips) ? d.ips.map(String) : [],
    uids: Array.isArray(d.uids) ? d.uids.map(String) : [],
    shadow_names: Array.isArray(d.shadow_names) ? d.shadow_names.map(String) : [],
    shadow_uids: Array.isArray(d.shadow_uids) ? d.shadow_uids.map(String) : [],
  };
}
function writeBans(d) {
  const tmp = BANS_FILE + '.tmp';
  fs.mkdirSync(path.dirname(BANS_FILE), { recursive: true });
  fs.writeFileSync(tmp, JSON.stringify(d, null, 1));
  fs.renameSync(tmp, BANS_FILE);
}
function normName(s) { return String(s || '').trim().toLowerCase(); }
function normUid(s) { return String(s || '').trim().toLowerCase(); }
function normIp(s) {
  let v = String(s || '').trim().split(',')[0].trim();
  if (v.startsWith('::ffff:')) v = v.slice(7);
  return v;
}
function requestIp(req, sock) {
  const peer = normIp(sock && sock.remoteAddress || '');
  const loopback = peer === '127.0.0.1' || peer === '::1' || peer === 'localhost';
  if (loopback) {
    const forwarded = req.headers['x-forwarded-for'] || req.headers['cf-connecting-ip'] || req.headers['x-real-ip'] || '';
    const candidate = normIp(forwarded);
    if (candidate) return candidate;
  }
  return peer;
}
function nameBanned(name) { const n = normName(name); return !!n && readBans().names.some((x) => normName(x) === n); }
function shadowNameBanned(name) { const n = normName(name); return !!n && readBans().shadow_names.some((x) => normName(x) === n); }
function ipBanned(ip) { const v = normIp(ip); return !!v && readBans().ips.some((x) => normIp(x) === v); }
function uidBanned(uid) { const v = normUid(uid); return !!v && readBans().uids.some((x) => normUid(x) === v); }
function shadowUidBanned(uid) { const v = normUid(uid); return !!v && readBans().shadow_uids.some((x) => normUid(x) === v); }
function addIpBan(ip) {
  const value = normIp(ip);
  if (!value) return false;
  const d = readBans();
  const ips = new Set(d.ips.map(normIp).filter(Boolean));
  if (ips.has(value)) return false;
  ips.add(value); d.ips = [...ips].sort(); writeBans(d); return true;
}
function kickBannedIp(ip) {
  const wanted = normIp(ip); if (!wanted) return;
  for (const [port, sourceIp] of peer_ips) {
    if (normIp(sourceIp) === wanted) {
      const sock = peers.get(port); if (sock) sock.end();
    }
  }
}
const shadowAttempts = new Map();   // name/UID + real IP -> rejected multiplayer attempts; second attempt promotes known IP
function shadowRejected(key, name, remote, ip, reason) {
  const sourceIp = normIp(ip);
  const attemptKey = normName(key) + '|' + sourceIp;
  const attempt = (shadowAttempts.get(attemptKey) || 0) + 1;
  shadowAttempts.set(attemptKey, attempt);
  console.log(`[shadow-map] name=${name || key} remote=${remote || ''} ip=${sourceIp || 'unknown'} attempt=${attempt} reason=${reason} ipBanned=${ipBanned(sourceIp)}`);
  if (attempt > 1 && sourceIp) {
    const added = addIpBan(sourceIp);
    console.log(`[ban] permaban ip name=${name || key} ip=${sourceIp} added=${added} trigger=shadow-rejoin`);
    kickBannedIp(sourceIp);
  }
}
function remotePort(remote) { const m = /:(\d+)\s*$/.exec(String(remote || '')); return m ? +m[1] : 0; }
function execLua(code) {
  if (!game || !code) return;
  const n = game.lengthBytesUTF8(code) + 1, p = game._malloc(n);
  game.stringToUTF8(code, p, n);
  try { game._rbx_exec_script(p); } finally { game._free(p); }
}
function syncBannedNames() {
  if (!game) return;
  const bans = readBans();
  const table = bans.names.map(normName).filter(Boolean).map((n) => `[${luaStr(n)}]=true`).join(',');
  const shadow = bans.shadow_names.map(normName).filter(Boolean).map((n) => `[${luaStr(n)}]=true`).join(',');
  execLua('_G.rcBannedNames={' + table + '} _G.rcShadowNames={' + shadow + '}');
}

const LUA_BAN = `
local function rcRemoteForPlayer(p)
  local n = string.lower(tostring(p.Name))
  for _,r in ipairs(game:GetService('NetworkServer'):GetChildren()) do
    local ok,x = pcall(function() return r:GetPlayer() end)
    if ok and x then
      if x == p or string.lower(tostring(x.Name)) == n then return tostring(r.Name) end
    end
  end
  return ''
end
local function rcCloseReplicator(p)
  local remote = rcRemoteForPlayer(p)
  local n = string.lower(tostring(p.Name))
  for _,r in ipairs(game:GetService('NetworkServer'):GetChildren()) do
    local ok,x = pcall(function() return r:GetPlayer() end)
    if ok and x then
      if x == p or string.lower(tostring(x.Name)) == n then pcall(function() r:CloseConnection() end) break end
    end
  end
  return remote
end
local function rcDetach(p)
  pcall(function() p.Character = nil end)
  pcall(function() p.Parent = nil end)
  pcall(function() p:Destroy() end)
end
-- The relay closes as soon as a browser leaves, while RakNet normally waits
-- for its timeout. Replicator names are the relay address and source port.
_G.rcRelayLeft = function(port)
  for _,r in ipairs(game:GetService('NetworkServer'):GetChildren()) do
    local remotePort = string.match(tostring(r.Name), ':(%d+)$')
    if remotePort and tonumber(remotePort) == port then
      local ok,p = pcall(function() return r:GetPlayer() end)
      local character = ok and p and p.Character
      pcall(function() r:CloseConnection() end)
      if ok and p then
        rcDetach(p)
        if character then pcall(function() character:Destroy() end) end
      end
      break
    end
  end
end
local function rcKick(p, reason)
  local remote = rcCloseReplicator(p)
  print('[rcban-player] name=' .. tostring(p.Name) .. ' remote=' .. remote .. ' reason=' .. tostring(reason))
  rcDetach(p)
end
local function rcShadow(p, reason)
  local remote = rcCloseReplicator(p)
  print('[rcshadow-player] name=' .. tostring(p.Name) .. ' remote=' .. remote .. ' reason=' .. tostring(reason))
  rcDetach(p)
end
local function rcScanBannedPlayers()
  for _,p in ipairs(game:GetService('Players'):GetChildren()) do
    local n = string.lower(tostring(p.Name))
    if _G.rcBannedNames and _G.rcBannedNames[n] then rcKick(p, 'name-scan')
    elseif _G.rcShadowNames and _G.rcShadowNames[n] then rcShadow(p, 'name-scan') end
  end
end
_G.rcScanBannedPlayers = rcScanBannedPlayers
game:GetService('Players').ChildAdded:connect(function(p)
  local n = string.lower(tostring(p.Name))
  if _G.rcBannedNames and _G.rcBannedNames[n] then rcKick(p, 'name-added')
  elseif _G.rcShadowNames and _G.rcShadowNames[n] then rcShadow(p, 'name-added') end
end)
`;
function sendFrame(sock, payload, opcode = 2) {
  const n = payload.length;
  const head = n < 126 ? Buffer.from([0x80 | opcode, n])
    : n < 65536 ? Buffer.from([0x80 | opcode, 126, n >> 8, n & 255])
    : (() => { const b = Buffer.alloc(10); b[0] = 0x80 | opcode; b[1] = 127; b.writeBigUInt64BE(BigInt(n), 2); return b; })();
  return sock.write(Buffer.concat([head, payload]));   // false = kernel/JS buffer full (backpressure)
}
const STAT = {}, STATB = {};
// Remote diagnosis (GET /players .diag): per-peer time since its last datagram, server tick lag, RakNet connection losses.
const peerRx = new Map();   // port -> Date.now() of the last datagram from it
const diag = { tickLagMs: 0, maxTickLagMs: 0, maxTickLagT: 0, maxTickLagAt: '', lost: [] };   // lost: last 20 'Lost connection' events
setInterval(() => { if (process.env.MP_STAT) console.log('[stat] ' + JSON.stringify(STAT) + ' ' + JSON.stringify(STATB)); }, 5000);
function route(fromPort, msg) {
  peerRx.set(fromPort, Date.now());
  if (msg.length < 2) return;
  const dstPort = msg[0] | (msg[1] << 8);
  const dst = peers.get(dstPort);
  if (!dst) return;   // like UDP: datagrams to nobody are dropped
  const out = Buffer.from(msg);
  if (RELAY_ONLY && dstPort === GAME_PORT) noteMessageNumber(fromPort, msg.subarray(2));
  if (process.env.MP_STAT === '2') console.log('[fr] ' + (Date.now() % 100000) + ' ' + fromPort + '>' + dstPort + ' ' + msg.length + ' b2=' + msg[2]);
  const k = fromPort + '>' + dstPort; STAT[k] = (STAT[k] || 0) + 1; STATB[k] = (STATB[k] || 0) + msg.length;
  out[0] = fromPort & 255; out[1] = fromPort >> 8;
  sendFrame(dst, out);   // 2008 relay: immediate, FIFO by arrival
}
// Relay-only (browser-hosted game): no engine here to run rcRelayLeft, and the host's RakNet would wait out its 60 s ack
// timeout. So say goodbye for the departed tab: one unreliable ID_DISCONNECTION_NOTIFICATION datagram from its port.
// RakNet 3.0 datagram, MSB-first bits: hasAcks(1) hasTime(1) time(32) | messageNumber(32 LE) reliability(3) split(1)
// length(compressed u16) | aligned data. The host discards old message numbers, so lastMsg follows the tab's own.
const lastMsg = new Map();   // RakNet port -> last message number it sent the host
function noteMessageNumber(port, p) {   // only ack-free data datagrams (frequent): the number sits at bit 34
  if (p.length < 9 || (p[0] & 0xC0) !== 0x40) return;
  let n = 0;
  for (let i = 3; i >= 0; i--) n = n * 256 + (((p[4 + i] << 2) | (p[5 + i] >> 6)) & 255);
  lastMsg.set(port, n);
}
function disconnectDatagram(n) {
  const le = Buffer.alloc(4); le.writeUInt32LE(n >>> 0);
  const bits = ('01' + '0'.repeat(32) + [...le].map((b) => b.toString(2).padStart(8, '0')).join('') +
    '000' + '0' + '11' + '1000').padEnd(80, '0') + '00010010';   // UNRELIABLE, unsplit, 8 bits: ID 18
  return Buffer.from(bits.match(/.{8}/g).map((b) => parseInt(b, 2)));
}
function diagSnapshot() {
  const now = Date.now();
  return { tickLagMs: diag.tickLagMs, maxTickLagMs: diag.maxTickLagMs, maxTickLagAt: diag.maxTickLagAt, lost: diag.lost,
    peers: [...peers.keys()].map((port) => ({ port, rxAgoMs: peerRx.has(port) ? now - peerRx.get(port) : null })) };
}
// GET /players: the place this server runs and its connected players (games browser "N playing"); the server's own peer is not a player.
const server = http.createServer((req, res) => {
  const u = new URL(req.url, 'http://x');
  if (u.pathname === '/players') {
    res.writeHead(200, { 'content-type': 'application/json', 'access-control-allow-origin': '*' });
    return res.end(JSON.stringify({ place: MAP, file: PLACE_FILE, players: RELAY_ONLY ? peers.size - (peers.has(GAME_PORT) ? 1 : 0) : Math.max(0, peers.size - 1), physmodes: [...new Set([...peer_physmodes].filter(([p]) => p !== GAME_PORT).map(([, m]) => m))].sort(), physics: ownerPhysics, networking: 0, owner: ownerPort, diag: diagSnapshot() }));   // file: the games.json path ('' for a built-in map), matched exactly by the games browser; physmodes: distinct client modes; physics/owner: set by the first player to join (Settings > Physics); networking: always 0 (deployed pages still read it)
  }
  // GET /save?key=: the place as DataModel::save writes it (Team Create save/autosave; serve.py proxies it).
  if (u.pathname === '/save' && KEY && keyOk(u.searchParams.get('key'))) {
    const xml = game ? game.UTF8ToString(game._rbx_save_place()) : '';
    if (xml && MODE === 'edit') tcEvent('saved', 'Place saved (' + Math.round(xml.length / 1024) + ' KB)');
    res.writeHead(xml ? 200 : 503, { 'content-type': 'application/xml' });
    return res.end(xml);
  }
  // POST /tc?key= (Team Create): the 2008 server refuses a client-created Script/LocalScript (Server::ClientProxy::replicates
  // "Replication illegal instance"), every Message/Hint and their Text writes; the editor's page asks for them here and the
  // server makes them, so they replicate to every editor. Body (text/plain JSON, so no CORS preflight):
  // {op:'insert', cls, path, source?} | {op:'text', path, value}; path = [[name, n], ...] from the DataModel (n-th child of that name).
  // Also the session feed: {op:'chat', name, text} posts to it; GET /tc?key=&since=N returns [{n, kind, text, name}] after N
  // (kinds: chat, saved, refused - the server's own refusal lines).
  if (u.pathname === '/tc' && req.method === 'GET' && MODE === 'edit' && KEY && keyOk(u.searchParams.get('key'))) {
    const since = +u.searchParams.get('since') || 0;
    res.writeHead(200, { 'content-type': 'application/json', 'access-control-allow-origin': '*' });
    return res.end(JSON.stringify({ n: tcN, events: tcLog.filter((e) => e.n > since) }));
  }
  if (u.pathname === '/tc' && req.method === 'POST' && MODE === 'edit' && KEY && keyOk(u.searchParams.get('key'))) {
    let body = '';
    req.on('data', (c) => { body += c; if (body.length > 1 << 20) req.destroy(); });
    req.on('end', () => {
      let pq; try { pq = JSON.parse(body); } catch (e) {}
      if (pq && pq.op === 'presence') {   // heartbeat + reply: every live editor's presence (never touches the place)
        res.writeHead(200, { 'content-type': 'application/json', 'access-control-allow-origin': '*' });
        return res.end(JSON.stringify({ ok: true, editors: tcPresence(pq) }));
      }
      const r = tcEdit(body);
      res.writeHead(r === true ? 200 : 400, { 'content-type': 'application/json', 'access-control-allow-origin': '*' });
      res.end(JSON.stringify(r === true ? { ok: true } : { error: r }));
    });
    return;
  }
  res.writeHead(200, { 'content-type': 'text/plain' }); res.end('mp relay\n');
});
// Lua string literal of any text: printable ASCII kept, every other byte (and the quote and backslash) as \ddd, so client text cannot escape it.
const luaStr = (s) => '"' + [...Buffer.from(String(s), 'utf8')].map((b) => b >= 32 && b < 127 && b !== 34 && b !== 92 ? String.fromCharCode(b) : '\\' + b).join('') + '"';
const tcLog = []; let tcN = 0;   // ponytail: in-memory feed, last 200 events; lost with the process (like the session)
function tcEvent(kind, text, name) { tcLog.push({ n: ++tcN, kind, text: String(text).slice(0, 500), name: name ? String(name).slice(0, 20) : '' }); if (tcLog.length > 200) tcLog.shift(); }
// the server's own refusal lines (Server::ClientProxy "Replication illegal instance", verb permission errors) go to the feed
const tcRefused = (t) => { if (MODE === 'edit' && /illegal|Insufficinet permissions|not allowed|refus/i.test(t)) tcEvent('refused', t.replace(/^\[Output\]\s*(WARNING|ERROR|INFO)?\s*/, '')); };
// Team Create presence (camera + selection of each editor): in memory only, keyed by the page's random id, expires after 6 s
// without a heartbeat, so a reloaded page's old connection disappears. {op:'presence', id, name, cam:[12], sel:[[15]...]} or {op:'presence', id, leave:true}.
// Each editor gets a palette index (ci) on first sight; it keeps it while it stays. ponytail: mods/team-create palette order.
const tcPres = new Map(), tcGone = new Map();   // tcGone: ids that sent leave; a heartbeat still in flight must not bring them back
const num = (a, n) => Array.isArray(a) && a.length === n && a.every((v) => typeof v === 'number' && isFinite(v));
function tcPresence(q) {
  const now = Date.now();
  for (const [k, v] of tcPres) if (now - v.t > 6000) tcPres.delete(k);
  if (typeof q.id === 'string' && /^[a-z0-9]{4,16}$/.test(q.id)) {
    for (const [k, t] of tcGone) if (now - t > 30000) tcGone.delete(k);
    if (q.leave) { tcPres.delete(q.id); tcGone.set(q.id, now); }
    else if (!tcGone.has(q.id)) {
      let e = tcPres.get(q.id);
      if (!e) { const used = new Set([...tcPres.values()].map((x) => x.ci)); let ci = 0; while (used.has(ci) && ci < 64) ci++; tcPres.set(q.id, e = { id: q.id, ci }); }
      e.t = now; e.name = String(q.name || 'Editor').slice(0, 20);
      e.cam = num(q.cam, 12) ? q.cam : null;
      e.sel = Array.isArray(q.sel) ? q.sel.filter((s) => num(s, 15)).slice(0, 40) : [];
    }
  }
  return [...tcPres.values()].map(({ id, ci, name, cam, sel }) => ({ id, ci, name, cam, sel }));
}
let tcResult = null;   // set from the '[tc] ...' Output line the edit script prints (rbx_exec_script runs it synchronously)
function tcEdit(body) {
  let q; try { q = JSON.parse(body); } catch (e) { return 'bad json'; }
  if (q && q.op === 'chat') { if (typeof q.text !== 'string' || !q.text.trim()) return 'empty'; tcEvent('chat', q.text.trim(), q.name || 'Editor'); return true; }
  if (!game || !q || !Array.isArray(q.path) || q.path.length > 64 || !q.path.every((s) => Array.isArray(s) && typeof s[0] === 'string' && s[1] >= 1)) return 'bad path';
  if (q.op === 'insert' ? !/^(Script|LocalScript|Message|Hint)$/.test(q.cls) : q.op !== 'text') return 'bad op';
  const isScript = /Script$/.test(q.cls), src = luaStr(typeof q.source === 'string' ? q.source : '');
  const find = 'local o = game for _, s in ipairs({' + q.path.map((s) => `{${luaStr(s[0])}, ${Math.floor(s[1])}}`).join(', ') + '}) do local n, f = 0, nil ' +
    'for _, c in ipairs(o:GetChildren()) do if c.Name == s[1] then n = n + 1 if n == s[2] then f = c break end end end if not f then error("no such instance: " .. s[1]) end o = f end\n';
  const act = q.op === 'text' ? `if o.className ~= 'Message' and o.className ~= 'Hint' then error('not a Message') end o.Text = ${luaStr(String(q.value || ''))}\n`
    : `local x = Instance.new(${luaStr(q.cls)})\n` + (isScript ? `x.Source = ${src}\n` : '') + 'x.Parent = o\n';
  tcResult = null;
  const code = `local ok, e = pcall(function()\n${find}${act}end) print('[tc] ' .. (ok and 'ok' or tostring(e)))`;
  const n = game.lengthBytesUTF8(code) + 1, p = game._malloc(n); game.stringToUTF8(code, p, n);
  try { game._rbx_exec_script(p); } finally { game._free(p); }
  return tcResult === 'ok' ? true : tcResult || 'no result';
}
// Badges: the server Lua (script_compat.js serverLua) prints '[rcbadge] <nonce> <peer port> <badge id>' when a place
// script calls AwardBadge. The port names the relay uid (the Lua userId is client-chosen); only badge ids cached for this
// place (gameinfo.py) count. Appended to <data>/badge-awards.jsonl, which serve.py GET /badges reads.
const BADGE_NONCE = crypto.randomBytes(16).toString('hex');
const DATA = process.env.BANLAND_DATA || path.resolve(__dirname, '../../../work/wasm-client');
const peer_uids = new Map();   // RakNet port -> relay uid
const awarded = new Set();
function recordBadge(port, badge) {
  const uid = peer_uids.get(port);
  if (!uid || port === GAME_PORT || !PLACE_FILE || awarded.has(uid + ':' + badge)) return;
  try {
    const g = JSON.parse(fs.readFileSync(path.join(DATA, 'gameinfo', 'gameinfo.json'), 'utf8'))[PLACE_FILE];
    if (!g || !g.badges.some((b) => String(b.id) === badge)) return;
    fs.appendFileSync(path.join(DATA, 'badge-awards.jsonl'), JSON.stringify({ uid, game: PLACE_FILE, badge: Number(badge), t: Date.now() }) + '\n');
    awarded.add(uid + ':' + badge);
    console.log(`[badge] awarded ${badge} to port ${port}`);
  } catch (e) { console.log('[badge] not recorded:', e.message); }
}
const peer_physmodes = new Map();  // port -> client physics mode: 0 = 2008 kernel, 1 = 2016 PGS, 2 = Jolt
// The FIRST player to join owns this server's physics mode (the
// Settings choice they connected with). Later joiners are told the owner
// mode via /players and adopt it; the owner selection is sticky for the
// server session even if that player leaves.
let ownerPort = null, ownerPhysics = 0;
server.on('upgrade', (req, sock) => {
  const url = new URL(req.url, 'http://x');
  const port = +url.searchParams.get('port');
  const sourceIp = requestIp(req, sock);
  const sourceUid = normUid(url.searchParams.get('uid') || '');
  const physmodeRaw = +url.searchParams.get('physmode');
  const physmode = physmodeRaw >= 1 && physmodeRaw <= 3 ? physmodeRaw : 0;
  const remote = String(sock.remoteAddress || '') + ':' + port;
  if (url.pathname === '/surf') {   // shared browser screen (surf.cjs): only for someone connected to this server
    if (RELAY_ONLY || ipBanned(sourceIp) || !keyOk(url.searchParams.get('key')) || ![...peer_ips.values()].includes(sourceIp)) { sock.destroy(); return; }
    Surf.upgrade(req, sock, PLACE_FILE); return;
  }
  if (url.pathname !== '/mp' || !(port > 0 && port < 65536) || peers.has(port) || !keyOk(url.searchParams.get('key')) ||
      ipBanned(sourceIp) || uidBanned(sourceUid) ||
      (RELAY_ONLY && port === GAME_PORT && !tokenOk(url.searchParams.get('host'), HOST_TOKEN))) { sock.destroy(); return; }
  if (shadowUidBanned(sourceUid)) {
    shadowRejected('uid:' + sourceUid, '', remote, sourceIp, 'shadow-uid');
    sock.destroy(); return;
  }
  const accept = crypto.createHash('sha1').update(req.headers['sec-websocket-key'] + '258EAFA5-E914-47DA-95CA-C5AB0DC85B11').digest('base64');
  sock.write('HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: ' + accept + '\r\n\r\n');
  sock.setNoDelay(true);
  peers.set(port, sock);
  peer_uids.set(port, sourceUid);
  peer_ips.set(port, sourceIp);
  peer_physmodes.set(port, physmode);
  if (port !== GAME_PORT && ownerPort === null) {
    ownerPort = port; ownerPhysics = physmode;
    console.log(`[relay] physics owned by first player port ${port}: physics=${physmode}`);
  }
  sock.alive = true;   // heartbeat: any traffic or a pong keeps the peer; see the interval below
  console.log(`[relay] +socket port ${port} ip=${sourceIp || 'unknown'} (${peers.size} open, physmode ${physmode})`);
  let buf = Buffer.alloc(0);
  sock.on('data', (chunk) => {
    sock.alive = true;
    buf = Buffer.concat([buf, chunk]);
    for (;;) {
      if (buf.length < 2) return;
      const opcode = buf[0] & 15, masked = buf[1] & 128;
      let len = buf[1] & 127, off = 2;
      if (len === 126) { if (buf.length < 4) return; len = buf.readUInt16BE(2); off = 4; }
      else if (len === 127) { if (buf.length < 10) return; len = Number(buf.readBigUInt64BE(2)); off = 10; }
      const maskOff = off; if (masked) off += 4;
      if (buf.length < off + len) return;
      const data = Buffer.from(buf.subarray(off, off + len));
      if (masked) for (let i = 0; i < len; i++) data[i] ^= buf[maskOff + (i & 3)];
      buf = buf.subarray(off + len);
      if (opcode === 2) route(port, data);
      else if (opcode === 8) { sendFrame(sock, Buffer.alloc(0), 8); sock.end(); }
      else if (opcode === 9) sendFrame(sock, data, 10);
      else if (opcode === 10) sock.alive = true;
    }
  });
  const drop = () => {
    if (peers.get(port) !== sock) return;
    peers.delete(port); peer_uids.delete(port); peer_ips.delete(port); peerRx.delete(port); peer_physmodes.delete(port); console.log(`[relay] -socket port ${port}`);
    if (RELAY_ONLY && port === GAME_PORT) { console.log('[relay] host left'); process.exit(3); }
    const host = peers.get(GAME_PORT), mn = lastMsg.get(port); lastMsg.delete(port);
    // +4096: skip past numbers it sent in ack-carrying datagrams since (a gap only costs the host that many queue slots)
    if (RELAY_ONLY && host && mn !== undefined) sendFrame(host, Buffer.concat([Buffer.from([port & 255, port >> 8]), disconnectDatagram(mn + 4096)]));
    if (!RELAY_ONLY && port !== GAME_PORT) setImmediate(() => {
      // Avoid disconnecting a new connection if this port was already reused.
      if (!peers.has(port) && game) execLua(`if _G.rcRelayLeft then _G.rcRelayLeft(${port}) end`);
    });
  };
  sock.on('close', drop); sock.on('error', drop);
});

// Heartbeat: a tab or network drop that never sends FIN leaves its socket in `peers` forever, and
// /players (peers.size - 1) then reports players who are not there. Ping every 20 s; browsers
// answer with a pong at the protocol level. The server's own peer is local and never stale.
setInterval(() => {
  for (const [port, sock] of peers) {
    if (port === GAME_PORT) continue;
    if (!sock.alive) { console.log(`[relay] heartbeat timeout port ${port}`); sock.destroy(); continue; }
    sock.alive = false;
    sendFrame(sock, Buffer.alloc(0), 9);
  }
}, 20000);

// ---- headless game server
const Surf = { upgrade: (req, sock) => sock.destroy(), serverLua: () => '' }  /* shared browser screen not released */;
const RCCompat = require('./script_compat.js');   // the browser page's script compat (prelude, rewrites, class remaps)
// The engine fetches content it does not hold (Script.LinkedSource scripts/N.lua, place asset ids) with a synchronous
// XMLHttpRequest (rbx_fetch_asset, BrowserPlatformCompat.cpp). Node has none, so every linked tool script ran empty on
// the server: Tool.Activated fired with nothing connected. Serve the same relative URLs from the build directory.
if (typeof XMLHttpRequest === 'undefined') globalThis.XMLHttpRequest = class {
  open(method, url) { this.url = String(url); }
  overrideMimeType() {}
  send() {
    this.status = 404; this.responseText = '';
    try {
      let file;
      if (/^(scripts|assets)\/[\w.-]+$/.test(this.url)) file = path.join(BUILD, this.url);
      else if (/^rbxasset\/\d+$/.test(this.url)) file = path.resolve(__dirname, '../../../work/wasm-client/asset-cache', this.url.slice(9));
      else if (this.url.startsWith('novetus-shared/')) {
        const rel = this.url.slice('novetus-shared/'.length).split('/').map(decodeURIComponent);
        if (rel.some(s => !s || s === '.' || s === '..' || /[\\/:\0]/.test(s))) return;
        const leaf = rel[rel.length - 1];
        if (!/\.(png|jpe?g|bmp|gif|dds|tga|mesh|wav|mp3|ogg|rbxm|rbxmx|lua|xml)$/i.test(leaf) && !/^\d+$/.test(leaf)) return;
        const root = fs.realpathSync(path.join(process.env.PLACE_ASSET_ROOT || 'C:/Users/<you>/OneDrive/Documents/roblox junk', 'novetus-windows-beta/data/shareddata'));
        file = fs.realpathSync(path.join(root, ...rel));
        const inside = path.relative(root, file);
        if (!inside || inside === '..' || inside.startsWith('..' + path.sep) || path.isAbsolute(inside)) return;
      } else return;
      let t = fs.readFileSync(file).toString('latin1');
      if (/^(?:scripts\/\d+|novetus-shared\/.*)\.lua$/i.test(this.url) && !t.startsWith(RCCompat.SCRIPT_PRELUDE)) t = RCCompat.compatLua(t);   // same source compat as index.html
      this.responseText = t; this.status = 200;
    } catch (e) {}
  }
};
// '[rcbc] <spec>' from serverLua: write the BodyColors item Player.CharacterAppearance names before LoadCharacter reads it.
function bodyColorsFile(mod, spec) {
  mod.FS.mkdirTree('/shareddata/charcustom/bodycolors');
  mod.FS.writeFile(`/shareddata/charcustom/bodycolors/${spec}.rbxm`, RCCompat.bodyColorsRbxm(spec));
}
async function startGame() {
  const createRoConstruct2008 = require(path.join(BUILD, 'roconstruct2008.js'));
  const mod = await createRoConstruct2008({
    rbxMpUrl: `ws://127.0.0.1:${HTTP_PORT}/mp` + (KEY ? '?key=' + KEY : ''),
    locateFile: (f) => path.join(BUILD, f),
    print: (t) => {
      const rkBan = /\[rcban-player\] name=(.*?) remote=(.*?) reason=(.*?)$/.exec(t);
      if (rkBan) {
        const name = rkBan[1], remote = rkBan[2], port = remotePort(remote), ip = peer_ips.get(port) || '';
        console.log(`[ban-map] name=${name} remote=${remote} ip=${ip || 'unknown'} ipBanned=${ipBanned(ip)}`);
        if (nameBanned(name) && ip) {
          const added = addIpBan(ip);
          console.log(`[ban] permaban ip name=${name} ip=${ip} added=${added}`);
          kickBannedIp(ip);
        }
      }
      const rkShadow = /\[rcshadow-player\] name=(.*?) remote=(.*?) reason=(.*?)$/.exec(t);
      if (rkShadow) {
        const name = rkShadow[1], remote = rkShadow[2], port = remotePort(remote), ip = peer_ips.get(port) || '';
        shadowRejected('name:' + name, name, remote, ip, rkShadow[3]);
      }
      const lost = /Lost connection to [\d.]+:(\d+)/.exec(t);
      if (lost) {   // RakNet gave up on this peer while its relay socket is still open: close it, or the page waits on "Desync" forever
        const port = +lost[1], sock = peers.get(port);
        diag.lost.push({ at: new Date().toISOString(), port, rxAgoMs: peerRx.has(port) ? Date.now() - peerRx.get(port) : null, tickLagMs: diag.tickLagMs });
        if (diag.lost.length > 20) diag.lost.shift();
        if (sock && port !== GAME_PORT) setImmediate(() => sock.end());
      }
      const m = /\[tc\] (.*)$/.exec(t); if (m) tcResult = m[1];
      const bg = RCCompat.BADGE_RE.exec(t);
      if (bg && bg[1] === BADGE_NONCE) { recordBadge(+bg[2], bg[3]); return; }   // not logged: the line carries the nonce
      const bc = RCCompat.BODYCOLORS_RE.exec(t); if (bc) try { bodyColorsFile(mod, bc[1]); } catch (e) {}
      tcRefused(t);
      console.log(new Date().toISOString().slice(11, 23), '[game]', t);
    },
    printErr: (t) => { tcRefused(t); console.log(new Date().toISOString().slice(11, 23), '[game]', t); },
  });
  const str = (s) => { const n = mod.lengthBytesUTF8(s) + 1, p = mod._malloc(n); mod.stringToUTF8(s, p, n); return p; };
  if (!mod._rbx_init_headless()) throw new Error('init: ' + mod.UTF8ToString(mod._rbx_get_last_error()));
  // Player.CharacterAppearance names rbxasset://../../../shareddata/charcustom/<kind>/<item>.rbxm files, which the page writes
  // from avatar/charcustom before it spawns. The server's LoadCharacter (loadCharacterAppearance 00495380) parses them too, so
  // every item file (~4 MB) goes into its /shareddata/charcustom; meshes and textures are only drawn by the clients.
  const avDir = path.join(BUILD, 'avatar', 'charcustom');
  const avLoad = (rel) => { for (const e of fs.readdirSync(path.join(avDir, rel), { withFileTypes: true })) {
    const r = rel + '/' + e.name;
    if (e.isDirectory()) avLoad(r);
    else if (e.name.endsWith('.rbxm')) { mod.FS.mkdirTree('/shareddata/charcustom' + rel); mod.FS.writeFile('/shareddata/charcustom' + r, fs.readFileSync(path.join(avDir, r))); }
  } };
  try { avLoad(''); } catch (e) { console.log('[game] no avatar items:', e.message); }
  const maps =JSON.parse(fs.readFileSync(path.join(BUILD, 'maps.json'), 'utf8'));
  const entry = (Array.isArray(maps) ? maps : maps.maps || []).find((m) => m.id === MAP || m.name === MAP || (m.file || '').includes(MAP));
  const file = /.rbxl$/.test(MAP) ? path.join(BUILD, MAP) : path.join(BUILD, 'maps', entry ? path.basename(entry.file || entry.url) : MAP + '.rbxl');   // --map games/<year>/<file>.rbxl serves a games-library place
  const rawXml = fs.readFileSync(file);
  // as loadMapUrl; Team Create (--mode edit) keeps script sources as authored, since its document is saved back to the upload
  const cdata = RCCompat.cdataToText(new Uint8Array(rawXml));
  let xml = Buffer.from(MODE === 'edit' ? cdata : RCCompat.compatScripts(cdata));
  if (xml[0] === 0xEF && xml[1] === 0xBB && xml[2] === 0xBF) xml = xml.subarray(3);   // 2008 parser rejects a BOM
  const p = mod._malloc(xml.length + 1); mod.HEAPU8.set(xml, p); mod.HEAPU8[p + xml.length] = 0;
  if (!mod._rbx_load_rbxl(p, xml.length)) throw new Error('load: ' + mod.UTF8ToString(mod._rbx_get_last_error()));
  mod._free(p);
  const rel = path.relative(BUILD, file).split(path.sep).join('/');
  if (rel.startsWith('games/')) PLACE_FILE = rel;
  console.log(`[game] loaded ${path.basename(file)}`);
  // Compat (as index.html): a place saved with no joint items has its loose parts anchored, or it collapses and
  // every loose brick streams to all players.
  const jointless = MODE !== 'edit' && RCCompat.MODERN_JOINT_RE.test(xml.toString('utf8')) && !RCCompat.JOINT_RE.test(xml.toString('utf8'));
  // The 2008 game-server script: start NetworkServer, give every joining Player a character, run the world.
  // The 2008 game-server script (script_compat.js serverLua, the same Lua a browser host runs in host_worker.js).
  // --debug-pos: the server's copy of each player's character, twice a second, in the same
  // '[pos] ...' format as the client's ?debugpos=1, so the two logs can be compared line by line.
  const POS_PROBE = `settings().Network.PrintPhysicsErrors = true delay(1, function() while true do
    local line = ''
    for _, p in ipairs(game:GetService('Players'):GetChildren()) do
      local c = p.Character
      local t = c and c:FindFirstChild('Torso')
      if t then line = line .. p.Name .. '=' .. string.format('%.2f,%.2f,%.2f', t.Position.x, t.Position.y, t.Position.z) .. ' ' end
    end
    if line ~= '' then print('[pos] server', (time and time() or 0), line) end
    wait(0.5)
  end end)`;
  mod._rbx_exec_script(str(RCCompat.serverLua(GAME_PORT, MODE === 'edit', jointless, BADGE_NONCE) + Surf.serverLua(PLACE_FILE) +
    (process.env.MP_LUA || '') + (DEBUG_POS ? POS_PROBE : '')));   // MP_LUA: extra server Lua for diagnostics, e.g. settings().Network.PrintProperties = true
  game = mod;
  execLua(LUA_BAN); syncBannedNames();
  setInterval(() => {
    syncBannedNames();
    execLua('if _G.rcScanBannedPlayers then _G.rcScanBannedPlayers() end');
    for (const ip of peer_ips.values()) if (ipBanned(ip)) kickBannedIp(ip);
  }, 1000);
  let last = Date.now();
  let catchingUp = false;
  // Fixed 1/30 s steps, as index.html. Network pumps only inside rbx_step: an extra rbx_mp_pump
  // between steps crashed the server when a client left (Replicator::closeReplicationItem,
  // invalid funcref).
  // After a stall the queued datagrams must first be delivered by the relay, which lives in this
  // same event loop. A synchronous catch-up burst blocked that delivery, so recovery depended on
  // luck (the stalled-server regression measured 14-42 studs). Step in short bursts and yield
  // with setImmediate between them so the relay forwards the backlog while the game catches up.
  let firstTurn = true;
  const stepBacklog = () => {
    // First turn after a stall: only yield, so the relay (same event loop) forwards the
    // datagrams that queued during the freeze before we start processing them.
    if (firstTurn) { firstTurn = false; setImmediate(stepBacklog); return; }
    let i = 0;
    while (i < 10 && Date.now() - last >= 33) { mod._rbx_step(1 / 30); last += 1000 / 30; i++; }
    if (Date.now() - last >= 33) setImmediate(stepBacklog);
    else catchingUp = false;
  };
  setInterval(() => {
    const now = Date.now();
    diag.tickLagMs = now - last;
    if (diag.tickLagMs > diag.maxTickLagMs || now - diag.maxTickLagT > 60000) { diag.maxTickLagMs = diag.tickLagMs; diag.maxTickLagT = now; diag.maxTickLagAt = new Date(now).toISOString(); }
    if (!catchingUp && now - last >= 33) { catchingUp = true; firstTurn = true; stepBacklog(); }
    if (now - last > 2000) last = now;   // give up only on a truly huge backlog
  }, 10);
}

// --host 127.0.0.1 keeps the relay local; the default 0.0.0.0 lets LAN players (phones on the Wi-Fi) join.
const HOST = arg('host', '0.0.0.0');
server.listen(HTTP_PORT, HOST, () => {
  console.log(`[relay] ws://${HOST}:${HTTP_PORT}/mp  map=${MAP} game-port=${GAME_PORT}`);
  if (RELAY_ONLY) {
    console.log('[relay] relay-only: waiting for the host tab');
    setTimeout(() => { if (!peers.has(GAME_PORT)) { console.log('[relay] host never connected'); process.exit(3); } }, 90000);
  } else startGame().catch((e) => { console.error('[game] failed:', e && e.stack || e); process.exit(1); });
});
