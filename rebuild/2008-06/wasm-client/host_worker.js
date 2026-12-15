// Browser self-hosting ("Help host games", index.html): this Worker is the game server of a place nobody was playing.
// Same engine and the same startup as mp_server.cjs startGame: rbx_init_headless, avatar item files, the catalog place with the
// page's script compat, script_compat.js serverLua, fixed 1/30 s steps. It reaches players only through the Banland relay
// (serve.py /selfhost/claim started a relay-only mp_server.cjs; mpUrl carries the host token that lets it bind the game port).
// in:  {mpUrl, game, port, compatUrl, engineUrl}   compatUrl/engineUrl: the page's build-stamped script_compat.js and
//      roconstruct2008.js (index.html __vurl), so the server runs the same build as the page; game = the catalog path serve.py validated; the place is fetched from this site, never from a peer
// out: {log} | {started} | {sps} (steps per second, every 2 s) | {fail}
// Linked scripts (scripts/N.lua) arrive through the engine's synchronous XHR: same source compat as index.html and mp_server.cjs.
const XHR = self.XMLHttpRequest;
self.XMLHttpRequest = class extends XHR {
  open(m, u, ...r) { this.__lua = /^(?:scripts\/\d+|novetus-shared\/.*)\.lua$/i.test(String(u)); return super.open(m, u, ...r); }
  get responseText() { const t = super.responseText; const { SCRIPT_PRELUDE, compatLua } = self.RCCompat; return this.__lua && t && !t.startsWith(SCRIPT_PRELUDE) ? compatLua(t) : t; }
};
const log = (s) => postMessage({ log: String(s) });
onmessage = async (e) => {
  const { mpUrl, game, port, compatUrl, engineUrl } = e.data;
  try {
    importScripts(compatUrl, engineUrl);
    const { compatScripts, cdataToText, JOINT_RE, MODERN_JOINT_RE, serverLua, bodyColorsRbxm, BODYCOLORS_RE } = self.RCCompat;
    const v = engineUrl.slice(engineUrl.indexOf('?'));
    const mod = await createRoConstruct2008({
      locateFile: (f) => '/' + f + v, rbxMpUrl: mpUrl, printErr: log,
      print: (t) => { const bc = BODYCOLORS_RE.exec(t); if (bc) try { mod.FS.mkdirTree('/shareddata/charcustom/bodycolors'); mod.FS.writeFile(`/shareddata/charcustom/bodycolors/${bc[1]}.rbxm`, bodyColorsRbxm(bc[1])); } catch (x) {} log(t); },
    });
    if (!mod._rbx_init_headless()) throw new Error('init: ' + mod.UTF8ToString(mod._rbx_get_last_error()));
    // LoadCharacter parses every item Player.CharacterAppearance names (mp_server.cjs loads avatar/charcustom): the catalog's item files.
    const cat = await (await fetch('/avatar_catalog.json')).json();
    const files = [...new Set(Object.values(cat).flatMap((v) => Array.isArray(v) ? v.flatMap((x) => (x && x.files) || []) : []).filter((f) => f.endsWith('.rbxm')))];
    for (let i = 0; i < files.length; i += 32) await Promise.all(files.slice(i, i + 32).map(async (rel) => {
      const r = await fetch('/avatar/charcustom/' + rel).catch(() => null);
      if (!r || !r.ok) return;
      const dst = '/shareddata/charcustom/' + rel;
      mod.FS.mkdirTree(dst.slice(0, dst.lastIndexOf('/'))); mod.FS.writeFile(dst, new Uint8Array(await r.arrayBuffer()));
    }));
    const raw = await fetch('/' + encodeURI(game)).then((r) => { if (!r.ok) throw new Error('place ' + r.status); return r.arrayBuffer(); });
    let xml = compatScripts(cdataToText(new Uint8Array(raw)));
    if (typeof xml === 'string') xml = new TextEncoder().encode(xml);
    if (xml[0] === 0xEF && xml[1] === 0xBB && xml[2] === 0xBF) xml = xml.subarray(3);   // 2008 parser rejects a BOM
    const p = mod._malloc(xml.length + 1); mod.HEAPU8.set(xml, p); mod.HEAPU8[p + xml.length] = 0;
    if (!mod._rbx_load_rbxl(p, xml.length)) throw new Error('load: ' + mod.UTF8ToString(mod._rbx_get_last_error()));
    mod._free(p);
    const lua = serverLua(port, false, MODERN_JOINT_RE.test(new TextDecoder().decode(xml)) && !JOINT_RE.test(new TextDecoder().decode(xml)));
    const n = mod.lengthBytesUTF8(lua) + 1, q = mod._malloc(n); mod.stringToUTF8(lua, q, n); mod._rbx_exec_script(q); mod._free(q);
    postMessage({ started: true });
    let last = performance.now(), steps = 0;
    setInterval(() => {   // fixed 1/30 s steps, catch up at most 4 after a stall (mp_server.cjs)
      const now = performance.now();
      for (let i = 0; i < 4 && now - last >= 33; i++, last += 1000 / 30, steps++) mod._rbx_step(1 / 30);
      if (now - last > 200) last = now;
    }, 10);
    setInterval(() => { postMessage({ sps: steps / 2 }); steps = 0; }, 2000);
  } catch (x) { postMessage({ fail: String(x && x.message || x) }); }
};
