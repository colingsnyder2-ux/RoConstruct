// node test_surf.cjs : which links the shared screen accepts, and the kill switch
const assert = require('assert');
const S = require('./surf.cjs');
(async () => {
  for (const u of ['https://www.youtube.com/watch?v=aqz-KE-bpKQ', 'youtu.be/aqz-KE-bpKQ', 'https://m.youtube.com/shorts/aqz-KE-bpKQ', 'https://youtube.com/live/aqz-KE-bpKQ?si=x'])
    assert.deepStrictEqual(S.parseLink(u), { video: 'aqz-KE-bpKQ' }, u);
  assert.deepStrictEqual(S.parseLink('en.wikipedia.org/wiki/Roblox'), { page: 'https://en.wikipedia.org/wiki/Roblox' });
  for (const u of ['', 'file:///C:/x', 'javascript:alert(1)', 'data:text/html,x', 'http://en.wikipedia.org/', 'https://example.com/', 'https://banland.dev/?mp=wss://evil.com/mp', 'https://banland.dev/play/x?game=1', 'https://banland.dev/#x', 'https://banland.dev/games/uploads/x.html', 'https://x.banland.dev/', 'https://www.tiktok.com/@a', 'https://vm.tiktok.com/abc/', 'https://vimeo.com/about', 'https://evilyoutube.com/watch?v=aqz-KE-bpKQ',
    'https://youtube.com.evil.com/watch?v=aqz-KE-bpKQ', 'https://127.0.0.1/', 'https://192.168.1.1/', 'https://user@en.wikipedia.org/', 'https://en.wikipedia.org:8443/', 'https://en.wikipedia.org@evil.com/',
    'https://www.youtube.com/watch?v="><script>', 'https://www.youtube.com/', 'https://en.wikipedia.org/' + 'a'.repeat(600)]) assert.strictEqual(S.parseLink(u), null, 'must refuse ' + u);
  for (const [u, page] of [['banland.dev', 'https://banland.dev/'], ['https://banland.dev/play/crossroads', 'https://banland.dev/play/crossroads'],
    ['https://www.tiktok.com/@scout2015/video/6718335390845095173?lang=en', 'https://www.tiktok.com/player/v1/6718335390845095173?autoplay=1'], ['vimeo.com/76979871', 'https://player.vimeo.com/video/76979871?autoplay=1&muted=1'],
    ['twitch.tv/twitch', 'https://player.twitch.tv/?channel=twitch&parent=banland.dev&muted=true'], ['https://open.spotify.com/track/4uLU6hMCjMI75M1A2tKUQC?si=1', 'https://open.spotify.com/embed/track/4uLU6hMCjMI75M1A2tKUQC']])
    assert.deepStrictEqual(S.parseLink(u), { page }, u);
  // hostile messages must not throw (they arrive on the game server's thread), and the kill switch drops live viewers
  const F = 'games/2011/Roblox_-_default_baseplate.rbxl', sock = new (require('events').EventEmitter)();
  Object.assign(sock, { writable: true, write() {}, destroy() { this.destroyed = true; } });
  S.upgrade({ headers: { 'sec-websocket-key': 'k' } }, sock, F);
  const send = (t) => { const d = Buffer.from(t); sock.emit('data', Buffer.concat([Buffer.from([0x81, 0x80 | d.length, 0, 0, 0, 0]), d])); };
  for (const t of ['{"t":"take"}', '{"t":"open","url":{"toString":1,"valueOf":1}}', '{"t":"open","url":"youtu.be/aqz-KE-bpKQ"}', '{"t":"play","time":{"valueOf":1,"toString":1}}', 'null', 'x']) send(t);
  assert(!sock.destroyed);
  process.env.RC_SURF = '0'; await new Promise((r) => setTimeout(r, 1100));
  assert(!S.config().enabled && S.serverLua('games/2011/Roblox_-_default_baseplate.rbxl') === '', 'kill switch');
  assert(sock.destroyed, 'kill switch drops viewers'); console.log('PASS'); process.exit(0);
})().catch((e) => { console.log(e.message); process.exit(1); });
