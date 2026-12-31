# py surf_page.py index.html : overlay for the shared browser screen (surf.cjs)
import json, sys
from pathlib import Path
p = sys.argv[1]; s = open(p, 'rb').read().decode('utf8'); nl = '\r\n' if '\r\n' in s else '\n'
cfg = json.loads(Path(__file__).resolve().with_name('surf_config.json').read_text('utf8'))
def rep(a, b):
    global s
    a = a.replace('\n', nl); b = b.replace('\n', nl); assert s.count(a) == 1, a; s = s.replace(a, b)
rep("""const av = /\\[rcav\\] (\\S+)/.exec(s);""", """const rs = /^(?:\\[Output\\] )?\\[rcsurf\\] (.*)/.exec(s); if (rs) return window.__surfCam && window.__surfCam(rs[1]); const av = /\\[rcav\\] (\\S+)/.exec(s);""")
rep("</body>", r"""<style>
  body { background: transparent !important; }   /* the video sits under the game view, which has a see-through hole where the screen is */
  #surf { position: fixed; left: 0; top: 0; width: 1024px; height: 576px; z-index: -1; transform-origin: 0 0; display: none; background: #000; color: #fff; font: 28px monospace; }
  #surf.front { z-index: 5; }
  #surf iframe { width: 100%; height: 100%; border: 0; display: block; }
  #surfNote { position: absolute; inset: 0; display: grid; place-content: center; text-align: center; padding: 40px; font-size: 76px; line-height: 1.3; }
  #surfNote[hidden] { display: none; }
  #surfBar { position: fixed; left: 50%; transform: translateX(-50%); bottom: calc(env(safe-area-inset-bottom, 0px) + 56px); z-index: 16; display: none; gap: 4px; align-items: center; padding: 4px; border-radius: 0; border: 1px solid rgba(255,255,255,.25); background: rgba(0,0,0,.65); color: #fff; font: 13px monospace; white-space: nowrap; max-width: 96vw; }
  #surfBar button { height: 28px; padding: 0 10px; border: 1px solid rgba(255,255,255,.25); border-radius: 0; background: rgba(255,255,255,.12); color: #fff; font: 13px monospace; cursor: pointer; }
  #surfBar button:hover { background: rgba(255,255,255,.24); }
  #surfBar span { padding: 0 6px; }
  #surfLink { height: 28px; width: min(230px, 40vw); border: 1px solid rgba(255,255,255,.25); border-radius: 0; background: rgba(0,0,0,.55); color: #fff; padding: 0 8px; font: 13px monospace; }
  #surfBar [hidden] { display: none; }
</style>
<div id="surf"><div id="surfNote"></div></div>
<div id="surfBar"><span id="surfWho"></span><button type="button" data-a="take">Control</button><input id="surfLink" type="url" placeholder="Paste a link" autocomplete="off" autocapitalize="off"><button type="button" data-a="open">Play</button><button type="button" data-a="front">Touch screen</button><button type="button" data-a="release">Release</button></div>
<script>
(() => {
  if (window.top !== window) return;   // Banland shown on a screen: no screen inside the screen
  const el = (id) => document.getElementById(id), box = el('surf'), note = el('surfNote'), bar = el('surfBar'), who = el('surfWho'), link = el('surfLink'), front = bar.querySelector('[data-a=front]');
  // banland.dev is cross-origin isolated: other sites can only be framed "credentialless" (Chrome, Edge, Android).
  const canFrame = !window.crossOriginIsolated || 'credentialless' in HTMLIFrameElement.prototype;
  const SOLO_CFG = __SOLO_CFG__;
  let ws = null, scr = null, st = { ctl: 'free' }, gotAt = 0, near = false, inRoom = false, preload = false, camAt = 0, started = null, tries = 0, lastUrlMp = '', synced = false, solo = '', frame = null, key = '', yt = null, ytTimeAt = 0, seekAt = 0, sound = false, quad = null, lastHint = '';
  const titles = {};
  function fetchTitle(id) {
    if (!id || titles[id] !== undefined) return;
    titles[id] = '';
    fetch('https://noembed.com/embed?url=' + encodeURIComponent('https://www.youtube.com/watch?v=' + id))
      .then((r) => r.ok ? r.json() : null).then((j) => { if (j && j.title) { titles[id] = j.title; updateHint(); } }).catch(() => {});
  }
  function updateHint() {
    const b = window.__surfBridge; if (!b) return;
    let txt = '';
    if (scr && st.video) {
      if (yt && yt.videoData && yt.videoData.title) titles[st.video] = yt.videoData.title;
      fetchTitle(st.video);
      txt = 'Now Playing: ' + (titles[st.video] || ('youtu.be/' + st.video));
    } else if (scr && st.page) txt = 'Now Playing: ' + st.page.replace(/^https?:\/\/(?:www\.)?/, '').slice(0, 80);
    if (txt && window.__clean) txt = window.__clean(txt);
    txt = txt.replace(/[^\x20-\x7e]/g, '');
    if (txt === lastHint) return;
    lastHint = txt;
    b.hint(txt);
  }
  const under = (h, site) => h === site || h.endsWith('.' + site);
  const EMBEDS = [
    ['tiktok.com', /^\/(?:@[\w.-]+\/video|player\/v1)\/(\d{5,25})\/?$/, (m) => `https://www.tiktok.com/player/v1/${m[1]}?autoplay=1`],
    ['vimeo.com', /^\/(?:video\/)?(\d{4,12})\/?$/, (m) => `https://player.vimeo.com/video/${m[1]}?autoplay=1&muted=1`],
    ['twitch.tv', /^\/(\w{3,25})\/?$/, (m) => `https://player.twitch.tv/?channel=${m[1]}&parent=banland.dev&muted=true`],
    ['open.spotify.com', /^\/(?:intl-[\w-]+\/)?(?:embed\/)?(track|album|playlist|episode|show)\/(\w{10,30})\/?$/, (m) => `https://open.spotify.com/embed/${m[1]}/${m[2]}`],
  ];
  function parseSoloLink(text) {
    let u; try { u = new URL(String(text).trim().replace(/^(?![a-z][a-z0-9+.-]*:)/i, 'https://')); } catch (e) { return null; }
    if (u.protocol !== 'https:' || u.username || u.password || u.port) return null;
    const sites = [...(SOLO_CFG.sites || []), ...(SOLO_CFG.more || [])], h = u.hostname.replace(/\.$/, '');
    if (!sites.some((s) => under(h, s))) return null;
    if (under(h, 'youtube.com') || under(h, 'youtu.be')) {
      const id = under(h, 'youtu.be') ? u.pathname.slice(1) : u.searchParams.get('v') || (/^\/(?:shorts|embed|live)\/([^/]+)/.exec(u.pathname) || [])[1];
      return /^[\w-]{11}$/.test(id || '') ? { video: id } : null;
    }
    if (under(h, 'banland.dev')) return h === 'banland.dev' && !u.search && !u.hash && /^\/(?:(?:play|solo)\/(?:[\w()'!&,+-]|%[0-9A-F]{2})+)?$/i.test(u.pathname) ? { page: u.href } : null;
    for (const [site, rx, embed] of EMBEDS) if (under(h, site)) { const m = rx.exec(u.pathname); return m ? { page: embed(m) } : null; }
    return u.href.length <= 500 ? { page: u.href } : null;
  }
  const send = (o) => {
    if (ws && ws.readyState === 1) return ws.send(JSON.stringify(o));
    if (!solo || !scr) return;
    if (o.t === 'take') { st.ctl = 'you'; show(); }
    else if (o.t === 'release') { st.ctl = 'free'; show(); }
    else if (o.t === 'open') {
      const l = parseSoloLink(o.url);
      if (!l) { link.value = ''; link.placeholder = 'That link is not allowed'; return; }
      st = { ctl: 'you', ...l, playing: true, time: 0 }; gotAt = performance.now(); show();
    } else if (o.t === 'play' && st.video) {
      if (/^[\w-]{11}$/.test(o.video || '')) st = { ...st, video: o.video };
      st.playing = !!o.playing; st.time = Math.max(0, Number(o.time) || 0); gotAt = performance.now();
    }
  };
  const mine = () => st.ctl === 'you';
  const want = () => { let t = (st.playing ? st.time + (performance.now() - gotAt) / 1000 : st.time) || 0; return yt && yt.duration > 1 && t >= yt.duration ? (st.playing ? t % yt.duration : yt.duration) : t; };
  const cmd = (func, ...args) => frame && frame.contentWindow && frame.contentWindow.postMessage(JSON.stringify({ event: 'command', func, args }), 'https://www.youtube-nocookie.com');
  // The engine cuts the hole in the 3D view (rbxScreen) and reports where its corners are every frame.
  function hole() {
    const b = window.__surfBridge; if (!b) return;
    b.screen(near && scr ? [scr.x, scr.y, scr.z, scr.w, scr.h] : undefined, place);
  }
  // Corners arrive as homogeneous canvas pixels (X, Y, W) for TL, TR, BR, BL, W <= 0 behind the camera. The rectangle is
  // affine in that space, so it is the CSS matrix as is, and the browser clips the part behind the camera itself.
  function place(x0, y0, w0, x1, y1, w1, x2, y2, w2, x3, y3, w3) {
    const r = el('canvas').getBoundingClientRect(), t = [x0 + r.left * w0, y0 + r.top * w0, w0];
    const a = [(x1 + r.left * w1 - t[0]) / 1024, (y1 + r.top * w1 - t[1]) / 1024, (w1 - w0) / 1024];
    const b = [(x3 + r.left * w3 - t[0]) / 576, (y3 + r.top * w3 - t[1]) / 576, (w3 - w0) / 576];
    quad = [a, b, t];
    box.style.transform = `matrix3d(${a[0]},${a[1]},0,${a[2]},${b[0]},${b[1]},0,${b[2]},0,0,1,0,${t[0]},${t[1]},0,${t[2]})`;
  }
  function setNear(n, pre) {
    const p = pre !== undefined ? pre : n;
    if (n === near && p === preload) return;
    const entered = n && !near;
    near = n; preload = p;
    if (!n) { quad = null; box.classList.remove('front'); if (mine()) send({ t: 'release' }); }
    hole(); show();
    if (entered && frame && st.video) { if (st.playing) cmd('playVideo'); if (sound) cmd('unMute'); }
  }
  // Make the frame match the shared state; preload muted in the front yard/lobby so video is instant on entry.
  function show() {
    const k = (near || preload) && canFrame ? st.video || st.page || '' : '';
    if (k !== key) {
      key = k; yt = null; ytTimeAt = 0; seekAt = 0; if (frame) frame.remove(); frame = null; box.classList.remove('front');
      if (k) {
        frame = document.createElement('iframe'); frame.credentialless = true;
        frame.sandbox = 'allow-scripts allow-same-origin allow-presentation'; frame.allow = 'autoplay; encrypted-media'; frame.referrerPolicy = 'strict-origin-when-cross-origin';
        frame.src = st.video ? `https://www.youtube-nocookie.com/embed/${encodeURIComponent(st.video)}?enablejsapi=1&autoplay=1&mute=1&playsinline=1&rel=0&start=${Math.floor(want())}&origin=${encodeURIComponent(location.origin)}` : st.page;
        box.append(frame);
      }
    }
    const l = st.video ? 'https://youtu.be/' + st.video : st.page;
    note.hidden = !!frame;
    note.textContent = l && !canFrame ? 'This browser cannot show it here' : mine() ? 'Paste a link in the box below, then press Play' : st.ctl === 'other' ? 'Someone else is using the screen' : 'CLICK HERE to use the screen';
    // Keep 1024x576 layout while preloading off-screen (display:none makes YouTube hang in Chromium/Brave).
    box.style.display = (near || preload) ? 'block' : 'none';
    box.style.opacity = near ? '1' : '0';
    box.style.pointerEvents = near ? '' : 'none';
    if (!near && preload) box.style.transform = 'translate(-9999px,-9999px)';
    const up = box.classList.contains('front');
    bar.style.display = inRoom && (st.ctl !== 'free' || st.video || st.page) ? 'flex' : 'none';
    who.textContent = mine() ? 'You control' : st.ctl === 'other' ? 'Someone else controls' : 'Screen is free';
    bar.querySelector('[data-a=take]').hidden = mine();
    for (const n of bar.querySelectorAll('[data-a=open], [data-a=release], #surfLink')) n.hidden = !mine();
    front.hidden = !frame; front.textContent = up ? 'Back to 3D' : 'Touch screen';   // the frame is under the game: lift it to click inside it
    updateHint();
  }
  // YouTube player events: viewers follow the controller; the controller reports play/pause/seek and clicked videos.
  addEventListener('message', (e) => {
    if (!frame || e.source !== frame.contentWindow || e.origin !== 'https://www.youtube-nocookie.com') return;
    let m; try { m = JSON.parse(e.data); } catch (x) { return; }
    if (!m.info || typeof m.info !== 'object') return;
    const hasTime = typeof m.info.currentTime === 'number' && isFinite(m.info.currentTime);
    if (hasTime) ytTimeAt = performance.now();
    yt = Object.assign(yt || {}, m.info);
    if (yt.videoData && yt.videoData.title) updateHint();
    if (yt.playerState === undefined) return;
    const video = yt.videoData && yt.videoData.video_id;
    if (mine()) {
      if (yt.playerState === -1 || yt.playerState === 3) return;   // unstarted/buffering: never broadcast stale time
      const playing = yt.playerState === 1, moved = hasTime && playing && Math.abs(yt.currentTime - want()) > 2.5, other = video && video !== st.video;
      if (playing !== st.playing || moved || other) {
        const now = performance.now();
        if (now - gotAt < 1500) return;
        const t = hasTime ? yt.currentTime : want();
        st.playing = playing; st.time = t; gotAt = now;
        if (other) { st.video = video; key = video; }
        send({ t: 'play', playing, time: t, video: st.video, dur: yt.duration });
      }
    }
  });
  // Ask until the player answers: it ignores this until ready, and its load event can be very late or never come.
  setInterval(() => { if (frame && st.video && !yt) frame.contentWindow.postMessage(JSON.stringify({ event: 'listening', id: 'surf', channel: 'widget' }), 'https://www.youtube-nocookie.com'); }, 500);
  // A frame always starts muted (autoplay). Browsers allow sound after any press or key (walking included): from then on
  // unmute each playing frame that is still muted once near enough to hear it (never while only preloading outside).
  for (const t of ['pointerdown', 'pointerup', 'keydown']) addEventListener(t, () => { sound = true; }, true);
  setInterval(() => { if (sound && near && frame && st.video && yt && yt.muted && yt.playerState === 1) { cmd('unMute'); show(); } }, 1000);
  setInterval(() => {   // viewers: keep in step (only while near/visible; fresh currentTime, never livestreams)
    if (!near || !frame || !st.video || mine() || !yt || yt.playerState === undefined) return;
    const now = performance.now();
    if (st.playing && yt.playerState === 1 && ytTimeAt && now - ytTimeAt < 4000 && now - seekAt > 4000 && yt.duration !== 0 && Math.abs(yt.currentTime - want()) > 3) { seekAt = now; cmd('seekTo', Math.floor(want()), true); cmd('playVideo'); }
    if (st.playing && yt.playerState === 3 && seekAt && now - seekAt > 5000) { seekAt = now; cmd('playVideo'); }
    if (st.playing && yt.playerState !== 1 && yt.playerState !== 3) cmd('playVideo');
    if (!st.playing && yt.playerState === 1) cmd('pauseVideo');
  }, 2000);
  function ensurePart() {
    const b = window.__surfBridge; if (!scr || !b) return;
    b.part(scr.x, scr.y, scr.z, scr.w, scr.h);
  }
  function connect(mpUrl) {
    ws = new WebSocket(mpUrl.replace(/\/mp(\?|$)/, '/surf$1'));
    ws.onopen = () => { tries = 0; };
    ws.onmessage = (e) => {
      const m = JSON.parse(e.data);
      if (m.t === 'hello') { scr = m.screen; camAt = 0; synced = false; ensurePart(); watchCamera(lastUrlMp + ':' + performance.now()); }
      if (m.t === 'state') { st = m; gotAt = performance.now(); show(); }
      if (m.t === 'refused') { link.value = ''; link.placeholder = 'That link is not allowed'; }
    };
    ws.onclose = () => { scr = null; synced = false; lastHint = ''; st = { ctl: 'free' }; setNear(false); };   // not a screen place, or switched off
  }
  // How far the camera is: a client script prints its CFrame (swallowed by Module.print). No frame or sound when far.
  function watchCamera(tag) {
    const b = window.__surfBridge, k = tag || lastUrlMp; if (!b || started === k) return; started = k;
    b.watchCam();
  }
  window.__surfCam = (text) => {
    if (!scr) return;
    const [px, py, pz] = text.split(',').map(Number); if (![px, py, pz].every(isFinite)) return;
    camAt = performance.now();
    const dist = Math.hypot(px - scr.x, py - scr.y, pz - scr.z);
    const b = scr.box;
    const out = b ? Math.hypot(Math.max(b[0] - px, 0, px - b[1]), Math.max(b[2] - py, 0, py - b[3]), Math.max(b[4] - pz, 0, pz - b[5])) : Math.max(0, dist - 90);
    const nowRoom = (b ? out === 0 : dist < 90) && !document.hidden;
    if (nowRoom !== inRoom) { inRoom = nowRoom; if (!inRoom && mine()) send({ t: 'release' }); show(); }
    setNear((b ? out < 24 : dist < 90) && !document.hidden, (b ? out < 55 : dist < 120) && !document.hidden);
    if (frame && st.video && yt) {
      if (!near) { if (!yt.muted) cmd('mute'); if (yt.volume !== 0) cmd('setVolume', 0); }
      else if (sound) {
        const vol = b ? Math.round(Math.max(0, 1 - out / 24) * 20) * 5 : Math.round(Math.max(0, Math.min(1, (90 - dist) / 60)) * 20) * 5;
        if (yt.muted && vol > 0 && yt.playerState === 1) cmd('unMute');
        if (yt.volume !== vol) cmd('setVolume', vol);
      }
    }
  };
  const cross = (p, q) => [p[1] * q[2] - p[2] * q[1], p[2] * q[0] - p[0] * q[2], p[0] * q[1] - p[1] * q[0]];
  const inQuad = (x, y) => {   // which point of the screen is under (x, y), if any
    if (!quad) return false;
    const [a, b, t] = quad, dot = (n) => n[0] * x + n[1] * y + n[2], bt = cross(b, t), w = dot(cross(a, b)), u = dot(bt) / w, v = dot(cross(t, a)) / w;
    return (a[0] * bt[0] + a[1] * bt[1] + a[2] * bt[2]) / w > 0 && u >= 0 && u <= 1024 && v >= 0 && v <= 576;
  };
  const take = () => { sound = true; cmd('unMute'); cmd('playVideo'); send({ t: 'take' }); setTimeout(() => { if (mine()) link.focus(); show(); }, 500); };
  let down = null;   // a click on the screen, not a camera drag
  addEventListener('pointerdown', (e) => { down = e.button === 0 && e.target.id === 'canvas' ? [e.clientX, e.clientY] : null; }, true);
  // A left press on the screen belongs to the screen: the game must not also get it (it would walk you there).
  for (const t of ['pointerdown', 'mousedown', 'mouseup', 'click']) addEventListener(t, (e) => { if (e.button === 0 && e.pointerType !== 'touch' && e.target.id === 'canvas' && near && inQuad(e.clientX, e.clientY)) e.stopPropagation(); }, true);
  addEventListener('pointerup', (e) => {
    if (e.button === 0 && down && near && Math.hypot(e.clientX - down[0], e.clientY - down[1]) < 8 && inQuad(e.clientX, e.clientY)) {
      if (!mine()) take(); else if (st.video && yt) cmd(yt.playerState === 1 ? 'pauseVideo' : 'playVideo'); else if (frame) { box.classList.add('front'); show(); } else link.focus();
    }
    down = null;
  }, true);
  setInterval(() => {
    const b = window.__surfBridge, inf = b && b.info(), mp = inf && inf.mp;
    if (mp) {
      solo = '';
      if (mp !== lastUrlMp) { lastUrlMp = mp; tries = 0; synced = false; lastHint = ''; }
      if ((!ws || ws.readyState === 3) && tries < 20 && inf.mpOpen) { tries++; connect(mp); }
      if (scr && inf.ready && !synced) { synced = true; ensurePart(); lastHint = ''; updateHint(); watchCamera(lastUrlMp + ':sync'); }
      if (scr && (!camAt || performance.now() - camAt > 5000)) watchCamera(lastUrlMp + ':r:' + Math.floor(performance.now() / 5000));
    } else if (inf && inf.solo) {
      const sk = inf.solo + '#' + inf.soloGen;
      if (sk !== solo) {
        solo = sk;
        if (ws) { try { ws.close(); } catch (e) {} ws = null; }
        if (SOLO_CFG.enabled && (SOLO_CFG.places || []).includes(inf.solo)) {
          scr = (SOLO_CFG.screens || {})[inf.solo] || SOLO_CFG.screen;
          ensurePart();
          watchCamera('solo:' + sk);
          const start = scr.start && parseSoloLink(scr.start);
          st = start ? { ctl: 'you', ...start, playing: true, time: 0 } : { ctl: 'you' };
          gotAt = performance.now(); show();
        } else { scr = null; st = { ctl: 'free' }; setNear(false); }
      }
      if (scr && (!camAt || performance.now() - camAt > 5000)) watchCamera('solo:' + sk + ':r:' + Math.floor(performance.now() / 5000));
    }
    if (near && (document.hidden || performance.now() - camAt > 3000)) setNear(false);
  }, 2000);
  const open = () => { if (link.value) { send({ t: 'open', url: link.value }); sound = true; cmd('unMute'); link.value = ''; link.blur(); } };
  bar.addEventListener('click', (e) => {
    const a = e.target.dataset && e.target.dataset.a; if (!a) return;
    if (a === 'open') open(); else if (a === 'take') take(); else if (a === 'front') { box.classList.toggle('front'); show(); } else send({ t: a });
  });
  for (const t of ['keydown', 'keyup', 'keypress']) link.addEventListener(t, (e) => { e.stopPropagation(); if (t === 'keydown' && e.key === 'Enter') open(); });
  for (const t of ['pointerdown', 'pointerup', 'touchstart', 'touchend', 'mousedown', 'mouseup', 'wheel']) for (const n of [bar, box]) n.addEventListener(t, (e) => e.stopPropagation(), { passive: true });
  show();
})();
</script>
</body>""")
open(p, 'wb').write(s.replace('__SOLO_CFG__', json.dumps(cfg, separators=(',', ':'))).encode('utf8'))
