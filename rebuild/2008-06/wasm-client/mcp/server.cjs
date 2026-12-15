// Banland Studio MCP server (headless engine backend).
// Embeds the 2008 engine wasm exactly like mp_server.cjs (init_headless ->
// load -> fixed-step) and exposes Studio operations as MCP tools over stdio.
// Browser-bridge backend with identical tools: bridge.cjs (anyone mode).
console.log = (...a) => console.error(...a); // stdout is the MCP channel; nothing may log to it
const fs = require('fs');
const path = require('path');
const { Engine } = require('./engine.cjs');
const { TOOLS } = require('./tools.cjs');
const { serveStdio, textResult, imageResult } = require('./protocol.cjs');

const ROOT = path.resolve(__dirname, '..', '..', '..', '..');
const BUILD = process.env.BANLAND_BUILD || path.join(ROOT, 'work/wasm-client/stable-build');
const BASE = (process.env.BANLAND_BASE || 'http://127.0.0.1:8795').replace(/\/$/, '');

let engine = null;
async function ensureEngine() {
  if (!engine) {
    engine = new Engine(BUILD);
    await engine.init();
  }
  return engine;
}

function luaStr(s) { return JSON.stringify(String(s)); }

function parseSeg(seg) {
  const m = /^(.*)#(\d+)$/.exec(seg);
  return m ? { name: m[1], nth: parseInt(m[2], 10) } : { name: seg, nth: 1 };
}

// Lua preamble: walks game by path segments, leaves __o/__ok.
function luaResolve(pathStr) {
  let code = 'local __o = game local __ok = true\n';
  for (const seg of String(pathStr).split('/').filter(Boolean)) {
    const { name, nth } = parseSeg(seg);
    code += `if __ok then local __n = 0 local __f = nil for _, __c in ipairs(__o:GetChildren()) do if __c.Name == ${luaStr(name)} then __n = __n + 1 if __n == ${nth} then __f = __c break end end end __o = __f if __o == nil then __ok = false end end\n`;
  }
  return code;
}

function valueToPropString(v) {
  if (Array.isArray(v)) return v.join(', ');
  if (v && typeof v === 'object') {
    if ('x' in v && 'y' in v && 'z' in v) return `${v.x}, ${v.y}, ${v.z}`;
    if (Array.isArray(v.position)) return v.position.join(', ');
  }
  return String(v);
}

// Set a property on a resolved node; CFrame goes through Lua (its string
// getter is empty in 2008 and the grid skips it, studio.js:326).
async function setPropSmart(eng, node, prop, value) {
  if (prop.toLowerCase() === 'cframe') {
    if (value && typeof value === 'object' && !Array.isArray(value) && Array.isArray(value.position) && !value.angles && !value.rotation) {
      const after = eng.setProp(node.id, 'Position', value.position.join(', '));
      return { ok: after, via: 'Position' };
    }
    let luaVal = null;
    if (Array.isArray(value) && value.length === 12) {
      luaVal = `CFrame.new(${value.join(',')})`;
    } else if (value && typeof value === 'object' && Array.isArray(value.position)) {
      const a = value.angles || value.rotation || [0, 0, 0];
      luaVal = `CFrame.new(Vector3.new(${value.position.join(',')})) * (CFrame.Angles or CFrame.fromEulerAnglesXYZ)(${Array.isArray(a) ? a.join(',') : '0,0,0'})`;
    }
    if (!luaVal) throw new Error('CFrame value must be [12 numbers] or {position:[x,y,z], angles:[rx,ry,rz]}');
    eng.historyWaypoint('mcp:set CFrame');
    const res = eng.queryCode(`${luaResolve(node.path)} if __ok then __o.CFrame = ${luaVal} print('[MCPRESULT]ok') else print('[MCPRESULT]__ERR__') end`, 0.15);
    if (res !== 'ok') throw new Error('CFrame Lua set failed (path not found or CFrame rejected)');
    return { ok: true, via: 'lua' };
  }
  // 2008 Size/Position setters are quirky (bottom-anchored resize; Position
  // offsets grow with size). Closed-loop correction: set, read back, adjust
  // the request by the error, repeat until the readback matches the target.
  const lower = prop.toLowerCase();
  if ((lower === 'position' || lower === 'size') && Array.isArray(value) && value.length === 3) {
    let req = value.slice();
    let backStr = '';
    for (let iter = 0; iter < 5; iter++) {
      const ok = eng.setProp(node.id, prop, req.join(', '));
      if (!ok) return { ok: false, via: 'props', value: req.join(', ') };
      backStr = eng.getProp(node.id, prop);
      const back = backStr.split(',').map(Number);
      if (back.length !== 3 || back.some((n) => !Number.isFinite(n))) break;
      const err = value.map((v, i) => v - back[i]);
      const tol = lower === 'size' ? 0.85 : 0.05;   // Size readback quantizes (~0.8 steps)
      if (Math.max(...err.map(Math.abs)) < tol) return { ok: true, via: 'props-corrected', iterations: iter + 1, value: backStr, readback: backStr };
      req = req.map((v, i) => v + err[i]);
    }
    return { ok: false, via: 'props-corrected', value: backStr, readback: backStr };
  }
  const str = valueToPropString(value);
  const ok = eng.setProp(node.id, prop, str);
  return { ok, via: 'props', value: str, readback: eng.getProp(node.id, prop) };
}

const SDL_NAMED = {
  Space: 32, Quote: 39, Comma: 44, Minus: 45, Period: 46, Slash: 47, Semicolon: 59, Equal: 61,
  BracketLeft: 91, Backslash: 92, BracketRight: 93, Backquote: 96,
  Backspace: 8, Tab: 9, Enter: 13, Escape: 27, Delete: 127,
  ArrowUp: 273, ArrowDown: 274, ArrowRight: 275, ArrowLeft: 276,
  Insert: 277, Home: 278, End: 279, PageUp: 280, PageDown: 281,
  ShiftRight: 303, ShiftLeft: 304, ControlRight: 305, ControlLeft: 306, AltRight: 307, AltLeft: 308,
};
function sdlFor(key) {
  if (!key) return 0;
  if (SDL_NAMED[key]) return SDL_NAMED[key];
  if (/^Key[A-Z]$/.test(key)) return 97 + key.charCodeAt(3) - 65;
  if (/^Digit\d$/.test(key)) return 48 + Number(key.slice(5));
  if (/^[a-zA-Z]$/.test(key)) return 97 + key.toLowerCase().charCodeAt(0) - 97;
  if (/^[0-9]$/.test(key)) return 48 + Number(key);
  const f = /^F(\d{1,2})$/.exec(key);
  if (f) return 281 + Number(f[1]);
  return 0;
}

function torsoPos(eng) {
  const expr = `(function() local p=game.Players.LocalPlayer local c=p and p.Character local t=c and c:FindFirstChild('Torso') if not t then return 'none' end local v=t.Position return v.x..','..v.y..','..v.z end)()`;
  const s = eng.query(expr, 0.3);
  if (!s || s === 'none') return null;
  const n = s.split(',').map(Number);
  return n.length === 3 && n.every((x) => Number.isFinite(x)) ? n : null;
}

let browser = null;
async function screenshot(args) {
  const attempts = [
    process.env.PLAYWRIGHT_PATH,
    path.join(ROOT, 'work/codejock-wasm/browser-test/node_modules/playwright'),
    'playwright',
  ].filter(Boolean);
  let pw = null;
  for (const p of attempts) { try { pw = require(p); break; } catch (e) { /* next */ } }
  if (!pw) throw new Error('playwright not found (set PLAYWRIGHT_PATH)');
  if (!browser) {
    browser = await pw.chromium.launch({
      executablePath: process.env.EDGE_PATH || 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe',
      headless: true,
    });
  }
  const page = await browser.newPage({ viewport: { width: 1280, height: 800 } });
  try {
    await page.goto(BASE + (args.path || '/studio'), { waitUntil: 'load', timeout: 60000 });
    await page.waitForTimeout(args.waitMs || 4000);
    if (args.position || args.lookAt || args.targetPath) {
      await page.evaluate(async (a) => {
        for (let i = 0; i < 40 && typeof window.__mcpExec !== 'function'; i++) await new Promise((r) => setTimeout(r, 500));
        if (typeof window.__mcpExec === 'function') await window.__mcpExec('camera_set', a);
      }, { position: args.position, lookAt: args.lookAt, targetPath: args.targetPath }).catch(() => {});
      await page.waitForTimeout(800);
    }
    const buf = await page.screenshot({ type: 'png' });
    return imageResult(buf.toString('base64'));
  } finally { await page.close(); }
}

const handlers = {
  async place_open(args) {
    const eng = await ensureEngine();
    let file = args.file;
    if (!file && args.builtin) {
      const cands = [
        path.join(BUILD, 'maps', `${args.builtin}.rbxl`),
        path.join(BUILD, 'maps', `${args.builtin}-2011.rbxl`),
        path.join(BUILD, 'maps', 'crossroads-2011.rbxl'),
      ];
      file = cands.find((c) => fs.existsSync(c));
      if (!file) throw new Error(`builtin not found: ${args.builtin}`);
    }
    if (args.contentBase64) {
      const bytes = Buffer.from(args.contentBase64, 'base64');
      if (bytes.length > (25 << 20)) throw new Error(`content too large: ${bytes.length} bytes (max 25MB decoded)`);
      eng.loadBytes(bytes, { playSolo: !!args.playSolo, compat: !!args.playSolo, label: args.filename || 'content.rbxl' });
      if (args.playSolo) eng.step(1);
      return handlers.place_summary({});
    }
    if (!file) throw new Error('place_open needs file, builtin, or contentBase64');
    file = path.resolve(file);
    eng.loadFile(file, { playSolo: !!args.playSolo, compat: !!args.playSolo });
    if (args.playSolo) eng.step(1);
    return handlers.place_summary({});
  },

  async place_save(args) {
    const eng = await ensureEngine();
    if (!eng.loaded) throw new Error('no place loaded');
    const xml = eng.savePlace();
    const out = path.resolve(args.out);
    fs.mkdirSync(path.dirname(out), { recursive: true });
    fs.writeFileSync(out, xml);
    return textResult({ out, bytes: Buffer.byteLength(xml) });
  },

  async place_save_upload(args) {
    const eng = await ensureEngine();
    if (!eng.loaded) throw new Error('no place loaded');
    const uid = args.uid || process.env.BANLAND_UID;
    if (!uid) throw new Error('uid required (arg or BANLAND_UID env)');
    const base = (args.base || BASE).replace(/\/$/, '');
    const xml = eng.savePlace();
    const url = args.game
      ? `${base}/upload/replace?uid=${uid}&game=${encodeURIComponent(args.game)}`
      : `${base}/upload?uid=${uid}&title=${encodeURIComponent(args.title || 'Untitled')}`;
    const r = await fetch(url, { method: 'POST', body: xml });
    const body = await r.text();
    if (!r.ok) throw new Error(`upload failed ${r.status}: ${body.slice(0, 300)}`);
    return textResult(JSON.parse(body));
  },

  async place_summary() {
    const eng = await ensureEngine();
    if (!eng.loaded) throw new Error('no place loaded');
    const all = eng.walk(50000);
    const counts = {};
    for (const x of all) counts[x.cls] = (counts[x.cls] || 0) + 1;
    return textResult({
      label: eng.lastLabel, nodes: all.length, scripts: (counts.Script || 0) + (counts.LocalScript || 0),
      parts: counts.Part || 0,
      topLevel: eng.treeChildren(0).map((c) => ({ name: c.name, cls: c.cls })),
    });
  },

  async tree_list(args) {
    const eng = await ensureEngine();
    const root = args.path ? eng.resolve(args.path) : { id: 0, path: '' };
    if (!root) throw new Error(`path not found: ${args.path}`);
    const depth = Math.max(1, Math.min(12, args.depth || 2));
    const maxNodes = Math.max(1, Math.min(10000, args.maxNodes || 1000));
    const out = [];
    const visit = (id, prefix, d) => {
      if (out.length >= maxNodes) return;
      const seen = {};
      for (const c of eng.treeChildren(id)) {
        seen[c.name] = (seen[c.name] || 0) + 1;
        const seg = seen[c.name] > 1 ? `${c.name}#${seen[c.name]}` : c.name;
        const p = prefix ? `${prefix}/${seg}` : seg;
        out.push({ path: p, name: c.name, cls: c.cls, children: c.n });
        if (d < depth && c.n && out.length < maxNodes) visit(c.id, p, d + 1);
      }
    };
    visit(root.id, root.path || '', 1);
    return textResult({ root: args.path || '/', nodes: out });
  },

  async instance_get(args) {
    const eng = await ensureEngine();
    const node = eng.resolve(args.path);
    if (!node) throw new Error(`path not found: ${args.path}`);
    return textResult({ path: node.path, name: node.name, cls: node.cls, id: node.id, props: eng.props(node.id) });
  },

  async instance_set(args) {
    const eng = await ensureEngine();
    const node = eng.resolve(args.path);
    if (!node) throw new Error(`path not found: ${args.path}`);
    const before = eng.getProp(node.id, args.prop);
    const res = await setPropSmart(eng, node, args.prop, args.value);
    if (!res.ok) throw new Error(`set_prop failed for ${args.prop} (${eng.lastError() || 'no error text'})`);
    return textResult({ path: node.path, prop: args.prop, before, ...res });
  },

  async instance_create(args) {
    const eng = await ensureEngine();
    const parent = args.parentPath ? eng.resolve(args.parentPath) : eng.resolve('Workspace');
    if (!parent) throw new Error(`parent not found: ${args.parentPath}`);
    eng.historyWaypoint(`mcp:create ${args.className}`);
    eng.select(parent.id, false);
    if (!eng.insertObject(args.className)) throw new Error(`insert_object failed: ${eng.lastError()}`);
    const sel = eng.selection();
    const createdId = sel[0];
    const sibs = eng.treeChildren(parent.id);
    const created = sibs.find((c) => c.id === createdId);
    if (!created) throw new Error('created instance not found under parent');
    if (args.name && args.name !== created.name) eng.setProp(createdId, 'Name', args.name);
    const node = eng.resolve(parent.path ? `${parent.path}/${created.name}` : created.name) || { id: createdId, path: created.name };
    // Recompute the exact path (duplicate names get #n).
    const sameName = sibs.filter((c) => c.name === (created.name === (args.name || created.name) ? created.name : created.name));
    const idx = sibs.filter((c) => c.id === createdId)[0] ? sibs.map((c) => c.name).slice(0, sibs.findIndex((c) => c.id === createdId) + 1).filter((n) => n === created.name).length : 1;
    const seg = idx > 1 ? `${args.name || created.name}#${idx}` : (args.name || created.name);
    const exactPath = parent.path ? `${parent.path}/${seg}` : seg;
    const exact = eng.resolve(exactPath) || node;
    const applied = {};
    const allProps = args.props || {};
    const sizeKey = Object.keys(allProps).find((k) => k.toLowerCase() === 'size');
    const posKey = Object.keys(allProps).find((k) => k.toLowerCase() === 'position');
    // Size MUST go first: the 2008 Size setter is bottom-anchored, so resizing
    // after positioning shifts the centre by half the height delta (parts land
    // stacked tens of studs too high). Joint re-verify below catches any drift.
    const order = [];
    if (sizeKey) order.push(sizeKey);
    for (const k of Object.keys(allProps)) if (k !== sizeKey) order.push(k);
    for (const k of order) {
      applied[k] = await setPropSmart(eng, exact, k, allProps[k]);
    }
    if (posKey && Array.isArray(allProps[posKey])) {
      // Final position authority: rotation-preserving Lua CFrame set (exact in
      // 2008, probed on Part + SpawnLocation), bypassing the quirky Position setter.
      const res = eng.queryCode(`${luaResolve(exact.path)} if __ok then local __cf = __o.CFrame __o.CFrame = CFrame.new(${allProps[posKey].join(',')}) * (__cf - __cf.p) print('[MCPRESULT]ok') else print('[MCPRESULT]__ERR__') end`, 0.15);
      applied[posKey] = { ok: res === 'ok', via: 'lua-cframe', readback: eng.getProp(exact.id, 'Position') };
    }
    if (sizeKey && posKey && Array.isArray(allProps[sizeKey]) && Array.isArray(allProps[posKey])) {
      const parse3 = (s) => (s || '').split(',').map(Number);
      const maxErr = (tgt, back) => (back.length !== 3 || back.some((n) => !Number.isFinite(n)) ? 999 : Math.max(...tgt.map((v, i) => Math.abs(v - back[i]))));
      for (let round = 0; round < 3; round++) {
        const szBack = parse3(eng.getProp(exact.id, 'Size'));
        const psBack = parse3(eng.getProp(exact.id, 'Position'));
        const szErr = maxErr(allProps[sizeKey], szBack);
        const psErr = maxErr(allProps[posKey], psBack);
        if (szErr < 0.1 && psErr < 0.1) break;
        if (szErr >= 0.1) applied[sizeKey] = await setPropSmart(eng, exact, sizeKey, allProps[sizeKey]);
        if (psErr >= 0.1) applied[posKey] = await setPropSmart(eng, exact, posKey, allProps[posKey]);
      }
      applied.__verify = { Size: eng.getProp(exact.id, 'Size'), Position: eng.getProp(exact.id, 'Position') };
    }
    return textResult({ path: exact.path, name: exact.name, cls: exact.cls, id: exact.id, propsApplied: applied });
  },

  async batch_create(args) {
    const items = args.items || [];
    if (!Array.isArray(items) || items.length > 500) throw new Error('batch_create: items must be an array of at most 500');
    const made = [];
    for (const item of items) {
      const r = await handlers.instance_create(item);
      made.push(JSON.parse(r.content[0].text));
    }
    return textResult({ created: made.length, items: made });
  },

  async instance_find(args) {
    const eng = await ensureEngine();
    const under = args.underPath ? eng.resolve(args.underPath) : null;
    if (args.underPath && !under) throw new Error(`path not found: ${args.underPath}`);
    let all = eng.walk(50000);
    if (under) all = all.filter((x) => x.path.startsWith(under.path + '/'));
    const q = (args.nameQuery || '').toLowerCase();
    const out = all
      .filter((x) => !args.cls || x.cls === args.cls)
      .filter((x) => !q || x.name.toLowerCase().includes(q))
      .map((x) => ({ path: x.path, name: x.name, cls: x.cls, children: x.n }));
    return textResult({ found: out.length, instances: out });
  },

  async instance_delete(args) {
    const eng = await ensureEngine();
    const node = eng.resolve(args.path);
    if (!node) throw new Error(`path not found: ${args.path}`);
    eng.historyWaypoint('mcp:delete');
    const res = eng.queryCode(`${luaResolve(args.path)} if __ok then __o.Parent = nil print('[MCPRESULT]ok') else print('[MCPRESULT]__ERR__') end`, 0.15);
    if (res !== 'ok') throw new Error('delete failed in Lua');
    const gone = !eng.walk(50000).some((x) => x.id === node.id);
    return textResult({ deleted: args.path, gone });
  },

  async script_find(args) {
    const eng = await ensureEngine();
    const all = eng.walk(50000).filter((x) => x.cls === 'Script' || x.cls === 'LocalScript');
    const q = (args.query || '').toLowerCase();
    const out = all
      .filter((x) => !q || x.name.toLowerCase().includes(q))
      .map((x) => ({ path: x.path, cls: x.cls, sourceLen: eng.getProp(x.id, 'Source').length }));
    return textResult({ scripts: out });
  },

  async script_read(args) {
    const eng = await ensureEngine();
    const node = eng.resolve(args.path);
    if (!node) throw new Error(`path not found: ${args.path}`);
    let src = eng.getProp(node.id, 'Source');
    if (!src) {
      const start = eng.output.length;
      eng.exec(`${luaResolve(args.path)} local function __hx(s) local r='' for i=1,#s do r=r..string.format('%02x', string.byte(s,i)) end return r end ` +
        `if __ok then print('[MCPHEX]' .. __hx(tostring(__o.Source))) end`);
      eng.step(0.4);
      src = '';
      for (let i = eng.output.length - 1; i >= start; i--) {
        const at = eng.output[i].text.indexOf('[MCPHEX]');
        if (at >= 0) { src = Buffer.from(eng.output[i].text.slice(at + 8).trim(), 'hex').toString('utf8'); break; }
      }
    }
    return textResult({ path: node.path, source: src || '' });
  },

  async script_write(args) {
    const eng = await ensureEngine();
    const node = eng.resolve(args.path);
    if (!node) throw new Error(`path not found: ${args.path}`);
    eng.historyWaypoint('mcp:script_write');
    let ok = eng.setProp(node.id, 'Source', args.source) && eng.getProp(node.id, 'Source') === args.source;
    if (!ok) {
      let lvl = 0;
      while (args.source.includes(']' + '='.repeat(lvl) + ']')) lvl++;
      const eq = '='.repeat(lvl);
      const code = `${luaResolve(args.path)} if __ok then __o.Source = [${eq}[${args.source}]${eq}] print('[MCPRESULT]ok') else print('[MCPRESULT]__ERR__') end`;
      const res = eng.queryCode(code, 0.3);
      ok = res === 'ok' && eng.getProp(node.id, 'Source') === args.source;
    }
    if (!ok) throw new Error('script_write readback mismatch');
    return textResult({ path: node.path, bytes: Buffer.byteLength(args.source) });
  },

  async history_info() {
    const eng = await ensureEngine();
    return textResult(eng.historyInfo());
  },
  async history_undo() {
    const eng = await ensureEngine();
    return textResult({ ok: eng.historyDo(false), info: eng.historyInfo() });
  },
  async history_redo() {
    const eng = await ensureEngine();
    return textResult({ ok: eng.historyDo(true), info: eng.historyInfo() });
  },

  async lua_exec(args) {
    const eng = await ensureEngine();
    if (process.env.BANLAND_MCP_ALLOW_EXEC === '0') throw new Error('lua_exec disabled (BANLAND_MCP_ALLOW_EXEC=0)');
    const { ok, lines } = eng.execCollect(args.code, args.stepSeconds ?? 0.2);
    return textResult({ ok, error: eng.lastError(), output: lines.map((l) => (l.err ? '[err] ' : '') + l.text) });
  },

  async lua_query(args) {
    const eng = await ensureEngine();
    const value = eng.query(args.expr, args.stepSeconds ?? 0.2);
    return textResult({ value });
  },

  async get_output(args) {
    const eng = await ensureEngine();
    const { lines, next } = eng.outputSince(args.since || 0);
    const limit = Math.max(1, Math.min(2000, args.limit || 500));
    return textResult({ next, lines: lines.slice(-limit).map((l) => (l.err ? '[err] ' : '') + l.text) });
  },

  async verb(args) {
    const eng = await ensureEngine();
    const bits = eng.verb(args.name, args.doIt !== false);
    return textResult({ name: args.name, bits, enabled: !!(bits & 2), checked: !!(bits & 4), error: eng.lastError() });
  },

  async play_start() {
    const eng = await ensureEngine();
    if (!eng.lastBytes) throw new Error('no place loaded (place_open first)');
    eng.loadBytes(eng.lastBytes, { playSolo: true, compat: true, label: eng.lastLabel });
    eng.step(1);
    return textResult({ playing: true, torso: torsoPos(eng), summary: JSON.parse((await handlers.place_summary({})).content[0].text) });
  },

  async play_stop() {
    const eng = await ensureEngine();
    eng.reloadMode({ playSolo: false, compat: false });
    return textResult({ playing: false });
  },

  async play_step(args) {
    const eng = await ensureEngine();
    const seconds = Math.max(0, Math.min(60, Number(args.seconds) || 0));
    const steps = eng.step(seconds);
    return textResult({ stepped: steps, torso: torsoPos(eng) });
  },

  async play_key(args) {
    const eng = await ensureEngine();
    const code = sdlFor(args.key);
    if (!code) throw new Error(`unknown key: ${args.key}`);
    eng.inputKey(code, 0, !!args.down);
    return textResult({ key: args.key, sdl: code, down: !!args.down });
  },

  async play_assert_torso_moved(args) {
    const eng = await ensureEngine();
    const before = torsoPos(eng);
    if (!before) throw new Error('no local player torso (play_start first?)');
    let code = 0;
    if (args.key) { code = sdlFor(args.key); eng.inputKey(code, 0, true); }
    eng.step(Math.max(0, Math.min(60, Number(args.seconds) || 2)));
    if (code) eng.inputKey(code, 0, false);
    eng.step(0.3);
    const after = torsoPos(eng);
    if (!after) throw new Error('torso lost during step');
    const dist = Math.hypot(after[0] - before[0], after[1] - before[1], after[2] - before[2]);
    return textResult({ before, after, distance: Math.round(dist * 1000) / 1000, seconds: args.seconds, key: args.key || null });
  },

  async studio_reload() {
    const eng = await ensureEngine();
    if (!eng.loaded) throw new Error('no place loaded');
    eng.reloadMode({ playSolo: !!eng.playSolo, compat: !!eng.playSolo });
    if (eng.playSolo) eng.step(1);
    return handlers.place_summary({});
  },

  async camera_set(args) {
    const eng = await ensureEngine();
    if (!eng.loaded) throw new Error('no place loaded');
    if (!args.position && !args.lookAt && !args.targetPath) throw new Error('camera_set needs position, lookAt, or targetPath');
    let resolveCode = '';
    let lookExpr = null;
    if (args.targetPath) {
      resolveCode = luaResolve(args.targetPath);
      lookExpr = '__o.Position';
    }
    const posCode = Array.isArray(args.position) ? `Vector3.new(${args.position.join(',')})` : '__cam.CoordinateFrame.p';
    const lookCode = Array.isArray(args.lookAt) ? `Vector3.new(${args.lookAt.join(',')})` : (lookExpr || '__cam.CoordinateFrame.p + __cam.CoordinateFrame.lookVector');
    const code =
      `local __cam = workspace.CurrentCamera ` +
      resolveCode +
      `if __cam == nil or (__ok == false) then print('[MCPRESULT]__ERR__') else ` +
      `local __pos = ${posCode} local __look = ${lookCode} ` +
      `__cam.CoordinateFrame = CFrame.new(__pos, __look) pcall(function() __cam.Focus = CFrame.new(__look) end) ` +
      `print('[MCPRESULT]ok ' .. tostring(__pos.x) .. ',' .. tostring(__pos.y) .. ',' .. tostring(__pos.z)) end`;
    const res = eng.queryCode(code, 0.2);
    if (!res || !res.startsWith('ok')) throw new Error('camera_set failed (no camera? target not found?)');
    // NB: in Play Solo the follow camera re-aims on later steps, so report the
    // position captured in the same chunk, not a later readback.
    return textResult({ ok: true, position: res.slice(3) });
  },

  async studio_screenshot(args) {
    return screenshot(args);
  },

  async screenshot(args) {
    return screenshot(args);
  },

  async screenshot_at(args) {
    return screenshot(args);
  },

  async input_mouse(args) {
    const eng = await ensureEngine();
    const types = { down: args.button === 2 ? 1 : 3, up: args.button === 2 ? 2 : 4, move: 5, delta: 6, wheel: 8 };
    const type = types[args.action];
    if (!type) throw new Error(`unknown mouse action: ${args.action}`);
    const w = args.width || 800, h = args.height || 600;
    eng.inputMouse(type, args.x ?? w / 2, args.y ?? h / 2, args.dx || 0, args.dy || 0, w, h);
    return textResult({ action: args.action, button: args.button || 1, type });
  },

  async wait_until(args) {
    const eng = await ensureEngine();
    const timeout = Math.max(0.1, Math.min(120, Number(args.timeoutSeconds) || 10));
    const t0 = Date.now();
    let value = null;
    while (Date.now() - t0 < timeout * 1000) {
      value = eng.query(args.expr, 0.2);
      if (value === 'true') break;
      eng.step(0.25);
    }
    return textResult({ satisfied: value === 'true', value, waitedSeconds: Math.round((Date.now() - t0) / 100) / 10 });
  },
};

async function handle(name, args) {
  const fn = handlers[name];
  if (!fn) throw new Error(`unknown tool: ${name}`);
  return fn(args || {});
}

serveStdio({ name: 'banland-studio', version: '1.0.0', tools: TOOLS, handle });
