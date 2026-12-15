// Headless 2008 engine host for the Banland Studio MCP server.
// Same hosting pattern as mp_server.cjs: require the stable-build wasm
// module, _rbx_init_headless, _rbx_load_rbxl, fixed 1/30s _rbx_step,
// _rbx_exec_script for Lua, _rbx_save_place for the document XML.
// All engine print output is captured into a ring buffer (never stdout:
// stdout is the MCP JSON-RPC channel).
const fs = require('fs');
const path = require('path');

const RCCompat = require(path.join(__dirname, '..', 'script_compat.js'));

class Engine {
  constructor(buildDir) {
    this.buildDir = buildDir;
    this.mod = null;
    this.output = []; // {err:boolean, text:string}
    this.loaded = false;
    this.lastBytes = null;
    this.lastLabel = null;
  }

  async init() {
    if (this.mod) return;
    const create = require(path.join(this.buildDir, 'roconstruct2008.js'));
    const push = (err) => (t) => {
      this.output.push({ err, text: String(t) });
      if (this.output.length > 4000) this.output.splice(0, this.output.length - 4000);
    };
    this.mod = await create({
      locateFile: (f) => path.join(this.buildDir, f),
      print: push(false),
      printErr: push(true),
    });
    if (!this.mod._rbx_init_headless()) {
      throw new Error('init_headless failed: ' + this.lastError());
    }
  }

  lastError() {
    try { return this.mod.UTF8ToString(this.mod._rbx_get_last_error()) || ''; } catch (e) { return String(e); }
  }

  _str(s) {
    const n = this.mod.lengthBytesUTF8(s) + 1;
    const p = this.mod._malloc(n);
    this.mod.stringToUTF8(s, p, n);
    return p;
  }

  _withStr(s, fn) {
    const p = this._str(s);
    try { return fn(p); } finally { this.mod._free(p); }
  }

  _loadBytes(bytes, playSolo) {
    const p = this.mod._malloc(bytes.length + 1);
    this.mod.HEAPU8.set(bytes, p);
    this.mod.HEAPU8[p + bytes.length] = 0;
    try {
      this.mod._rbx_set_play_solo(playSolo ? 1 : 0);
      if (!this.mod._rbx_load_rbxl(p, bytes.length)) {
        throw new Error('load failed: ' + (this.lastError() || 'unknown error'));
      }
    } finally { this.mod._free(p); }
  }

  // compat=true applies the newer-place script rewrites (play mode, as the
  // browser/mp server do); edit mode keeps authored sources (mp_server.cjs).
  loadBytes(raw, { playSolo = false, compat = false, label = 'place' } = {}) {
    if (!this.mod) throw new Error('engine not initialized');
    // compatScripts console.logs to stdout, which is the MCP channel: capture it.
    const origLog = console.log;
    console.log = (...a) => { this.output.push({ err: false, text: a.join(' ') }); };
    let bytes;
    try {
      bytes = Buffer.from(RCCompat.cdataToText(new Uint8Array(raw)));
      if (compat) bytes = Buffer.from(RCCompat.compatScripts(new Uint8Array(bytes)));
    } finally { console.log = origLog; }
    if (bytes[0] === 0xEF && bytes[1] === 0xBB && bytes[2] === 0xBF) bytes = bytes.subarray(3);
    this._loadBytes(bytes, playSolo);
    this.playSolo = playSolo;
    this.lastBytes = Buffer.from(raw);
    this.lastLabel = label;
    this.loaded = true;
  }

  loadFile(file, opts) {
    this.loadBytes(fs.readFileSync(file), { ...(opts || {}), label: path.basename(file) });
  }

  reloadMode({ playSolo, compat }) {
    if (!this.lastBytes) throw new Error('no place loaded yet');
    this.loadBytes(this.lastBytes, { playSolo, compat, label: this.lastLabel });
  }

  step(seconds) {
    const n = Math.max(0, Math.min(30 * 60, Math.round(seconds * 30)));
    for (let i = 0; i < n; i++) {
      if (!this.mod._rbx_step(1 / 30)) throw new Error('step failed: ' + this.lastError());
    }
    return n;
  }

  exec(code) {
    return this._withStr(code, (p) => !!this.mod._rbx_exec_script(p));
  }

  // Run statements, step briefly so their threads run, return captured lines.
  execCollect(code, stepSeconds = 0.2) {
    const start = this.output.length;
    const ok = this.exec(code);
    this.step(stepSeconds);
    return { ok, lines: this.output.slice(start) };
  }

  // Evaluate a Lua expression; user code prints nothing. Returns tostring().
  // (Lua prints arrive prefixed "[Output] ", so match the marker as a substring.)
  query(expr, stepSeconds = 0.2) {
    return this.queryCode(`print('[MCPRESULT]' .. tostring(${expr}))`, stepSeconds);
  }

  // Run arbitrary statements; the code must print('[MCPRESULT]' .. value).
  queryCode(code, stepSeconds = 0.2) {
    const start = this.output.length;
    this.exec(code);
    this.step(stepSeconds + 0.1);
    for (let i = this.output.length - 1; i >= start; i--) {
      const t = this.output[i].text;
      const at = t.indexOf('[MCPRESULT]');
      if (at >= 0) return t.slice(at + '[MCPRESULT]'.length);
    }
    return null;
  }

  // Evaluate a Lua string expression, hex-encoded so newlines survive print.
  queryHex(expr, stepSeconds = 0.2) {
    const start = this.output.length;
    const code =
      `local function __hx(s) local r='' for i=1,#s do r=r..string.format('%02x', string.byte(s,i)) end return r end ` +
      `print('[MCPHEX]' .. __hx(tostring(${expr})))`;
    this.exec(code);
    this.step(stepSeconds + 0.1);
    for (let i = this.output.length - 1; i >= start; i--) {
      const t = this.output[i].text;
      const at = t.indexOf('[MCPHEX]');
      if (at >= 0) return Buffer.from(t.slice(at + '[MCPHEX]'.length).trim(), 'hex').toString('utf8');
    }
    return null;
  }

  treeChildren(id) {
    return JSON.parse(this.mod.UTF8ToString(this.mod._rbx_tree_children(id || 0)));
  }

  // Depth-first walk from the DataModel root. Path segments are names with
  // an optional "#n" suffix (1-based among same-name siblings).
  walk(maxNodes = 20000) {
    const out = [];
    const visit = (id, prefix) => {
      const kids = this.treeChildren(id);
      const seen = {};
      for (const c of kids) {
        seen[c.name] = (seen[c.name] || 0) + 1;
        const seg = seen[c.name] > 1 ? `${c.name}#${seen[c.name]}` : c.name;
        const p = prefix ? `${prefix}/${seg}` : seg;
        out.push({ id: c.id, name: c.name, cls: c.cls, chain: c.chain, n: c.n, sel: !!c.sel, path: p });
        if (out.length >= maxNodes) return;
        if (c.n) visit(c.id, p);
        if (out.length >= maxNodes) return;
      }
    };
    visit(0, '');
    return out;
  }

  resolve(pathStr) {
    if (!pathStr || pathStr === '/' || pathStr === '.') return { id: 0, name: '', cls: 'DataModel', path: '' };
    let nodes = this.walk(20000);
    const hit = nodes.find((x) => x.path === pathStr);
    if (hit) return hit;
    // Exact walk in case of duplicate-path truncation at maxNodes.
    let id = 0;
    const segs = pathStr.split('/').filter(Boolean);
    for (const seg of segs) {
      const m = /^(.*)#(\d+)$/.exec(seg);
      const name = m ? m[1] : seg;
      const nth = m ? parseInt(m[2], 10) : 1;
      const matches = this.treeChildren(id).filter((c) => c.name === name);
      const c = matches[nth - 1];
      if (!c) return null;
      id = c.id;
      var last = c;
    }
    return { id: last.id, name: last.name, cls: last.cls, path: pathStr };
  }

  props(id) {
    return JSON.parse(this.mod.UTF8ToString(this.mod._rbx_props(id)));
  }

  getProp(id, name) {
    return this._withStr(name, (p) => this.mod.UTF8ToString(this.mod._rbx_get_prop(id, p)));
  }

  setProp(id, name, value) {
    return this._withStr(name, (pn) => this._withStr(String(value), (pv) => !!this.mod._rbx_set_prop(id, pn, pv)));
  }

  select(id, add) {
    return !!this.mod._rbx_select(id, add ? 1 : 0);
  }

  selection() {
    return JSON.parse(this.mod.UTF8ToString(this.mod._rbx_selection()));
  }

  insertObject(cls) {
    return this._withStr(cls, (p) => !!this.mod._rbx_insert_object(p));
  }

  insertModelInto(xml, parentId) {
    const bytes = Buffer.from(xml, 'utf8');
    const p = this.mod._malloc(bytes.length + 1);
    this.mod.HEAPU8.set(bytes, p);
    this.mod.HEAPU8[p + bytes.length] = 0;
    try { return !!this.mod._rbx_insert_model_into(p, bytes.length, parentId || 0); }
    finally { this.mod._free(p); }
  }

  savePlace() {
    return this.mod.UTF8ToString(this.mod._rbx_save_place());
  }

  historyWaypoint(name) {
    return this._withStr(name || 'mcp', (p) => !!this.mod._rbx_history_waypoint(p));
  }

  historyInfo() {
    return JSON.parse(this.mod.UTF8ToString(this.mod._rbx_history_info()));
  }

  historyDo(redo) {
    return !!this.mod._rbx_history_do(redo ? 1 : 0);
  }

  verb(name, doIt = true) {
    return this._withStr(name, (p) => this.mod._rbx_verb(p, doIt ? 1 : 0));
  }

  inputKey(sdlKey, sdlMod, down) {
    this.mod._rbx_input_key(sdlKey, sdlMod || 0, down ? 1 : 0);
  }

  // UIEvent mouse types as index.html sendMouse uses them: 1=right down,
  // 2=right up, 3=left down, 4=left up, 5=move, 6=delta, 8/9=wheel.
  inputMouse(type, x, y, dx, dy, w, h) {
    this.mod._rbx_input_mouse(type, x | 0, y | 0, dx | 0, dy | 0, w | 0, h | 0);
  }

  outputSince(index) {
    const from = Math.max(0, index || 0);
    return { lines: this.output.slice(from), next: this.output.length };
  }
}

module.exports = { Engine };
