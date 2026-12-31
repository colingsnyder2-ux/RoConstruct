// Studio edit-mode UI (HTML recreation of the 2008 MFC/CXTP frame). Data comes from Roblox.exe resources via
// extract_resources.py: menu.json (RT_MENU/RT_TOOLBAR/RT_STRING), meta.json (RT_ACCELERATOR, string table,
// ReflectionMetadata.xml ExplorerOrder/ExplorerImageIndex), explorer.png (PNG 133 = CRobloxTreeCtrl image list).
// Actions go to the engine exports: rbx_verb (VerbContainer), rbx_tree_children/rbx_select (Explorer),
// rbx_props/rbx_set_prop (Properties), rbx_history_* (ChangeHistoryService), rbx_brickcolors. Call __studioUI.init(mod, hooks).
(() => {
  const $ = (id) => document.getElementById(id);
  const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' })[c]);
  // Command id -> engine verb (first name the engine has wins). Sources: CRobloxDoc::initializeCommands bindExisting/bindOwned
  // (DocumentInitialize.cpp), commandNames[], string-table captions for the camera/run ids, StandardVerbs tool names ("<Name>Tool").
  const VERBS = {
    57632: ['Delete'], 57642: ['SelectAll'], 32773: ['Duplicate'], 32784: ['CanNotSelect'], 32785: ['AllCanSelect'],
    57635: ['Cut'], 57634: ['Copy'], 57637: ['Paste'], 32825: ['Group'], 32826: ['UnGroup'],   // Cut/Copy/Paste are bindOwned in the real doc (clipboard); absent from this DataModel
    32855: ['SelectionUpBrick'], 32856: ['SelectionDown'], 32857: ['SelectionUpPlate'], 32835: ['SelectionRotate'], 32836: ['SelectionTilt'],
    32867: ['ArrowTool'], 32871: ['AxisMoveTool'], 32869: ['ResizeTool'], 32883: ['LockTool'], 32884: ['AnchorTool'],
    32832: ['FillTool'], 32833: ['DropperTool'], 32888: ['FlatTool'], 32887: ['GlueTool'], 32889: ['WeldTool'],
    32935: ['StudsTool'], 32936: ['InletTool'], 32892: ['HingeTool'], 32891: ['RightMotorTool'],
    32938: ['ModelSetFrontTool'], 32939: ['ModelSetPrimaryPartTool'],
    32966: ['Run'], 32968: ['Reset'],
    32807: ['CameraPanLeft'], 32808: ['CameraPanRight'], 32809: ['CameraTiltUp'], 32810: ['CameraTiltDown'],
    32811: ['CameraZoomIn'], 32812: ['CameraZoomOut'], 32934: ['CameraCenter'], 32813: ['CameraZoomExtents'],
    32815: ['FixedCamera'], 32816: ['AttachCamera'], 32818: ['FollowCamera'], 32930: ['WatchCamera'], 32931: ['TrackCamera'],
    32865: ['WeldSelection'], 32933: ['SnapSelection'], 32981: ['EngineStats'], 32980: ['ForceAssertion'],
    32984: ['JoinCommand'], 32781: ['ClearStarterpack'], 32782: ['ClearBackpack'], 33012: ['ToggleFullScreen'],
  };
  const PANES = { 32792: 'explorer', 32783: 'props', 32927: 'output', 39021: 'chat' };   // 39021: Window > Team Create Chat (page addition)   // View>Toolbox (33022) is the roblox.com web toolbox: not available, item stays disabled
  const D = { on: false, mod: null, hooks: null, menu: null, meta: null, expanded: new Set([0]), last: {}, collapsed: new Set(), alpha: false,
    hist: { undo: null, redo: null }, pane: { explorer: true, props: true, output: true, toolbox: false, chat: false }, vis: {}, bc: null, fps: 0 };
  const S = () => D.meta.strings;
  const cmdH = () => { const c = $('stCmdBar'); return c ? c.offsetHeight : 0; };
  const prompt = (t) => { const el = $('stMsg'); if (el) el.textContent = t || S()[57345] || 'Ready'; };
  const icon = (sheet, w, i) => `<i style="width:${w}px;height:16px;background-image:url(studio/tb_${sheet}.png);background-position:-${i * w}px 0"></i>`;
  const verbName = (id) => (VERBS[id] || []).find((n) => D.hooks.verb(n, false)) || null;
  const enabled = (id) => { const n = verbName(id); return !!n && (D.hooks.verb(n, false) & 2) !== 0; };
  const checked = (id) => { const n = verbName(id); return !!n && (D.hooks.verb(n, false) & 4) !== 0; };
  const hasExport = (n) => typeof D.mod['_' + n] === 'function';
  const histDo = (redo) => { const ok = D.mod._rbx_history_do(redo); if (!ok) prompt(D.hooks.lastErr() || 'Nothing to ' + (redo ? 'redo' : 'undo')); };
  // Page-side commands (file dialogs, docked panes, settings, Play Solo).
  const ACTIONS = {
    57600: () => D.hooks.newPlace(), 57601: () => D.hooks.openFile(), 57603: () => D.hooks.save(), 57604: () => D.hooks.save(), 32950: () => publishDialog(),
    32800: () => D.hooks.insertModelFile(), 32895: () => insertDialog(),
    33028: () => D.tc ? prompt('Play Solo is not available during Team Create (Save the place and open it to play)') : D.hooks.playSolo(), 32989: () => D.hooks.openSettings(), 57643: () => histDo(0), 57644: () => histDo(1),
    // Run toolbar: Play Solo is the page's document swap (spawn fallback included), and Reset
    // during that Play Solo returns to Edit — the engine Run/Reset verbs act on the edit doc
    // (no local player there), so in a Studio session they go through the page hooks instead.
    32966: () => D.tc ? prompt('Play Solo is not available during Team Create (Save the place and open it to play)') : (D.session ? D.hooks.playSolo() : D.hooks.verb('Run', true)),
    32968: () => (D.session && D.mode === 'play' && D.hooks.stopPlaySolo) ? D.hooks.stopPlaySolo() : D.hooks.verb('Reset', true),
    57664: () => alert('ROBLOX 2008 Studio (browser build)'),
    57634: () => copySel(false), 57635: () => copySel(true), 57637: () => pasteClip(),
    57602: () => D.tc ? (location.href = '/') : D.hooks.exitStudio(), 57665: () => D.tc ? (location.href = '/') : D.hooks.exitStudio(),
    33015: () => pasteClip(selId()), 32801: () => insertFromFile(selId()), 32805: () => saveSelection(), 33031: () => insertDialog(true),
    // Page additions (ids outside the RT_MENU range): the play page's Games / Settings modals, Team Create, Window > Reset Layout.
    39001: () => { const g = $('gOpen'); if (g) g.click(); }, 39002: () => D.hooks.openSettings(),
    39003: () => { if (window.__openMcpPanel) window.__openMcpPanel(); },   // MCP bridge panel (index.html)
    39010: () => tcShare(), 39011: () => tcDialog(), 39012: () => tcDialog(), 39013: () => tcCopy(), 39014: () => tcStop(), 39015: () => { location.href = '/'; },
    39020: () => dockReset(),
  };
  // Cut / Copy / Paste: the real CRobloxDoc commands go through the Windows clipboard; here the selection is written as
  // model XML (rbx_copy_selection) and Paste reads it back like Insert > Model (rbx_insert_model).
  const hasSel = () => D.mod._rbx_selection && D.mod.UTF8ToString(D.mod._rbx_selection()) !== '[]';
  function copySel(cut) {
    const xml = D.mod._rbx_copy_selection ? D.mod.UTF8ToString(D.mod._rbx_copy_selection()) : '';
    if (!xml) { prompt('Copy: ' + (D.hooks.lastErr() || 'nothing selected')); return; }
    D.clip = xml;
    if (cut) del();
    refresh();
  }
  const selId = () => { try { return JSON.parse(D.mod.UTF8ToString(D.mod._rbx_selection()))[0] || 0; } catch (e) { return 0; } };
  // Paste (3D view) or Paste Into (Explorer popup, RT_MENU 103: under the clicked instance).
  function insertXml(xml, into) {
    const ok = into && D.mod._rbx_insert_model_into ? D.hooks.withStr(xml, (p) => D.mod._rbx_insert_model_into(p, D.mod.lengthBytesUTF8(xml), into)) : D.hooks.insertModel(xml);
    if (!ok) prompt('Insert: ' + (D.hooks.lastErr() || 'failed'));
    if (into) D.expanded.add(into);
    D.last = {}; refresh();
  }
  function pasteClip(into) { if (D.clip) insertXml(D.clip, into); }
  function insertFromFile(into) {   // Insert Into from File...: an .rbxm/.rbxl under the selected instance
    const f = document.createElement('input'); f.type = 'file'; f.accept = '.rbxm,.rbxmx,.rbxl,.rbxlx,.xml';
    f.onchange = async () => { if (f.files[0]) insertXml(await f.files[0].text(), into); };
    f.click();
  }
  function saveSelection() {   // Save to File... (CRobloxDoc "Save the selection as a Model to a file"): download as .rbxm
    const xml = D.mod._rbx_copy_selection ? D.mod.UTF8ToString(D.mod._rbx_copy_selection()) : '';
    if (!xml) { prompt('Save to File: ' + (D.hooks.lastErr() || 'nothing selected')); return; }
    const a = document.createElement('a'); a.href = URL.createObjectURL(new Blob([xml], { type: 'application/xml' })); a.download = 'Model.rbxm'; a.click();
    setTimeout(() => URL.revokeObjectURL(a.href), 1000);
  }
  const state = (id) => id in ACTIONS ? (id === 57643 ? D.hist.undo !== null : id === 57644 ? D.hist.redo !== null : id === 57637 ? !!D.clip : id === 33015 ? !!D.clip && hasSel() : id === 57634 || id === 57635 || id === 32801 || id === 32805 ? hasSel() : true) : PANES[id] ? true : enabled(id);
  // Team Create: the 2008 edit verbs refuse on a NetworkClient (checkRunPermissions: clientIsPresent && !serverIsPresent ->
  // "Insufficinet permissions"), so Delete parents the selection to nil instead; the Replicator sends that like any edit.
  const lua = (s) => D.hooks.withStr(s, (p) => D.mod._rbx_exec_script(p));
  // Undo waypoint named after the verb (its doIt's recordCameraHistory), for the Lua stand-ins below.
  const tcWaypoint = (v) => hasExport('rbx_history_waypoint') && D.hooks.withStr(v, (p) => D.mod._rbx_history_waypoint(p));
  const del = () => D.tc ? (lua("for _, o in ipairs(game:GetService('Selection'):Get()) do o.Parent = nil end"), tcWaypoint('Delete')) : D.hooks.verb('Delete', true);
  // The other refused verbs, the same way: Lua on this client whose property writes / reparenting replicate. Bodies follow the
  // native doIts (DuplicateSelectionVerb, GroupSelectionVerb, UngroupSelectionVerb, RotateAxisCommand, Move{Up,Down}SelectionVerb,
  // SurfaceVisitors weld/snapInstance). Moves precompute every target CFrame first, so jointed parts (one rigid assembly) agree.
  const TC_LIB = `local sel = game:GetService('Selection'):Get()
local function isPart(o) local ok, v = pcall(function() return o.CFrame end) return ok and v ~= nil end   -- no IsA in 2008 Lua
local function parts(o, t) t = t or {} if isPart(o) then t[#t + 1] = o end for _, c in ipairs(o:GetChildren()) do parts(c, t) end return t end
local function box(list) local lo, hi for _, o in ipairs(list) do for _, p in ipairs(parts(o)) do local a, b = p.Position - p.Size / 2, p.Position + p.Size / 2
  lo = lo and Vector3.new(math.min(lo.x, a.x), math.min(lo.y, a.y), math.min(lo.z, a.z)) or a hi = hi and Vector3.new(math.max(hi.x, b.x), math.max(hi.y, b.y), math.max(hi.z, b.z)) or b end end return lo, hi end
local function move(f) local t = {} for _, o in ipairs(sel) do for _, p in ipairs(parts(o)) do t[p] = f(p.CFrame) end end for p, c in pairs(t) do p.CFrame = c end end
local function rot(r) local lo, hi = box(sel) if not lo then return end local c = CFrame.new((lo + hi) / 2) local m = c * r * c:inverse() move(function(cf) return m * cf end) end
local function surf(from, to) for _, o in ipairs(sel) do for _, p in ipairs(parts(o)) do for _, s in ipairs({'Top', 'Bottom', 'Left', 'Right', 'Front', 'Back'}) do if p[s .. 'Surface'] == from then p[s .. 'Surface'] = to end end end end end
`;
  const TC_LUA = {   // verb -> [Lua, reselect new children of the selection's parents]
    Duplicate: [`local lo, hi = box(sel) local h = lo and hi.y - lo.y or 0
for _, o in ipairs(sel) do local c = o:Clone() if c then for _, p in ipairs(parts(c)) do p.CFrame = p.CFrame + Vector3.new(0, h, 0) end c.Parent = o.Parent end end`, true],
    Group: [`if #sel > 0 then local m = Instance.new('Model') m.Parent = sel[1].Parent for _, o in ipairs(sel) do o.Parent = m end end`, true],
    UnGroup: [`for _, o in ipairs(sel) do if o.className == 'Model' then local p = o.Parent for _, c in ipairs(o:GetChildren()) do c.Parent = p end o.Parent = nil end end`, true],
    SelectionRotate: ['rot(CFrame.fromEulerAnglesXYZ(0, math.pi / 2, 0))'],
    // TiltSelectionVerb: matrixTiltQuadrant(camera yaw quadrant) - tilt toward the camera about its nearest horizontal axis
    SelectionTilt: [`local l = workspace.CurrentCamera.CoordinateFrame.lookVector
if math.abs(l.x) > math.abs(l.z) then rot(CFrame.fromEulerAnglesXYZ(0, 0, l.x > 0 and math.pi / 2 or -math.pi / 2)) else rot(CFrame.fromEulerAnglesXYZ(l.z > 0 and -math.pi / 2 or math.pi / 2, 0, 0)) end`],
    SelectionUpBrick: ['move(function(cf) return cf + Vector3.new(0, 1.2, 0) end)'],   // ponytail: plain offset, not MegaDragger::safeMoveNoDrop (no collision stop)
    SelectionUpPlate: ['move(function(cf) return cf + Vector3.new(0, 0.4, 0) end)'],
    SelectionDown: ['move(function(cf) return cf + Vector3.new(0, -1.2, 0) end)'],
    WeldSelection: ['surf(Enum.SurfaceType.Glue, Enum.SurfaceType.Weld)'],
    SnapSelection: ['surf(Enum.SurfaceType.Weld, Enum.SurfaceType.Studs)'],
  };
  const J = (p) => JSON.parse(ui(p));
  const wsId = () => (J(D.mod._rbx_tree_children(0)).find((c) => c.cls === 'Workspace') || {}).id;
  // Parent id of each selected instance (DFS from the Workspace, then the rest of the DataModel).
  function parentsOf(ids) {
    const want = new Set(ids), out = new Set(), seen = new Set();
    const walk = (id) => { if (seen.has(id) || !want.size) return; seen.add(id); for (const c of J(D.mod._rbx_tree_children(id))) { if (want.delete(c.id)) out.add(id); if (c.n) walk(c.id); } };
    walk(wsId() || 0); walk(0);
    return [...out];
  }
  const selectIds = (ids) => ids.forEach((id, k) => D.mod._rbx_select(id, k ? 1 : 0));
  function tcVerb(v) {
    if (v === 'SelectAll') { selectIds(J(D.mod._rbx_tree_children(wsId())).filter((c) => c.cls !== 'Camera').map((c) => c.id)); return; }
    const [body, reselect] = TC_LUA[v];
    const snap = reselect ? parentsOf(J(D.mod._rbx_selection())).map((p) => [p, new Set(J(D.mod._rbx_tree_children(p)).map((c) => c.id))]) : [];
    if (!lua(TC_LIB + body)) { prompt(v + ': ' + (D.hooks.lastErr() || 'failed')); return; }
    tcWaypoint(v);
    const fresh = snap.flatMap(([p, had]) => J(D.mod._rbx_tree_children(p)).filter((c) => !had.has(c.id)).map((c) => c.id));
    if (fresh.length) selectIds(fresh);
    D.last = {};
  }
  function run(id) {
    if (PANES[id]) { togglePane(PANES[id]); return; }
    if (id === 57632) { del(); D.hooks.canvasFocus(); return; }
    if (ACTIONS[id]) { ACTIONS[id](); return; }
    const v = verbName(id); if (v) D.tc && (TC_LUA[v] || v === 'SelectAll') ? tcVerb(v) : D.hooks.verb(v, true);
    D.hooks.canvasFocus();
  }
  // ---- docking: panes shrink the 3D viewport (the canvas is repositioned; the engine follows the canvas CSS size each frame)
  // Each tool window docks to a side (stacked in `order`) or floats; sizes and places persist in localStorage (studioDock).
  const PANE_EL = { toolbox: 'stToolbox', explorer: 'stExplorer', props: 'stProps', output: 'stOutput', chat: 'stChat' };
  const SIDE_EL = { left: 'stLeft', right: 'stRight', bottom: 'stBottom' };
  const DOCK0 = () => ({ panes: { toolbox: { side: 'left', order: 0 }, explorer: { side: 'right', order: 0 }, props: { side: 'right', order: 1 }, output: { side: 'bottom', order: 0 }, chat: { side: 'bottom', order: 1 } },
    size: { left: 200, right: 270, bottom: 130 } });
  D.dock = (() => { try { const d = JSON.parse(localStorage.getItem('studioDock')); const z = DOCK0(); if (d && d.panes && d.size) return { panes: { ...z.panes, ...d.panes }, size: { ...z.size, ...d.size } }; } catch (e) {} return DOCK0(); })();
  const dockSave = () => { try { localStorage.setItem('studioDock', JSON.stringify(D.dock)); } catch (e) {} };
  function dockReset() { D.dock = DOCK0(); try { localStorage.removeItem('studioDock'); } catch (e) {} layout(); D.last = {}; refresh(); }
  function layout() {
    const c = $('canvas'), st = $('studio');
    if (!D.on) { c.style.cssText = ''; return; }
    const cmdH = () => { const c = $('stCmdBar'); return c ? c.offsetHeight : 0; };
    const top = $('stTop').offsetHeight, bot = $('stStatus').offsetHeight + cmdH();
    const docked = (side) => Object.keys(PANE_EL).filter((p) => D.pane[p] && D.dock.panes[p].side === side).sort((a, b) => D.dock.panes[a].order - D.dock.panes[b].order);
    for (const p of Object.keys(PANE_EL)) {
      const el = $(PANE_EL[p]), d = D.dock.panes[p], fl = d.side === 'float';
      el.classList.toggle('hide', !D.pane[p]); el.classList.toggle('float', fl);
      if (fl) {
        if (el.parentNode !== st) st.appendChild(el);
        Object.assign(el.style, { left: d.x + 'px', top: d.y + 'px', width: d.w + 'px', height: d.h + 'px' });
        if (D.pane[p]) dlgClamp(el);
      } else el.style.cssText = '';
    }
    for (const side of Object.keys(SIDE_EL)) for (const p of docked(side)) $(SIDE_EL[side]).appendChild($(PANE_EL[p]));
    const lw = docked('left').length ? D.dock.size.left : 0, rw = docked('right').length ? D.dock.size.right : 0, bh = docked('bottom').length ? D.dock.size.bottom : 0;
    const set = (id, css) => Object.assign($(id).style, css);
    set('stRight', { display: rw ? 'flex' : 'none', top: top + 'px', bottom: bot + 'px', width: rw + 'px' });
    set('stLeft', { display: lw ? 'flex' : 'none', top: top + 'px', bottom: bot + 'px', width: lw + 'px' });
    set('stBottom', { display: bh ? 'flex' : 'none', left: lw + 'px', right: rw + 'px', bottom: bot + 'px', height: bh + 'px' });
    // Dark (glass) theme: panes float over the full-window 3D view, like the page menu; Classic docks and shrinks it.
    if (st.classList.contains('dark')) c.style.cssText = '';
    else c.style.cssText = `position:fixed;left:${lw}px;top:${top}px;width:${innerWidth - lw - rw}px;height:${innerHeight - top - bot - bh}px`;
    c.style.cursor = 'default';   // edit mode: the engine draws no cursor (and sets inline cursor:none); the OS arrow must show. Cleared with cssText when leaving edit mode (line above).
    st.dataset.l = lw;
    D.area = { left: lw, right: rw, top, bottom: bot + bh };
    if (D.script) Object.assign($('stScript').style, { left: lw + 'px', right: rw + 'px', top: top + 'px', bottom: bot + bh + 'px' });
  }
  // Drag a tool window by its caption: near the left / right / bottom edge it docks there (stacked by the drop point), elsewhere it
  // floats; #stDockHint shows where it will go. Side edges (.stGrip) resize the dock; floating windows resize from their corner.
  function dockWire(st) {
    const order = (a, b) => D.dock.panes[a].order - D.dock.panes[b].order;
    const drag = (e, mv, up) => { e.preventDefault(); const u = (m) => { removeEventListener('mousemove', mv); removeEventListener('mouseup', u); up(m); }; addEventListener('mousemove', mv); addEventListener('mouseup', u); };
    st.addEventListener('mousedown', (e) => {
      if (e.button) return;
      const grip = e.target.closest('.stGrip');
      if (grip) {
        const side = grip.dataset.grip;
        return drag(e, (m) => {
          const v = side === 'left' ? m.clientX : side === 'right' ? innerWidth - m.clientX : innerHeight - $('stStatus').offsetHeight - cmdH() - m.clientY;
          D.dock.size[side] = Math.round(Math.min(Math.max(side === 'bottom' ? 60 : 140, v), (side === 'bottom' ? innerHeight : innerWidth) * .6)); layout();
        }, () => dockSave());
      }
      const cap = e.target.closest('.stPane > .cap');
      if (!cap || e.target.closest('b')) return;
      const el = cap.parentNode, p = Object.keys(PANE_EL).find((k) => PANE_EL[k] === el.id); if (!p) return;
      const r0 = el.getBoundingClientRect(), dx = e.clientX - r0.left, dy = e.clientY - r0.top, hint = $('stDockHint');
      const top = $('stTop').offsetHeight, bot = innerHeight - $('stStatus').offsetHeight - cmdH();
      let drop = null;
      drag(e, (m) => {
        const x = m.clientX, y = m.clientY, E = 48, side = x < E ? 'left' : x > innerWidth - E ? 'right' : y > bot - E ? 'bottom' : null;
        let r;
        if (side) { const z = D.dock.size[side]; r = side === 'left' ? [0, top, z, bot - top] : side === 'right' ? [innerWidth - z, top, z, bot - top] : [0, bot - z, innerWidth, z]; drop = { side, at: side === 'bottom' ? x : y }; }
        else { r = [x - dx, y - dy, r0.width, r0.height]; drop = { side: 'float', x: r[0], y: r[1], w: r0.width, h: r0.height }; }
        Object.assign(hint.style, { display: 'block', left: r[0] + 'px', top: r[1] + 'px', width: r[2] + 'px', height: r[3] + 'px' });
      }, () => {
        hint.style.display = 'none';
        if (!drop) return;   // a click, not a drag
        const d = D.dock.panes;
        if (drop.side === 'float') d[p] = { side: 'float', order: 0, x: Math.round(drop.x), y: Math.round(drop.y), w: Math.round(Math.max(180, drop.w)), h: Math.round(Math.max(120, Math.min(drop.h, 420))) };
        else {
          const row = Object.keys(d).filter((k) => k !== p && D.pane[k] && d[k].side === drop.side).sort(order);
          const at = row.filter((k) => { const b = $(PANE_EL[k]).getBoundingClientRect(); return (drop.side === 'bottom' ? b.left + b.width / 2 : b.top + b.height / 2) < drop.at; }).length;
          row.splice(at, 0, p); row.forEach((k, i) => { d[k] = { side: drop.side, order: i }; });
        }
        dockSave(); layout(); D.last = {}; refresh();
      });
    });
    addEventListener('mouseup', () => {   // floating windows: keep the size the CSS resize corner left
      let ch = false;
      for (const p of Object.keys(PANE_EL)) { const d = D.dock.panes[p], el = $(PANE_EL[p]); if (d.side === 'float' && D.pane[p] && (d.w !== el.offsetWidth || d.h !== el.offsetHeight)) { d.w = el.offsetWidth; d.h = el.offsetHeight; ch = true; } }
      if (ch) { dockSave(); layout(); }
    });
  }
  function togglePane(p) { D.pane[p] = !D.pane[p]; layout(); D.last = {}; refresh(); }

  // ---- menus (rebuilt on open so enabled/checked/Undo captions are current)
  function menuHtml(items) {
    return items.map((i) => {
      if (i.sep) return '<div class="hr"></div>';
      let [label, key] = i.t.split('\t');
      if (i.id === 57643 || i.id === 57644) {   // CRobloxDoc::handle_453750/453990: caption "&Undo %s\tCtrl+Z"
        const nm = i.id === 57643 ? D.hist.undo : D.hist.redo;
        [label, key] = S()[i.id === 57643 ? 130 : 131].replace('%s', nm || '').split('\t');
      }
      const text = esc(label).replace(/&amp;(.)/, '<u>$1</u>').replace(/&amp;/g, '');
      if (i.sub) return `<div class="it sub"><span>${text}</span><div class="stPopup sp">${menuHtml(i.sub)}</div></div>`;
      const chk = (PANES[i.id] && D.pane[PANES[i.id]]) || (VERBS[i.id] && checked(i.id));
      return `<div class="it${state(i.id) ? '' : ' dis'}${chk ? ' chk' : ''}" data-cmd="${i.id}" data-tip="${esc(i.id === 33022 ? 'Toolbox is not available yet' : i.tip || '')}"><span>${text}</span><span>${esc(key || '')}</span></div>`;
    }).join('');
  }
  // RT_MENU 128 plus the page's items: File > Games / Settings, Window > Reset Layout, and a Team Create menu after Help.
  function menus() {
    const add = (m, after, items) => { const k = m.sub.findIndex((i) => i.id === after); m.sub.splice(k < 0 ? m.sub.length : k + 1, 0, ...items); };
    const out = D.menu.menu.map((m) => ({ ...m, sub: [...(m.sub || [])] }));
    const top = (re) => out.find((m) => re.test(m.t.replace('&', '')));
    if (top(/^Window/)) add(top(/^Window/), -1, [{ sep: 1 }, ...(D.tc ? [{ t: 'Team Create &Chat', id: 39021, tip: 'Chat with the other editors' }] : []), { t: '&Reset Layout', id: 39020, tip: 'Dock the Explorer, Properties and Output windows where they started' }]);
    const t = D.tc, names = t ? tcPeople().map((p) => p.n) : [];
    out.push({ t: 'Team &Create', sub: !t ? [{ t: '&Share This Place', id: 39010, tip: 'Upload this place and start a Team Create session' },
      { t: '&Join with Key...', id: 39011, tip: 'Join a shared place with its invite key or link' }]
      : [{ t: '&Invite...', id: 39012, tip: 'Show the invite key and link' }, { t: '&Copy Invite Link', id: 39013, tip: 'Copy the invite link' },
        { t: 'Team Create &Chat', id: 39021, tip: 'Chat with the other editors' },
        { sep: 1 }, ...names.map((n) => ({ t: n, id: 0, tip: 'Editing this place' })), { sep: 1 },
        t.isHost && !t.ended ? { t: '&Stop Sharing', id: 39014, tip: 'End the session for everyone' } : { t: '&Leave', id: 39015, tip: 'Leave the shared place' }] });
    // Direct entries (no dropdown): the play page's Settings and Games modals.
    out.push({ t: 'Se&ttings', id: 39002, tip: 'Open the settings' }, { t: '&Games', id: 39001, tip: 'Browse games' }, { t: '&MCP', id: 39003, tip: 'MCP bridge: drive Studio from your AI client' });
    return out;
  }
  function build() {
    const bar = $('stMenu');
    bar.innerHTML = menus().map((m, k) => m.id ? `<span data-cmd="${m.id}" data-tip="${esc(m.tip)}">${esc(m.t).replace(/&amp;(.)/, '<u>$1</u>')}</span>`
      : `<span data-top="${k}">${esc(m.t).replace(/&amp;(.)/, '<u>$1</u>')}<div class="stPopup"></div></span>`).join('');
    const sheets = { standard: 15, tools: 16, run: 16, camera: 16 };
    $('stTools').innerHTML = Object.keys(sheets).map((name) => {
      let n = 0;
      return '<div class="stBar">' + D.menu.toolbars[name].map((b) => b.sep ? '<div class="stSep"></div>' :
        `<div class="stBtn" data-cmd="${b.id}" data-tip="${esc(b.tip || '')}" title="${esc(b.tt || b.tip || '')}">${icon(name, sheets[name], n++)}</div>`).join('') + '</div>';
    }).join('');
  }
  const closeMenus = () => document.querySelectorAll('#stMenu > span.open').forEach((e) => e.classList.remove('open'));
  function openMenu(top) { closeMenus(); if (!top.dataset.top) return; top.querySelector('.stPopup').innerHTML = menuHtml(menus()[+top.dataset.top].sub); top.classList.add('open');
    const pop = top.querySelector('.stPopup'), over = pop.getBoundingClientRect().right - innerWidth;   // keep the dropdown inside the window
    if (over > 0) pop.style.left = -1 - over - 2 + 'px'; else pop.style.left = '';
  }

  // ---- Explorer: CRobloxTreeCtrl rules (visibility = ReflectionMetadata ExplorerOrder >= 0 via Classes::lookup(descriptor, recursive),
  // order = ExplorerOrder then name, image = Metadata::Class::getImageIndex).
  const meta = (chain) => { for (const c of chain || []) if (D.meta.classes[c]) return D.meta.classes[c]; return null; };
  const orderOf = (chain) => { const m = meta(chain); return m && m.o !== undefined ? m.o : -1; };
  const imageOf = (chain) => { const m = meta(chain); return m && m.i !== undefined ? Math.max(m.i, 0) : 0; };
  const ui = (p) => D.mod.UTF8ToString(p);
  const kids = (id) => JSON.parse(ui(D.mod._rbx_tree_children(id))).filter((c) => orderOf(c.chain) >= 0)
    .sort((a, b) => orderOf(a.chain) - orderOf(b.chain) || (a.name.toLowerCase() < b.name.toLowerCase() ? -1 : a.name.toLowerCase() > b.name.toLowerCase() ? 1 : 0));
  const hasKids = (c) => { if (!c.n) return false; const k = c.id + ':' + c.n; return k in D.vis ? D.vis[k] : (D.vis[k] = kids(c.id).length > 0); };
  const exIcon = (i) => `<i class="ic" style="background-position:-${i * 16}px 0"></i>`;
  function refreshExplorer() {
    if (!D.pane.explorer) return;
    const rows = [];
    const walk = (id, depth) => {
      for (const c of kids(id)) {
        const open = D.expanded.has(c.id), hk = hasKids(c);
        rows.push(`<div class="node${c.sel ? ' sel' : ''}" data-id="${c.id}" data-k="${esc((c.chain || []).join(' '))}" style="padding-left:${depth * 16 + 2}px"><span class="tw">${hk ? (open ? '&minus;' : '+') : ''}</span>${exIcon(imageOf(c.chain))}${esc(c.name)}</div>`);
        if (hk && open) walk(c.id, depth + 1);
      }
    };
    walk(0, 0);
    const html = rows.join('');
    if (html !== D.last.tree) { $('stExTree').innerHTML = html; D.last.tree = html; }
  }

  // ---- Properties: CPropGrid.addProperty rules (owner class order, categories in first-seen order; bool = checkbox item (XBoolItem),
  // enum = combo, BrickColor = swatch + name combo, read-only greyed).
  const num = (s) => /^-?[\d.]+(e[-+]?\d+)?$/i.test(s.trim()) ? String(Math.abs(+s) < 1e-4 ? 0 : +(+s).toPrecision(6)) : s;   // display only: trims float noise
  const fmt = (p) => p.t === 'Vector3' || p.t === 'Color3' ? p.v.split(',').map(num).join(', ') : /^(float|double|int)$/.test(p.t) ? num(p.v) : p.v;
  function bcPalette() { if (!D.bc) D.bc = hasExport('rbx_brickcolors') ? JSON.parse(ui(D.mod._rbx_brickcolors())) : []; return D.bc; }
  function cell(p, id) {
    const a = `data-id="${id}" data-prop="${esc(p.n)}"`, v = fmt(p);
    if (p.ro) return `<td class="v ro">${esc(v)}</td>`;
    if (/^bool/i.test(p.t)) return `<td class="v"><label><input type="checkbox" ${a}${p.v === 'true' ? ' checked' : ''}>${p.v === 'true' ? 'True' : 'False'}</label></td>`;
    if (p.e) return `<td class="v"><select ${a}>${p.e.map((o) => `<option${o === p.v ? ' selected' : ''}>${esc(o)}</option>`).join('')}</select></td>`;
    if (p.bc !== undefined) {
      const c = bcPalette().find((b) => b.n === p.bc);
      return `<td class="v bc" ${a}><i style="background:rgb(${c ? c.rgb : '128,128,128'})"></i>${esc(p.v)}<b>&#9662;</b></td>`;
    }
    return `<td class="v"><input type="text" ${a} value="${esc(v)}"></td>`;
  }
  function refreshProps(sel, chain) {
    if (!D.pane.props) return;
    const grid = $('stPropGrid');
    if (document.activeElement && grid.contains(document.activeElement)) return;
    const raw = sel.length ? ui(D.mod._rbx_props(sel[0])) : '[]';
    const key = sel[0] + raw + D.alpha + [...D.collapsed];
    if (key === D.last.props) return;
    D.last.props = key;
    const seen = new Set(), list = [];
    for (const p of JSON.parse(raw)) { if (seen.has(p.n) || (p.t === 'CoordinateFrame' && !p.v)) continue; seen.add(p.n); list.push(p); }
    const rank = (p) => { const k = (chain || []).indexOf(p.o); return k < 0 ? 999 : -k; };   // base class first, like CPropGrid::rebuild(root -> derived)
    let out = '';
    if (D.alpha) list.sort((a, b) => a.n.toLowerCase() < b.n.toLowerCase() ? -1 : 1), out = list.map((p) => `<tr class="pr"><td class="k">${esc(p.n)}</td>${cell(p, sel[0])}</tr>`).join('');
    else {
      list.sort((a, b) => rank(a) - rank(b));
      const cats = [];
      for (const p of list) { const c = p.c || 'Data'; let g = cats.find((x) => x.c === c); if (!g) cats.push(g = { c, ps: [] }); g.ps.push(p); }
      out = cats.map((g) => `<tr class="cat" data-cat="${esc(g.c)}"><td colspan="2"><span class="tw">${D.collapsed.has(g.c) ? '+' : '&minus;'}</span>${esc(g.c)}</td></tr>` +
        (D.collapsed.has(g.c) ? '' : g.ps.map((p) => `<tr class="pr"><td class="k">${esc(p.n)}</td>${cell(p, sel[0])}</tr>`).join(''))).join('');
    }
    grid.innerHTML = out || '<tr><td colspan="2" class="none"></td></tr>';
  }
  function setProp(id, name, value) {
    // Team Create: a Message/Hint's Text is refused from a client like the object itself; the edit server sets it (POST /tc).
    if (D.tc && name === 'Text' && D.mod._rbx_get_prop && /^(Message|Hint)$/.test(D.hooks.withStr('className', (p) => ui(D.mod._rbx_get_prop(id, p))))) {
      const path = pathOf(id);
      if (path) tcPost({ op: 'text', path, value }).then(() => { D.last.props = null; }, (e) => note('Could not set Text: ' + e.message));
      return;
    }
    const ok = D.hooks.withStr(name, (pn) => D.hooks.withStr(value, (pv) => D.mod._rbx_set_prop(id, pn, pv)));
    prompt(ok ? '' : 'Could not set ' + name + ': ' + (D.hooks.lastErr() || 'rejected'));
    D.last.props = null; refresh();
  }
  function bcPopup(td) {
    const pop = $('stBcPop'), r = td.getBoundingClientRect();
    pop.innerHTML = bcPalette().map((b) => `<i data-n="${esc(b.name)}" title="${esc(b.name)}" style="background:rgb(${b.rgb})"></i>`).join('');
    pop.style.cssText = `display:grid;left:${Math.min(r.left, innerWidth - 230)}px;top:${r.bottom}px`;
    pop.dataset.id = td.dataset.id; pop.dataset.prop = td.dataset.prop;
  }
  // ---- dialogs: every Studio dialog (.stDlg) opens centred, drags by its caption and stays on screen.
  function dlgShow(el) {
    el.style.display = 'flex';
    if (!el.dataset.placed) { el.dataset.placed = 1; el.style.left = Math.max(0, (innerWidth - el.offsetWidth) / 2) + 'px'; el.style.top = Math.max(0, (innerHeight - el.offsetHeight) / 2) + 'px'; }
    dlgClamp(el);
  }
  function dlgClamp(el) {
    el.style.left = Math.min(Math.max(0, el.offsetLeft), Math.max(0, innerWidth - el.offsetWidth)) + 'px';
    const top = Math.max(0, ...[...document.querySelectorAll('#stTop, #stTop .stBar')].map((b) => b.getBoundingClientRect().bottom));   // never under the menu bar/toolbars (#stTop stacks above dialogs)
    el.style.top = Math.max(top, Math.min(el.offsetTop, innerHeight - el.offsetHeight)) + 'px';
  }
  function dlgWire(st) {
    st.addEventListener('mousedown', (e) => {
      const cap = e.target.closest('.stDlg > .cap'); if (!cap || e.target.closest('[data-x]') || e.button) return;
      const el = cap.parentNode, dx = e.clientX - el.offsetLeft, dy = e.clientY - el.offsetTop;
      const mv = (m) => { el.style.left = m.clientX - dx + 'px'; el.style.top = m.clientY - dy + 'px'; dlgClamp(el); };
      const up = () => { removeEventListener('mousemove', mv); removeEventListener('mouseup', up); };
      addEventListener('mousemove', mv); addEventListener('mouseup', up); e.preventDefault();
    });
    st.addEventListener('mouseover', (e) => {   // submenu flyouts: flip left / shift up when they would leave the window
      const it = e.target.closest('.it.sub'), sp = it && it.querySelector(':scope > .sp'); if (!sp) return;
      sp.style.left = sp.style.top = ''; const b = sp.getBoundingClientRect();
      if (b.right > innerWidth || b.bottom > innerHeight) {   // placed by window coordinates: left of the parent row if it fits, else tucked against the right edge
        const pr = it.getBoundingClientRect(), x = b.right > innerWidth ? (pr.left - b.width >= 0 ? pr.left - b.width : Math.max(0, innerWidth - b.width)) : b.left;
        sp.style.left = x - pr.left + 'px'; sp.style.top = Math.max(0, Math.min(b.top, innerHeight - b.height)) - pr.top + 'px';   // the row is the flyout's offset parent
      }
    });
    st.addEventListener('click', (e) => { const x = e.target.closest('.stDlg [data-x]'); if (x) x.closest('.stDlg').style.display = 'none'; });
    addEventListener('resize', () => document.querySelectorAll('#studio .stDlg').forEach((el) => el.style.display !== 'none' && el.style.display && dlgClamp(el)));
  }
  // ---- Insert > Object / Service (CInsertObjectDialog::addClasses 004202b0): the engine lists the classes its factory creates whose
  // instance->canSetParent(target) holds (target = the one selected instance, else the Workspace; Service: Service subclasses),
  // rbx_insertable; ReflectionMetadata then drops classes with no entry, Browsable=false or Deprecated (AuthoringSettings
  // showDepricatedObjects false); Preliminary ones stay (showPreliminaryObjects true) in italics, as CClassTreeView draws them.
  // LV_VIEW_LIST: small icons in columns, sorted by class name.
  function insertDialog(service) {
    const sel = J(D.mod._rbx_selection()), target = service ? 0 : sel.length === 1 ? sel[0] : sel.length ? 0 : wsId();
    if (!service && !target) { prompt('InsertObject: Target Instance is NULL'); return; }
    const m = D.meta.classes;
    const all = hasExport('rbx_insertable') ? J(D.mod._rbx_insertable(target)) : Object.keys(m).filter((c) => (m[c].o ?? -1) >= 0);
    const names = all.filter((c) => m[c] && !m[c].nb && !m[c].d).sort((a, b) => a.toLowerCase() < b.toLowerCase() ? -1 : 1);
    const dlg = $('stInsert');
    dlg.dataset.service = service ? 1 : '';
    dlg.innerHTML = `<div class="cap"><span>${service ? 'Insert Service' : 'Insert Object'}</span><b data-x title="Close">&times;</b></div><div class="lst">` +
      names.map((c) => `<div data-c="${c}"${m[c].p ? ' class="pre"' : ''}>${exIcon(m[c].i || 0)}${c}</div>`).join('') +
      '</div><div class="bt"><button data-ok>OK</button><button data-cancel>Cancel</button></div>';
    dlg.dataset.sel = ''; dlgShow(dlg);
  }
  const insertPicked = (c) => { $('stInsert').style.display = 'none'; if ($('stInsert').dataset.service) lua(`pcall(function() game:GetService(${JSON.stringify(c)}) end)`); else insertObj(c); D.last = {}; };

  // ---- refresh loop
  function refresh() {
    if (!D.on || !D.menu) return;
    D.vis = Object.keys(D.vis).length > 4000 ? {} : D.vis;
    refreshExplorer();
    const sel = JSON.parse(ui(D.mod._rbx_selection()));
    let chain = null;
    if (sel.length) { const find = (id, d) => { for (const c of JSON.parse(ui(D.mod._rbx_tree_children(id)))) { if (c.id === sel[0]) return c.chain; if (d < 8 && c.n) { const r = find(c.id, d + 1); if (r) return r; } } return null; }; chain = D.last.chain && D.last.chainId === sel[0] ? D.last.chain : find(0, 0); D.last.chain = chain; D.last.chainId = sel[0]; }
    refreshProps(sel, chain);
    if (hasExport('rbx_history_info')) { const h = JSON.parse(ui(D.mod._rbx_history_info())); D.hist = { undo: h.undo, redo: h.redo }; }
    document.querySelectorAll('#stTools .stBtn').forEach((b) => { const id = +b.dataset.cmd; b.classList.toggle('dis', !state(id)); b.classList.toggle('on', checked(id)); });
    renderOutput();
  }
  let outN = -1;
  function renderOutput() {
    const buf = window.__outBuf; if (!D.pane.output || !buf || outN === buf.length) return;
    outN = buf.length; const el = $('stOutLog'), end = el.scrollTop + el.clientHeight >= el.scrollHeight - 4;
    el.innerHTML = buf.slice(-300).map((e) => `<div class="${e.k}">${esc(e.m)}</div>`).join('');
    if (end) el.scrollTop = el.scrollHeight;
  }
  // ---- input wiring
  const ACCEL = {};
  function key(e) {   // RT_ACCELERATOR 128: FVIRTKEY 1, FSHIFT 4, FCONTROL 8, FALT 0x10
    if (!D.on || e.target.closest('input,select,textarea')) return;
    const f = (e.shiftKey ? 4 : 0) | (e.ctrlKey ? 8 : 0) | (e.altKey ? 16 : 0), id = ACCEL[(f << 16) | e.keyCode];
    if (id && state(id)) { e.preventDefault(); e.stopPropagation(); run(id); }
  }
  function wire() {
    const st = $('studio');
    for (const a of D.meta.accel) ACCEL[((a.f & 0x1c) << 16) | a.k] = a.id;
    window.addEventListener('keydown', key, true);
    window.addEventListener('resize', layout);
    st.addEventListener('click', (e) => {
      const top = e.target.closest('#stMenu > span'), cmd = e.target.closest('[data-cmd]');
      if (cmd && !cmd.classList.contains('dis')) { closeMenus(); run(+cmd.dataset.cmd); refresh(); return; }
      if (top && !e.target.closest('.stPopup')) { const o = top.classList.contains('open'); closeMenus(); if (!o) openMenu(top); }
      else if (!e.target.closest('.stPopup')) closeMenus();
      const x = e.target.closest('[data-close]'); if (x) togglePane(x.dataset.close);
      const srt = e.target.closest('[data-sort]'); if (srt) { D.alpha = srt.dataset.sort === 'alpha'; srt.parentNode.querySelectorAll('b').forEach((b) => b.classList.toggle('on', b === srt)); refresh(); }
    });
    st.addEventListener('mouseover', (e) => {   // status-bar prompt (string table, text before \n) / open-menu hover switching
      const t = e.target.closest('[data-tip]'); prompt(t ? t.dataset.tip : '');
      const top = e.target.closest('#stMenu > span');
      if (top && !top.classList.contains('open') && document.querySelector('#stMenu > span.open')) openMenu(top);
    });
    document.addEventListener('mousedown', (e) => {
      if (!e.target.closest('#stMenu')) closeMenus();
      if (!e.target.closest('#stBcPop,.bc')) $('stBcPop').style.display = 'none';
    });
    st.addEventListener('keydown', (e) => e.stopPropagation()); st.addEventListener('keyup', (e) => e.stopPropagation());
    $('stExTree').addEventListener('click', (e) => {
      const node = e.target.closest('.node'); if (!node) return;
      const id = +node.dataset.id;
      if (e.target.classList.contains('tw')) D.expanded.has(id) ? D.expanded.delete(id) : D.expanded.add(id);
      else if (id) D.mod._rbx_select(id, e.ctrlKey ? 1 : 0);
      refresh(); D.hooks.canvasFocus();
    });
    // Right-click: select the row (keep a multi-selection that contains it) and open the edit commands as a popup.
    $('stExTree').addEventListener('contextmenu', (e) => {
      e.preventDefault();
      const node = e.target.closest('.node');
      if (node && !node.classList.contains('sel') && +node.dataset.id) { D.mod._rbx_select(+node.dataset.id, 0); refresh(); }
      // RT_MENU 103 "Selection" (menu.json ctx): Cut, Copy, Paste Into, Group, Ungroup, Insert Into from File, Save to File, Save to Roblox.
      const pop = $('stCtx');
      pop.innerHTML = (D.menu.ctx || []).map((i) => {
        if (i.sep) return '<div class="hr"></div>';
        const [label, key] = i.t.replace(/&(.)/g, '$1').split('	');
        return `<div class="it${state(i.id) ? '' : ' dis'}" data-id="${i.id}" title="${esc(i.tip || '')}"><span>${esc(label)}</span><span>${esc(key || '')}</span></div>`;
      }).join('');
      pop.style.display = 'block';
      pop.style.left = Math.min(e.clientX, innerWidth - pop.offsetWidth - 4) + 'px';
      pop.style.top = Math.min(e.clientY, innerHeight - pop.offsetHeight - 4) + 'px';
    });
    $('stCtx').addEventListener('click', (e) => { const it = e.target.closest('.it'); $('stCtx').style.display = 'none'; if (it && !it.classList.contains('dis')) run(+it.dataset.id); });
    window.addEventListener('mousedown', (e) => { if (!e.target.closest('#stCtx')) $('stCtx').style.display = 'none'; }, true);
    $('stExTree').addEventListener('dblclick', (e) => {
      const node = e.target.closest('.node'); if (!node) return; const id = +node.dataset.id;
      if (e.target.classList.contains('tw')) return;
      if (/\b(Script|LocalScript|CoreScript)\b/.test(node.dataset.k || '')) { openScript(id, node.textContent); return; }
      D.expanded.has(id) ? D.expanded.delete(id) : D.expanded.add(id); refresh();
    });
    const grid = $('stPropGrid');
    grid.addEventListener('change', (e) => {
      const el = e.target.closest('[data-prop]'); if (!el) return;
      setProp(+el.dataset.id, el.dataset.prop, el.type === 'checkbox' ? String(el.checked) : el.value);
      el.blur(); D.hooks.canvasFocus();   // give WASD / right-drag camera control back to the game
    });
    grid.addEventListener('click', (e) => {
      const cat = e.target.closest('tr.cat'); if (cat) { const c = cat.dataset.cat; D.collapsed.has(c) ? D.collapsed.delete(c) : D.collapsed.add(c); refresh(); return; }
      const bc = e.target.closest('td.bc'); if (bc) bcPopup(bc);
    });
    $('stBcPop').addEventListener('click', (e) => {
      const i = e.target.closest('i'); if (!i) return;
      const pop = $('stBcPop'); pop.style.display = 'none'; setProp(+pop.dataset.id, pop.dataset.prop, i.dataset.n);
    });
    $('stInsert').addEventListener('click', (e) => {
      const dlg = $('stInsert'), row = e.target.closest('[data-c]');
      if (row) { dlg.dataset.sel = row.dataset.c; dlg.querySelectorAll('.lst div').forEach((d) => d.classList.toggle('sel', d === row)); }
      if (e.target.closest('[data-cancel]')) dlg.style.display = 'none';
      if (e.target.closest('[data-ok]') && dlg.dataset.sel) insertPicked(dlg.dataset.sel);
    });
    $('stInsert').addEventListener('dblclick', (e) => { const row = e.target.closest('[data-c]'); if (row) insertPicked(row.dataset.c); });
    dlgWire(st); dockWire(st);
    $('stChatIn').addEventListener('keydown', (e) => { if (e.key === 'Enter') { e.preventDefault(); chatSend(); } });
    // Toolbox pane (stand-in: the real one is the web page /IDE/ClientToolbox.aspx): double-click a class to insert it.
    $('stToolbox').addEventListener('dblclick', (e) => { const row = e.target.closest('[data-c]'); if (row) insertObj(row.dataset.c); });
  }

  // ---- Script view (2008 Studio opens a Script as a document tab in a Scintilla editor with the Lua lexer: line-number
  // margin, SciTE Lua colours). Browser stand-in: a textarea over a highlighted <pre>; Ctrl+S / closing writes Source back.
  const LUA_RE = /(--\[(=*)\[[\s\S]*?(?:\]\2\]|$)|--[^\n]*)|("(?:\\.|[^"\\\n])*"?|'(?:\\.|[^'\\\n])*'?|\[(=*)\[[\s\S]*?(?:\]\5\]|$))|(\b0[xX][\da-fA-F]+\b|\b\d+(?:\.\d+)?(?:[eE][+-]?\d+)?\b)|\b(and|break|do|else|elseif|end|false|for|function|if|in|local|nil|not|or|repeat|return|then|true|until|while)\b/g;
  const luaHtml = (src) => {
    let out = '', i = 0;
    src.replace(LUA_RE, (m, cm, _e, str, _e2, num, kw, at) => {
      out += esc(src.slice(i, at)); i = at + m.length;
      out += `<span class="${cm ? 'c' : str ? 's' : num ? 'n' : 'k'}">${esc(m)}</span>`;
      return m;
    });
    return out + esc(src.slice(i)) + '\n';
  };
  function openScript(id, name) {
    if (D.script && D.script.dirty) saveScript();
    const src = D.mod._rbx_get_prop ? D.hooks.withStr('Source', (p) => D.mod.UTF8ToString(D.mod._rbx_get_prop(id, p))) : '';
    // The page's compatibility prelude (index.html compatScripts) is glued onto line 1: hide it while editing.
    const pre = window.__scriptPrelude || '', hasPre = !!pre && src.startsWith(pre);
    D.script = { id, name, dirty: false, pre: hasPre ? pre : '' };
    const el = $('stScript');
    el.innerHTML = `<div class="tab"><span>Script - ${esc(name)}</span><b title="Close">&times;</b></div>
      <div class="ed"><div class="gut"></div><div class="wrap"><pre class="hl"></pre><textarea spellcheck="false" wrap="off"></textarea></div></div>`;
    el.style.display = 'flex'; layout();
    const ta = el.querySelector('textarea'), hl = el.querySelector('.hl'), gut = el.querySelector('.gut');
    const paint = () => {
      hl.innerHTML = luaHtml(ta.value);
      const n = ta.value.split('\n').length; if (gut.childElementCount !== n) gut.innerHTML = Array.from({ length: n }, (_, k) => `<div>${k + 1}</div>`).join('');
    };
    const sync = () => { hl.style.transform = `translate(${-ta.scrollLeft}px,${-ta.scrollTop}px)`; gut.style.transform = `translateY(${-ta.scrollTop}px)`; };
    ta.value = hasPre ? src.slice(pre.length) : src; paint(); ta.focus(); ta.setSelectionRange(0, 0);
    ta.addEventListener('input', () => { D.script.dirty = true; el.querySelector('.tab span').textContent = 'Script - ' + name + ' *'; paint(); sync(); });
    ta.addEventListener('scroll', sync);
    ta.addEventListener('keydown', (e) => {
      if (e.key === 'Tab') { e.preventDefault(); document.execCommand('insertText', false, '\t'); }
      else if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === 's') { e.preventDefault(); saveScript(); }
    });
    el.querySelector('.tab b').addEventListener('click', closeScript);
  }
  function saveScript() {
    const s = D.script; if (!s) return;
    setProp(s.id, 'Source', s.pre + $('stScript').querySelector('textarea').value);
    s.dirty = false; $('stScript').querySelector('.tab span').textContent = 'Script - ' + s.name;
  }
  function closeScript() {
    if (D.script && D.script.dirty) saveScript();
    D.script = null; $('stScript').style.display = 'none'; $('stScript').innerHTML = ''; D.hooks.canvasFocus();
  }
  // ---- Team Create: the shared place lives in an edit-mode game server (mp_server.cjs --mode edit, started by serve.py with a
  // random invite key); every editor is a 2008 NetworkClient and the Replicator carries the edits. Share uploads the current
  // document, starts the session and reopens the page as ?studio=<key> (the join path in index.html).
  const uid = () => (window.__uid && window.__uid()) || '';
  const myName = () => { try { return JSON.parse(localStorage.getItem('rc2008.avatar')).name || 'Player'; } catch (e) { return 'Player'; } };
  const post = (url, body) => fetch(url, { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) })
    .then(async (r) => { const j = await r.json().catch(() => ({})); if (!r.ok) throw new Error(j.error || 'HTTP ' + r.status); return j; });
  async function publishDialog() {
    const dlg = $('stPubDlg'), body = $('stPubPop');
    if (!dlg || !body) return;
    body.innerHTML = '<div class="row">Loading your places...</div>';
    dlgShow(dlg);
    const me = uid();
    const list = await fetch('/uploads', { headers: { 'X-Uid': me }, cache: 'no-store' }).then((r) => r.ok ? r.json() : []).catch(() => []);
    const mine = list.filter((u) => u && u.uid === me);
    const routeArg = window.__route && window.__route.kind === 'studio' ? window.__route.arg : '';
    const curSlug = routeArg && window.__keyOf ? (window.__keyOf[routeArg] || routeArg) : routeArg;
    const curFile = curSlug ? 'games/' + curSlug + '.rbxl' : '';
    const curMatch = mine.find((u) => u.file === curFile);
    body.innerHTML = `
      <div style="display:flex;flex-direction:column;gap:8px;min-width:300px;padding:4px">
        <label style="display:flex;flex-direction:column;gap:3px;font-size:12px">Target place
          <select id="stPubTarget" style="padding:4px">
            <option value="">+ Publish as new place</option>
            ${mine.map((u) => `<option value="${esc(u.file)}"${curMatch && curMatch.file === u.file ? ' selected' : ''}>Update: ${esc(u.title)}</option>`).join('')}
          </select>
        </label>
        <label style="display:flex;flex-direction:column;gap:3px;font-size:12px">Name
          <input id="stPubName" maxlength="60" style="padding:4px" placeholder="Place name">
        </label>
        <label style="display:flex;flex-direction:column;gap:3px;font-size:12px">Description
          <textarea id="stPubDesc" maxlength="500" rows="3" style="padding:4px;resize:vertical" placeholder="Optional description"></textarea>
        </label>
        <div id="stPubMsg" style="font-size:12px;min-height:16px"></div>
        <div style="display:flex;gap:6px;justify-content:flex-end">
          <button id="stPubGo" type="button" class="tcMain">Save to My Places</button>
          <button id="stPubClose" type="button">Close</button>
        </div>
      </div>`;
    const sel = $('stPubTarget'), nm = $('stPubName'), ds = $('stPubDesc'), msg = $('stPubMsg'), go = $('stPubGo');
    const syncFields = () => {
      const u = mine.find((x) => x.file === sel.value);
      nm.value = u ? u.title : (window.__gameTitle || 'My Place');
      ds.value = u ? (u.description || '') : '';
      go.textContent = u ? 'Update Place' : 'Publish New Place';
    };
    sel.onchange = syncFields;
    syncFields();
    $('stPubClose').onclick = () => { dlg.style.display = 'none'; };
    go.onclick = async () => {
      const title = nm.value.trim();
      if (!title) { msg.style.color = '#f66'; msg.textContent = 'Enter a place name'; return; }
      const xml = window.__studio && window.__studio.savePlace();
      if (!xml) { msg.style.color = '#f66'; msg.textContent = 'Could not serialize place: ' + (D.hooks.lastErr() || 'empty'); return; }
      go.disabled = true; msg.style.color = ''; msg.textContent = 'Uploading...';
      try {
        const target = sel.value;
        const url = target
          ? '/upload/replace?uid=' + encodeURIComponent(me) + '&game=' + encodeURIComponent(target)
          : '/upload?uid=' + encodeURIComponent(me) + '&title=' + encodeURIComponent(title);
        const up = await fetch(url, { method: 'POST', body: xml }).then(async (r) => {
          const j = await r.json().catch(() => ({})); if (!r.ok) throw new Error(j.error || 'HTTP ' + r.status); return j;
        });
        const file = target || up.file;
        const ed = await post('/game/edit', { uid: me, game: file, title, description: ds.value }).catch(() => null);
        const saved = ed || up;
        if (window.__games) {
          const idx = window.__games.findIndex((x) => x.file === file);
          if (idx >= 0) Object.assign(window.__games[idx], saved); else window.__games.push(saved);
          if (window.__gamesRender) window.__gamesRender();
        }
        const key = file.replace(/^games\//, '').replace(/\.rbxl$/, '');
        const playHref = window.__gameUrl ? window.__gameUrl('solo', key) : ('/solo/' + encodeURIComponent(key));
        msg.style.color = '#6e6';
        msg.innerHTML = `Saved "${esc(saved.title || title)}"! <a href="${esc(playHref)}" style="color:#8cf">Play Solo</a>`;
        prompt('Published "' + (saved.title || title) + '"');
      } catch (e) {
        msg.style.color = '#f66'; msg.textContent = e.message || 'Publish failed';
      } finally {
        go.disabled = false;
      }
    };
  }
  async function tcShare() {
    const xml = window.__studio && window.__studio.savePlace();
    if (!xml) { prompt('Team Create: could not save the place (' + (D.hooks.lastErr() || 'empty') + ')'); return; }
    // The Team Create window shows each step; after the reload it opens again with the link and key (teamCreate below).
    const step = (t) => { prompt('Team Create: ' + t); $('stTCPop').innerHTML = `<div class="row"><span class="tcSpin"></span><b>${esc(t)}</b></div>`; };
    dlgShow($('stTCDlg')); step('uploading the place...');
    try {
      const up = await fetch('/upload?tc=1&uid=' + uid() + '&title=' + encodeURIComponent('Team Create'), { method: 'POST', body: xml })
        .then(async (r) => { const j = await r.json().catch(() => ({})); if (!r.ok) throw new Error(j.error || 'HTTP ' + r.status); return j; });
      step('starting the session...');
      const s = await post('/teamcreate/start', { uid: uid(), game: up.file, name: myName() });
      sessionStorage.setItem('rc2008.tcHost.' + s.key, '1'); sessionStorage.setItem('rc2008.tcNew.' + s.key, '1');
      step('joining the shared place...');
      location.href = '/team/' + s.key;
    } catch (e) { tcPanel(); prompt('Team Create: ' + e.message); $('stTCPop').insertAdjacentHTML('afterbegin', `<div class="row" style="color:#f66">${esc(e.message)}</div>`); }
  }
  function tcJoinKey(k) {
    k = String(k || '').trim().toLowerCase().replace(/^.*[?&]studio=/, '').replace(/[^a-f0-9].*$/, '');
    if (!/^[a-f0-9]{32}$/.test(k)) { prompt('Team Create: a key is 32 hex characters'); return; }
    location.href = '/team/' + k;
  }
  async function tcStop() {
    try { await post('/teamcreate/stop', { uid: uid(), key: D.tc.key }); location.href = '/'; } catch (e) { prompt('Team Create: ' + e.message); }
  }
  const tcLink = () => `${location.origin}/team/${D.tc.key}`;
  function tcCopy() {
    const l = tcLink();
    (navigator.clipboard ? navigator.clipboard.writeText(l) : Promise.reject()).then(() => prompt('Team Create: link copied'), () => { tcDialog(); prompt('Team Create: copy the link from the dialog'); });
  }
  function tcDialog() { tcPanel(); dlgShow($('stTCDlg')); const k = $('stTCKey'); if (k) k.focus(); }
  function tcPanel() {
    const t = D.tc, link = t && tcLink();
    const place = t && String(t.game).replace(/^.*\//, '').replace(/\.rbxlx?$/, '').replace(/-tc-\w+$|-[0-9a-f]{6}$/, '').replace(/[-_]+/g, ' ');
    $('stTCPop').innerHTML = !t ? `<p class="tcLead">Share this place so others can edit it with you.</p>
      <div class="tcAct"><button class="tcMain" data-tc="share">Share this place</button></div>
      <div class="tcLbl">Join a shared place</div>
      <div class="tcField"><input id="stTCKey" spellcheck="false" placeholder="Paste a key or link"><button data-tc="join">Join</button></div>`
      : `${t.justShared ? '<p class="tcLead"><b>Your place is shared.</b> Send the link to invite editors.</p>' : ''}
      <div class="tcHead"><span class="tcDot${t.ended ? ' off' : ''}"></span><b>${esc(place || 'Shared place')}</b><span class="tcHost">${t.ended ? 'session ended' : 'hosted by ' + esc(t.host)}</span></div>
      <div class="tcLbl">Invite link</div>
      <div class="tcField"><input id="stTCLink" readonly value="${esc(link)}"><button data-tc="copy">Copy</button></div>
      <div class="tcLbl">Key</div>
      <div class="tcField"><input id="stTCKeyOut" readonly value="${esc(t.key)}"><button data-tc="copykey">Copy</button></div>
      ${t.isHost ? `<label class="tcCheck"><input type="checkbox" data-tc="public"${t.public ? ' checked' : ''}><span><b>Public</b><br>List this place in Games &gt; Team Create. Anyone can join and edit.</span></label>` : ''}
      <div class="tcAct">${t.isHost && !t.ended ? '<button class="tcDanger" data-tc="stop">Stop sharing</button>' : '<button data-tc="leave">Leave</button>'}</div>`;
    for (const el of $('stTCPop').querySelectorAll('input[readonly]')) el.onfocus = () => el.select();
  }
  function tcNames() {   // Players service children (each editor's local Player, replicated by the server)
    const players = J(D.mod._rbx_tree_children(0)).find((c) => c.cls === 'Players');
    return players ? J(D.mod._rbx_tree_children(players.id)).map((c) => c.name) : [];
  }
  function tcEditors() {
    if (!D.tc) return;
    const names = tcNames();
    // The join replaces this page's ChangeHistoryService with the server's disabled one: enable it again for Undo/Redo.
    if (!D.tc.hist && names.length && hasExport('rbx_history_waypoint')) { D.tc.hist = true; D.mod._rbx_history_waypoint(0); }
    const socks = (D.mod.rbxMp && D.mod.rbxMp.sockets || []).filter(Boolean);
    if (!D.tc.ended && socks.length && socks.every((s) => s.ws.readyState === 3)) { D.tc.ended = true; tcPanel(); prompt('Team Create: the session has ended (disconnected)'); }
    // After the join the client has no active Studio tool (the empty document's ArrowTool is gone): select it once connected.
    if (!D.tc.arrow && names.length) { D.tc.arrow = true; D.hooks.verb('ArrowTool', true); }
    const ppl = tcPeople();
    $('stEditors').innerHTML = D.tc.ended ? 'Team Create: disconnected' : `${ppl.length} editing: ` + ppl.map((p) => p.c ? `<span style="color:${p.c}">${esc(p.n)}</span>` : esc(p.n)).join(', ');
    if (D.tc.ended && !D.tc.lostNote) { D.tc.lostNote = true; note('Connection to the shared place was lost. Save a copy with File > Save, or rejoin from the Team Create menu.', 0); }
    tcFeed();
  }
  // Session feed (mp_server.cjs GET /tc): chat lines into the chat pane, saves and server refusals as popups.
  async function tcFeed() {
    if (D.tc.feeding || D.tc.ended) return;
    D.tc.feeding = true;
    try {
      const r = await fetch(window.mpHttp(D.tc.port) + `/tc?key=${D.tc.key}&since=${D.tc.since || 0}`);
      if (r.ok) {
        const j = await r.json(), first = D.tc.since === undefined;
        D.tc.since = j.n;
        for (const e of j.events) {
          if (e.kind === 'chat') chatLine(e.name, e.text);
          else if (!first) note(e.kind === 'saved' ? e.text : 'The server refused an edit: ' + e.text);
        }
      }
    } catch (e) {} finally { D.tc.feeding = false; }
  }
  function chatLine(name, text) {
    if (hasExport('rbx_tc_chat') && name !== myName()) D.hooks.withStr(name, (n) => D.hooks.withStr(text, (t) => D.mod._rbx_tc_chat(n, t)));   // bubble above that editor's marker
    const el = $('stChatLog'), end = el.scrollTop + el.clientHeight >= el.scrollHeight - 4;
    el.insertAdjacentHTML('beforeend', `<div><b${tcColor(name) ? ` style="color:${tcColor(name)}"` : ''}>${esc(name)}:</b> ${esc(text)}</div>`);
    while (el.childElementCount > 300) el.firstChild.remove();
    if (end) el.scrollTop = el.scrollHeight;
  }
  function chatSend() {
    const i = $('stChatIn'), text = i.value.trim(); if (!text || !D.tc) return;
    i.value = '';
    tcPost({ op: 'chat', name: myName(), text }).then(tcFeed, (e) => note('Chat: ' + e.message));
  }
  // Popup notifications (session events): small .stDlg windows stacked bottom-right, draggable like every dialog; ms 0 = stays.
  function note(text, ms = 7000) {
    const el = document.createElement('div');
    el.className = 'stDlg stNote';
    el.innerHTML = `<div class="cap"><span>Team Create</span><b data-x title="Close">&times;</b></div><div class="bd">${esc(text)}</div>`;
    $('studio').appendChild(el);
    el.style.display = 'flex'; el.dataset.placed = 1;
    const k = document.querySelectorAll('#studio .stNote').length - 1;
    el.style.left = innerWidth - el.offsetWidth - 12 - (D.area ? D.area.right : 0) + 'px';
    el.style.top = innerHeight - (D.area ? D.area.bottom : 30) - (el.offsetHeight + 8) * (k + 1) + 'px';
    dlgClamp(el);
    const bye = () => el.remove();
    el.addEventListener('click', (e) => { if (e.target.closest('[data-x]')) bye(); });
    if (ms) setTimeout(bye, ms);
  }
  // Team Create: the 2008 server refuses client-created Scripts whose source it has not registered (Server::ClientProxy::replicates
  // 004a3290: "Replication illegal instance") and every Message/Hint, so the edit server makes those (mp_server.cjs POST /tc) and
  // they replicate to every editor; the server never runs RunService, so the scripts stay idle. Source edits replicate as-is.
  // The target is sent as a name path from the DataModel ([name, n-th child of that name]); ids are per-page addresses.
  function pathOf(id) {
    const walk = (pid, path) => {
      const kids = J(D.mod._rbx_tree_children(pid)), seen = {};
      for (const c of kids) {
        const p = [...path, [c.name, seen[c.name] = (seen[c.name] || 0) + 1]];
        if (c.id === id) return p;
        if (c.n && path.length < 32) { const r = walk(c.id, p); if (r) return r; }
      }
      return null;
    };
    return walk(0, []);
  }
  async function tcPost(body) {
    const r = await fetch(window.mpHttp(D.tc.port) + `/tc?key=${D.tc.key}`,
      { method: 'POST', headers: { 'Content-Type': 'text/plain' }, body: JSON.stringify(body) });
    const j = await r.json().catch(() => ({}));
    if (!r.ok) throw new Error(j.error || 'HTTP ' + r.status);
  }
  async function tcInsert(cls) {
    const sel = J(D.mod._rbx_selection()), target = sel.length === 1 ? sel[0] : sel.length ? 0 : wsId();
    const path = target && pathOf(target);
    if (!path) { prompt('Insert: select one instance (or nothing, for the Workspace)'); return; }
    const had = new Set(J(D.mod._rbx_tree_children(target)).map((c) => c.id));
    try { await tcPost({ op: 'insert', cls, path }); } catch (e) { note('Insert ' + cls + ' was refused: ' + e.message); return; }
    for (let t = 0; t < 40; t++) {   // wait for it to replicate back, then select it like rbx_insert_object does
      const fresh = J(D.mod._rbx_tree_children(target)).find((c) => !had.has(c.id) && c.cls === cls);
      if (fresh) { selectIds([fresh.id]); D.expanded.add(target); D.last = {}; refresh(); return; }
      await new Promise((res) => setTimeout(res, 100));
    }
  }

  // ---- Team Create presence: each editor's camera (marker + name) and selection (outline), in a per-editor colour.
  // Carried over mp_server.cjs POST /tc {op:'presence'} (in memory, expires in 6 s, never part of the place). Own camera and
  // selection come from a Lua tick that prints one '[tcp] ...' line (taken back out of the Output buffer); others are projected
  // (engine-side drawing; see presPush).
  const PC = ['#d84a4a', '#4d83dd', '#348b45', '#947400', '#884ac0', '#c86d19', '#008888', '#bd298b'];   // mods/team-create PLAYER_COLORS
  const P = { me: Math.random().toString(36).slice(2, 10), cam: null, sel: [], busy: false, last: 0 };
  const PRES_LUA = `pcall(function() local function f(cf) local t = {cf:components()} for i = 1, 12 do t[i] = string.format('%.3f', t[i]) end return table.concat(t, ' ') end
local n, s = 0, {} local function add(x, d) if n >= 30 then return end local ok, cf, sz = pcall(function() return x.CFrame, x.Size end)
if ok and cf and sz then n = n + 1 s[n] = f(cf) .. string.format(' %.2f %.2f %.2f', sz.x, sz.y, sz.z) elseif d < 3 then for _, c in ipairs(x:GetChildren()) do add(c, d + 1) end end end
for _, x in ipairs(game:GetService('Selection'):Get()) do add(x, 0) end
print('[tcp] ' .. f(workspace.CurrentCamera.CoordinateFrame) .. '|' .. table.concat(s, ';')) end)`;
  function tcColor(name) { const e = D.tc && D.tc.pres && D.tc.pres.find((x) => x.name === name); return e ? PC[e.ci % PC.length] : ''; }
  function tcPeople() {   // presence list (live editors, own page included) once it has arrived, else the replicated Players names, de-duplicated
    if (D.tc && D.tc.pres) return D.tc.pres.map((e) => ({ n: e.name, c: PC[e.ci % PC.length] }));
    return [...new Set(tcNames())].map((n) => ({ n, c: '' }));
  }
  function outInfo(m) { const b = window.__outBuf; if (!b) return; b.push({ t: new Date().toTimeString().slice(0, 8), k: 'info', m }); if (b.length > 2000) b.shift(); renderOutput(); }
  function presApply(list) {
    const seen = new Map(list.map((e) => [e.id, e.name])), old = D.tc.seen;
    for (const [id, n] of seen) if (!old ? id !== P.me : !old.has(id)) { outInfo(n + ' connected'); if (old) note(n + ' joined the session'); }
    if (old) for (const [id, n] of old) if (!seen.has(id)) { outInfo(n + ' disconnected'); note(n + ' left the session'); }
    D.tc.seen = seen; D.tc.pres = list;
    presPush(list);
  }
  // Hand the other editors to the engine (rbx_tc_presence, BrowserOgreRenderer.cpp): it draws their selection boxes and camera cubes in the
  // 3D adorn pass and their names / rings / chat bubbles in 2D, projected by the local engine camera every frame. One line per peer, tab separated.
  function presPush(list) {
    if (!hasExport('rbx_tc_presence')) return;
    const rgb = (e) => { const h = PC[e.ci % PC.length]; return [1, 3, 5].map((i) => (parseInt(h.slice(i, i + 2), 16) / 255).toFixed(3)).join(' '); };
    const text = list.filter((e) => e.id !== P.me && e.cam).map((e) => [e.id, rgb(e), e.cam.join(' '), e.sel.length + ' ' + e.sel.map((x) => x.join(' ')).join(' '), e.name.replace(/[\t\n]/g, ' ')].join('\t')).join('\n');
    D.hooks.withStr(text, (p) => D.mod._rbx_tc_presence(p));
  }
  function presTick() {
    if (!D.tc || D.tc.ended || !D.on) return;
    lua(PRES_LUA);
    const ob = window.__outBuf; let line = '';
    for (let i = ob.length - 1; i >= Math.max(0, ob.length - 20); i--) if (ob[i].m.startsWith('[tcp] ')) { line = line || ob[i].m; ob.splice(i, 1); }
    if (line) { const [c, s] = line.slice(6).split('|'); P.cam = c.split(' ').map(Number); P.sel = s ? s.split(';').map((x) => x.split(' ').map(Number)) : []; }
    if (P.left || P.busy || !P.cam || Date.now() - P.last < 240) return;
    P.busy = true; P.last = Date.now();
    fetch(window.mpHttp(D.tc.port) + `/tc?key=${D.tc.key}`, { method: 'POST', headers: { 'Content-Type': 'text/plain' }, body: JSON.stringify({ op: 'presence', id: P.me, name: myName(), cam: P.cam, sel: P.sel }) })
      .then((r) => r.json()).then((j) => { if (j.editors && D.tc) presApply(j.editors); }).catch(() => {}).finally(() => { P.busy = false; });
  }
  function presStart() {
    setInterval(presTick, 100);
    const bye = () => { if (!P.left) { P.left = 1; navigator.sendBeacon(window.mpHttp(D.tc.port) + `/tc?key=${D.tc.key}`, JSON.stringify({ op: 'presence', id: P.me, leave: true })); } };
    addEventListener('pagehide', bye); addEventListener('beforeunload', bye);
    addEventListener('pageshow', (e) => { if (e.persisted) { P.left = 0; P.me = Math.random().toString(36).slice(2, 10); } });
  }
  const insertObj = (c) => D.tc && /^(Script|LocalScript|Message|Hint)$/.test(c) ? tcInsert(c) : D.hooks.insertObject(c);
  const html = `
    <div id="stTop"><div id="stMenu"></div><div id="stTools"></div></div>
    <div id="stLeft" class="stDock"><div class="stGrip" data-grip="left"></div><div id="stToolbox" class="stPane"><div class="cap"><span>Toolbox</span><b data-close="toolbox">&times;</b></div><div class="body" id="stTbList"></div></div></div>
    <div id="stRight" class="stDock"><div class="stGrip" data-grip="right"></div>
      <div id="stExplorer" class="stPane"><div class="cap"><span>Explorer</span><b data-close="explorer">&times;</b></div><div class="body"><div id="stExTree"></div></div></div>
      <div id="stProps" class="stPane"><div class="cap"><span>Properties</span><b data-close="props">&times;</b></div>
        <div class="tb"><b class="on" data-sort="cat" title="Categorized">&#9776;</b><b data-sort="alpha" title="Alphabetical">A&darr;Z</b></div>
        <div class="body"><table id="stPropGrid"></table></div></div>
    </div>
    <div id="stBottom" class="stDock"><div class="stGrip" data-grip="bottom"></div><div id="stOutput" class="stPane"><div class="cap"><span>Output</span><b data-close="output">&times;</b></div><div class="body" id="stOutLog"></div></div>
      <div id="stChat" class="stPane hide"><div class="cap"><span>Team Create Chat</span><b data-close="chat">&times;</b></div><div class="body" id="stChatLog"></div><input id="stChatIn" maxlength="200" placeholder="Say something to the other editors (Enter)"></div></div>
    <div id="stCmdBar"><span>Command:</span><input id="stCmdIn" placeholder="Lua command (Enter runs it in this document)"><button id="stCmdRun" type="button" title="Run command">Run</button><button id="stCmdFile" type="button" title="Run a .lua file in this document">Run .lua…</button></div>
    <div id="stStatus"><span id="stMsg">Ready</span><span id="stEditors"></span><span id="stTheme" title="Switch between the Classic (2008) and Dark theme"></span><span id="stFps">000FPS</span></div>
    <div id="stBcPop"></div><div id="stInsert" class="stDlg"></div><div id="stTCDlg" class="stDlg"><div class="cap"><span>Team Create</span><b data-x title="Close">&times;</b></div><div id="stTCPop"></div></div><div id="stPubDlg" class="stDlg"><div class="cap"><span>Publish to My Places</span><b data-x title="Close">&times;</b></div><div id="stPubPop"></div></div><div id="stScript"></div><div id="stCtx" class="stPopup"></div><div id="stDockHint"></div>`;
  window.__studioUI = {
    init(mod, hooks) {
      D.mod = mod; D.hooks = hooks;
      $('studio').innerHTML = html;
      const setTheme = (dark) => { $('studio').classList.toggle('dark', dark); $('stTheme').textContent = 'Theme: ' + (dark ? 'Dark' : 'Classic'); layout(); try { localStorage.setItem('studioTheme', dark ? 'dark' : 'classic'); } catch (e) {} };
      let saved = null; try { saved = localStorage.getItem('studioTheme'); } catch (e) {}
      setTheme(saved !== 'classic');   // Dark (glass) is the default; Classic is kept when chosen
      $('stTheme').addEventListener('click', () => setTheme(!$('studio').classList.contains('dark')));
      // Command bar: Lua typed here runs in the current document (prints land in Output).
      const cmdHist = [];
      let cmdHistAt = -1;
      const runCmd = (code) => {
        if (!code || !code.trim()) return;
        cmdHist.push(code); cmdHistAt = cmdHist.length;
        const ok = lua(code);
        prompt(ok ? 'Command ran' : 'Command failed: ' + (D.hooks.lastErr() || ''));
      };
      const cmdIn = $('stCmdIn');
      cmdIn.addEventListener('keydown', (e) => {
        e.stopPropagation();
        if (e.key === 'Enter') { runCmd(cmdIn.value); cmdIn.value = ''; }
        else if (e.key === 'ArrowUp' && cmdHistAt > 0) { cmdHistAt--; cmdIn.value = cmdHist[cmdHistAt] || ''; e.preventDefault(); }
        else if (e.key === 'ArrowDown' && cmdHistAt < cmdHist.length) { cmdHistAt++; cmdIn.value = cmdHist[cmdHistAt] || ''; e.preventDefault(); }
      });
      $('stCmdRun').addEventListener('click', () => { runCmd(cmdIn.value); cmdIn.value = ''; cmdIn.focus(); });
      $('stCmdFile').addEventListener('click', () => {
        const f = document.createElement('input');
        f.type = 'file'; f.accept = '.lua,.txt';
        f.onchange = async () => { if (f.files[0]) { const code = await f.files[0].text(); runCmd(code); prompt('Ran ' + f.files[0].name); } };
        f.click();
      });
      tcPanel();
      $('stTCPop').addEventListener('click', (e) => {
        const a = e.target.closest('[data-tc]'); if (!a) return;
        const k = a.dataset.tc;
        if (k === 'share') tcShare(); else if (k === 'join') tcJoinKey($('stTCKey').value);
        else if (k === 'stop') tcStop(); else if (k === 'leave') location.href = '/';
        else if (k === 'copy') { $('stTCLink').select(); tcCopy(); }
        else if (k === 'copykey') { $('stTCKeyOut').select(); (navigator.clipboard ? navigator.clipboard.writeText(D.tc.key) : Promise.reject()).then(() => prompt('Team Create: key copied'), () => prompt('Team Create: copy the key from the box')); }
        else if (k === 'public') post('/teamcreate/public', { uid: uid(), key: D.tc.key, public: a.checked })
          .then((r) => { D.tc.public = r.public; prompt('Team Create: ' + (r.public ? 'listed in Games > Team Create' : 'private (link only)')); }, (er) => { a.checked = !a.checked; prompt('Team Create: ' + er.message); });
      });
      setInterval(tcEditors, 1000);
      // One retry each: a server restart mid-load rejected these ('Failed to fetch' crash reports).
      const again = (f) => f().catch(() => new Promise((r) => setTimeout(r, 1500)).then(f));
      Promise.all([again(hooks.getMenu), again(() => fetch((window.__vurl || String)('studio/meta.json')).then((r) => r.json()))]).then(([m, meta]) => {
        D.menu = m; D.meta = meta; build(); wire();
        $('stTbList').innerHTML = Object.keys(meta.classes).filter((c) => (meta.classes[c].o ?? -1) >= 0).sort().map((c) => `<div data-c="${c}">${exIcon(meta.classes[c].i || 0)}${c}</div>`).join('');
        if (D.on) { layout(); refresh(); }
      }).catch((e) => console.log('[studio] menu/meta unavailable: ' + (e && e.message)));
      let last = 0;
      setInterval(() => {
        if (!D.on || !D.menu) return;
        refresh();
        const n = (window.__perf && window.__perf.nFrames) || 0; D.fps = (n - last) * 2; last = n;
        $('stFps').textContent = String(Math.round(D.fps)).padStart(3, '0') + 'FPS';
      }, 500);
    },
    teamCreate(info) {   // joined session (index.html ?studio=<key>): {key, port, game, host}
      D.tc = window.__tc = { ...info, isHost: sessionStorage.getItem('rc2008.tcHost.' + info.key) === '1' || (!!info.uid && info.uid === uid()), ended: false };
      D.pane.chat = true; layout();
      presStart(); tcPanel(); tcEditors(); prompt('Team Create: connected to ' + info.host + "'s place");
      if (sessionStorage.getItem('rc2008.tcNew.' + info.key)) {   // just shared: show the invite link and key to copy
        sessionStorage.removeItem('rc2008.tcNew.' + info.key);
        D.tc.justShared = true; tcDialog();
      }
    },
    setMode(mode) {
      D.mode = mode;
      if (mode !== 'edit' && D.script) closeScript();
      if (mode === 'edit') { D.session = true; const m = document.getElementById('menu'); if (m) m.classList.remove('open'); }
      // Chrome (menu/toolbars/panes) stays up for the whole Studio session, including
      // Play Solo started from Studio; a normal game load ends it via endSession().
      D.on = !!D.session; document.body.classList.toggle('studio', D.on); D.last = {};
      document.title = window.__pageTitle ? window.__pageTitle() : 'Banland';   // MFC MDI frame title (IDR_MAINFRAME "Roblox", document "Place1")
      if (D.mod._rbx_set_render2d) D.mod._rbx_set_render2d(mode === 'edit' ? 0 : 1);   // edit view has no in-game HUD; Play Solo (even in Studio) does
      layout(); if (D.on && D.menu) refresh();
    },
    endSession() {
      D.session = false; D.on = false;
      document.body.classList.remove('studio');
      layout();
    },
  };
})();
