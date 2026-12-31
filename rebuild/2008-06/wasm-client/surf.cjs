// Shared screen on a part: the server only keeps WHAT is on it (one allowlisted link, play position, who controls).
// Every player's own browser loads and plays it, so no page traffic or browser runs on this PC.
// Settings and allowlist: surf_config.json. Kill switch: "enabled": false there (read live) or env RC_SURF=0.
const fs = require('fs'), path = require('path'), crypto = require('crypto');
const CONFIG = process.env.RC_SURF_CONFIG || path.join(__dirname, 'surf_config.json');

let cfgCache, cfgAt = 0;
function config() {
  if (Date.now() - cfgAt < 1000) return cfgCache;
  cfgAt = Date.now();
  try { cfgCache = JSON.parse(fs.readFileSync(CONFIG, 'utf8')); } catch (e) { cfgCache = { enabled: false }; }
  if (process.env.RC_SURF === '0') cfgCache.enabled = false;
  return cfgCache;
}
const under = (host, site) => host === site || host.endsWith('.' + site);
// What a typed link becomes: a YouTube video id, an allowlisted https page, or null (refused). Other players' browsers
// load the result, so nothing is passed through as typed: YouTube is rebuilt from the id, pages are re-serialised.
function parseLink(text) {
  let u; try { u = new URL(String(text).trim().replace(/^(?![a-z][a-z0-9+.-]*:)/i, 'https://')); } catch (e) { return null; }
  if (u.protocol !== 'https:' || u.username || u.password || u.port) return null;
  const c = config(), sites = [...(c.sites || []), ...(c.more || [])], h = u.hostname.replace(/\.$/, '');
  if (!sites.some((s) => under(h, s))) return null;
  if (under(h, 'youtube.com') || under(h, 'youtu.be')) {
    const id = under(h, 'youtu.be') ? u.pathname.slice(1) : u.searchParams.get('v') || (/^\/(?:shorts|embed|live)\/([^/]+)/.exec(u.pathname) || [])[1];
    return /^[\w-]{11}$/.test(id || '') ? { video: id } : null;
  }
  // Banland is framed same-origin, so only its own game pages with no query or hash: ?mp= and friends would let a link
  // point every viewer's page at someone else's server, with script access to the real page around it.
  if (under(h, 'banland.dev')) return h === 'banland.dev' && !u.search && !u.hash && /^\/(?:(?:play|solo)\/(?:[\w()'!&,+-]|%[0-9A-F]{2})+)?$/i.test(u.pathname) ? { page: u.href } : null;
  for (const [site, path, embed] of EMBEDS) if (under(h, site)) { const m = path.exec(u.pathname); return m ? { page: embed(m) } : null; }
  return u.href.length <= 500 ? { page: u.href } : null;
}

// Sites that only allow their own player to be framed: the player address is rebuilt from the id in the link.
const EMBEDS = [
  ['tiktok.com', /^\/(?:@[\w.-]+\/video|player\/v1)\/(\d{5,25})\/?$/, (m) => `https://www.tiktok.com/player/v1/${m[1]}?autoplay=1`],
  ['vimeo.com', /^\/(?:video\/)?(\d{4,12})\/?$/, (m) => `https://player.vimeo.com/video/${m[1]}?autoplay=1&muted=1`],
  ['twitch.tv', /^\/(\w{3,25})\/?$/, (m) => `https://player.twitch.tv/?channel=${m[1]}&parent=banland.dev&muted=true`],
  ['open.spotify.com', /^\/(?:intl-[\w-]+\/)?(?:embed\/)?(track|album|playlist|episode|show)\/(\w{10,30})\/?$/, (m) => `https://open.spotify.com/embed/${m[1]}/${m[2]}`],
];

const IDLE_MS = 120000, TURN_MS = 600000;
const viewers = new Set();
let ctl = null, ctlSince = 0, ctlInput = 0, shown = {}, playing = false, time = 0, at = 0, ticker = null;

function frame(sock, data, opcode) {
  if (sock.destroyed || !sock.writable) return;
  const n = data.length, h = n < 126 ? Buffer.from([0x80 | opcode, n]) : Buffer.from([0x80 | opcode, 126, n >> 8, n & 255]);
  sock.write(Buffer.concat([h, data]));
}
const say = (v, o) => frame(v.sock, Buffer.from(JSON.stringify(o)), 1);
const state = (v) => say(v, { t: 'state', ctl: !ctl ? 'free' : ctl === v ? 'you' : 'other', ...shown, playing, time: playing ? time + (Date.now() - at) / 1000 : time });
const sendState = (except) => { for (const v of viewers) if (v !== except) state(v); };
function release() { if (ctl) { ctl = null; sendState(); } }
function input(v, m) {
  const now = Date.now();
  v.tokens = Math.min(20, v.tokens + (now - v.at) / 200); v.at = now;   // 5 messages/s, bursts of 20
  if (v.tokens < 1) return;
  v.tokens--;
  if (m.t === 'take') { if (!ctl) { ctl = v; ctlSince = ctlInput = now; sendState(); } else v.wants = now; return; }
  if (ctl !== v) return;
  if (m.t === 'release') return release();
  ctlInput = now;
  if (m.t === 'open') {
    const l = parseLink(m.url);
    if (!l) return say(v, { t: 'refused' });
    shown = l; playing = true; time = 0; at = now; sendState();
  } else if (m.t === 'play' && shown.video) {   // the controller's player: play/pause/position, or a video clicked inside it
    if (/^[\w-]{11}$/.test(m.video || '')) shown = { video: m.video };
    if (Number(m.dur) > 1 && Number(m.dur) < 86400) shown.loop = Number(m.dur);
    playing = !!m.playing; time = Math.max(0, Math.min(86400, Number(m.time) || 0)); at = now; sendState(v);
  }
}
function tick() {
  const now = Date.now();
  if (!config().enabled) { for (const v of viewers) v.sock.destroy(); return; }
  // the place's default video loops while nobody controls; players seek to what this says
  if (!ctl && shown.loop && playing && time + (now - at) / 1000 >= shown.loop) { time = 0; at = now; sendState(); }
  if (ctl && (now - ctlInput > IDLE_MS || (now - ctlSince > TURN_MS && [...viewers].some((v) => v !== ctl && v.wants > now - 10000)))) release();
}

const screenFor = (file) => (config().screens || {})[file] || config().screen;   // per-place position, else the default
function place(file) { const c = config(); return !!(c.enabled && (c.places || []).includes(file)); }
// Anchored screen part, created by the game server so it replicates to everyone (no place-file edit).
function serverLua(file) {
  if (!place(file)) return '';
  const s = screenFor(file);
  return ` do local p = Instance.new('Part') p.Name = 'BrowserScreen' p.formFactor = 'Symmetric' p.Anchored = true p.Locked = true p.BrickColor = BrickColor.new('Black') p.Size = Vector3.new(${Math.round(s.w)}, ${Math.ceil(s.h)}, 1) p.CFrame = CFrame.new(${s.x}, ${s.y}, ${s.z - 0.6}) p.Parent = game.Workspace end `;
}
function upgrade(req, sock, file) {
  if (!place(file) || viewers.size >= 32) return sock.destroy();
  const accept = crypto.createHash('sha1').update(req.headers['sec-websocket-key'] + '258EAFA5-E914-47DA-95CA-C5AB0DC85B11').digest('base64');
  sock.write('HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: ' + accept + '\r\n\r\n');
  const s = screenFor(file), start = !shown.video && !shown.page && s.start && parseLink(s.start);
  if (start) { shown = { ...start, loop: s.loop }; playing = true; time = 0; at = Date.now(); }   // starts when the first player arrives
  const v = { sock, wants: 0, tokens: 20, at: Date.now() };
  viewers.add(v);
  if (!ticker) ticker = setInterval(tick, 1000);
  say(v, { t: 'hello', screen: screenFor(file) });
  state(v);
  let buf = Buffer.alloc(0);
  sock.on('data', (chunk) => {
    buf = Buffer.concat([buf, chunk]);
    for (;;) {
      if (buf.length < 6) return;
      const opcode = buf[0] & 15; let len = buf[1] & 127, off = 2;
      if (!(buf[1] & 128) || len === 127) return sock.destroy();
      if (len === 126) { len = buf.readUInt16BE(2); off = 4; }
      if (len > 1024) return sock.destroy();
      if (buf.length < off + 4 + len) return;
      const data = Buffer.from(buf.subarray(off + 4, off + 4 + len));
      for (let i = 0; i < len; i++) data[i] ^= buf[off + (i & 3)];
      buf = buf.subarray(off + 4 + len);
      if (opcode === 8) return sock.destroy();
      if (opcode === 1) try { input(v, JSON.parse(data)); } catch (e) {}   // hostile JSON must never take the game server down
    }
  });
  const drop = () => { viewers.delete(v); if (ctl === v) release(); };
  sock.on('close', drop); sock.on('error', drop);
}
module.exports = { upgrade, serverLua, config, parseLink };
