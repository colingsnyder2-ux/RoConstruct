"""Roblox Studio 2008 Team Create bridge.

One Frida script per Studio process.  The script is loaded once at startup.
All Lua/XTP calls happen on Studio's UI thread in the DispatchMessage drain.
Python only queues actions and posts WM_NULL to make that drain run.
"""
import ctypes
import ctypes.wintypes as w
import json
import re
import socket
import threading
import time
import tkinter as tk
import uuid
from pathlib import Path
from tkinter import messagebox, simpledialog

import frida

import protocol as P

ROOT = Path(__file__).resolve().parents[2]
DONOR = ROOT / "work" / "donorfree-route"
MAP_PATH = DONOR / "linkexp" / "qt.map"


def lua_quote(value):
    s = str(value)
    s = s.replace("\\", "\\\\").replace('"', '\\"')
    s = s.replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t")
    return '"' + s + '"'


class Bridge:
    def __init__(self, exe, host, port, token, name, headless=False,
                 startup_script="local _=workspace"):
        self.exe = str(exe)
        self.startup_script = startup_script
        self.host = host
        self.port = int(port)
        self.token = token
        self.name = name
        self.headless = headless

        self.pid = None
        self.device = None
        self.session = None
        self.script = None
        self.sock = None
        self.sock_lock = threading.Lock()
        self.running = True

        self.client_id = uuid.uuid4().hex[:8]
        self.ctx = None
        self.L = None
        self.tid = None
        self.lua_ready = False

        self.events = []
        self.event_cond = threading.Condition()
        self.outbox = []
        self.outbox_cond = threading.Condition()
        self.peers = {}
        self.host_id = None
        self.applying_remote = False
        # IDs applied from the relay are refreshed into the local baseline but
        # must not be echoed back as fresh local creates/edits on the next
        # snapshot.  This prevents duplicate instances with the same stable ID.
        self.remote_touched = set()

        self.last_local_state = []
        self.remote_state = []
        self.last_camera = None
        self.last_selection = []
        self.avatars = set()
        self.pending_snapshot_at = 0.0
        self.snapshot_pending = False
        self.pending_remote = []

        self.root = None
        self.chat_win = None
        self.chat_text = None
        self.chat_entry = None
        self.player_text = None
        self.name_var = None
        self._rows_cache = None

    # qt.map is parsed exactly once, in _js(), before the script is loaded.
    def _rows(self):
        if self._rows_cache is None:
            rows = {}
            for line in MAP_PATH.read_text(errors="replace").splitlines():
                fields = line.split()
                if len(fields) >= 3 and re.fullmatch(r"[0-9a-f]{8}", fields[2], re.I):
                    rows[fields[1]] = int(fields[2], 16)
            self._rows_cache = rows
        return self._rows_cache

    def log(self, text):
        print(f"[bridge {self.client_id}] {text}", flush=True)
        if self.chat_text is not None and self.root is not None:
            try:
                self.root.after(0, lambda: self._append_chat(text, system=True))
            except Exception:
                pass

    # ---------------- lifecycle ----------------

    def run(self):
        self.device = frida.get_local_device()
        self.device.on("output", lambda *args: None)
        self.pid = self.device.spawn(
            [self.exe, "-script", self.startup_script],
            cwd=str(Path(self.exe).parent),
            stdio="pipe",
        )
        self.session = self.device.attach(self.pid)
        self.script = self.session.create_script(self._js())  # the ONLY create_script call
        self.script.on("message", self._on_frida_message)
        self.script.load()
        self.device.resume(self.pid)
        threading.Thread(target=self._post_loop, daemon=True).start()

        if not self.wait("ready", 45):
            raise RuntimeError("Studio did not report a ScriptContext/Lua state")

        self._enqueue({"type": "lua", "code": self._bootstrap_lua(), "tag": "bootstrap"})

        if self.host:
            try:
                self._connect_tcp()
            except Exception as exc:
                self.log(f"relay connect failed: {exc}")

        threading.Thread(target=self._pump_windows, daemon=True).start()
        threading.Thread(target=self._ticker, daemon=True).start()
        threading.Thread(target=self._recv_loop, daemon=True).start()

        if not self.headless:
            self._build_ui()
            self.root.mainloop()
        else:
            while self.running:
                time.sleep(0.2)
        self.shutdown()

    def shutdown(self):
        self.running = False
        with self.outbox_cond:
            self.outbox_cond.notify_all()
        with self.sock_lock:
            if self.sock:
                try:
                    self.sock.close()
                except Exception:
                    pass
                self.sock = None
        try:
            if self.pid is not None:
                self.device.kill(self.pid)
        except Exception:
            pass

    # ---------------- Frida message/RPC ----------------

    def _enqueue(self, action):
        with self.outbox_cond:
            if action.get("tag") == "snapshot":
                if self.snapshot_pending:
                    return False
                self.snapshot_pending = True
            self.outbox.append(action)
            self.outbox_cond.notify_all()
        return True

    def _post_loop(self):
        while self.running:
            with self.outbox_cond:
                if not self.outbox:
                    self.outbox_cond.wait(0.1)
                    continue
                action = self.outbox.pop(0)
            if self.script is None:
                continue
            try:
                self.script.post({"kind": "enqueue", "action": action})
            except Exception as exc:
                self.log(f"post error: {exc}")

    def _wait_event(self, kind, timeout, predicate=None):
        deadline = time.monotonic() + timeout
        with self.event_cond:
            while True:
                for i, payload in enumerate(self.events):
                    if payload.get("kind") == kind and (predicate is None or predicate(payload)):
                        self.events.pop(i)
                        return payload
                    if payload.get("kind") == "error":
                        self.events.pop(i)
                        raise RuntimeError(payload.get("message", "Frida error"))
                remaining = deadline - time.monotonic()
                if remaining <= 0:
                    return None
                self.event_cond.wait(min(remaining, 0.1))

    def wait(self, kind, timeout):
        return self._wait_event(kind, timeout)

    def _on_frida_message(self, message, data):
        if message.get("type") != "send":
            self.log(f"frida: {message}")
            return
        payload = message.get("payload", {})
        if not isinstance(payload, dict):
            return
        with self.event_cond:
            self.events.append(payload)
            self.event_cond.notify_all()

        kind = payload.get("kind")
        if (kind == "done" and payload.get("tag") == "snapshot") or (
                kind == "error" and payload.get("tag") == "snapshot"):
            self.snapshot_pending = False
        if kind == "ready":
            self.ctx = payload.get("ctx")
            self.L = payload.get("L")
            self.tid = payload.get("tid")
            self.log(f"frida ready tid={self.tid} L={self.L}")
        elif kind == "lua_state_found":
            self.L = payload.get("L") or self.L
            if not self.lua_ready:
                self.lua_ready = True
                self.log(f"lua state found L={self.L}")
                self._enqueue({"type": "lua", "code": self._init_lua(), "tag": "init"})
                self._enqueue({"type": "install_menu"})
                pending, self.pending_remote = self.pending_remote, []
                for op in pending:
                    self._apply_remote(op)
                threading.Thread(target=self._delayed_snapshot, daemon=True).start()
        elif kind == "lua_out":
            self._handle_lua_out(payload.get("data", ""))
        elif kind == "edit_dirty":
            now = time.monotonic()
            if self.lua_ready and now - self.pending_snapshot_at > 0.10 and not self.applying_remote:
                self.pending_snapshot_at = now
                self._enqueue({"type": "lua", "code": self._snapshot_lua(),
                               "tag": "snapshot", "snapshot": True})
        elif kind in ("menu_click", "menu_click_synthetic"):
            label = "menu_click" if kind == "menu_click" else "menu_click_synthetic"
            self.log(f"{label} 0x{int(payload.get('id', 0)):04x}")
            if self.root is not None:
                self.root.after(0, lambda: self._on_menu_click(int(payload.get("id", 0))))
        elif kind == "menu_ready":
            self.log("native Team Create menu installed")
        elif kind == "error":
            tag = payload.get("tag") or ""
            typ = payload.get("type") or ""
            where = f" [{typ}/{tag}]" if (typ or tag) else ""
            self.log(f"frida error{where}: {payload.get('message')}")

    def _handle_lua_out(self, raw):
        try:
            msg = json.loads(raw)
        except Exception:
            return
        kind = msg.get("kind")
        if kind == "snapshot":
            self._on_local_snapshot(msg.get("state", []))
        elif kind == "camera_local":
            pos = msg.get("pos")
            if pos and (self.last_camera is None or
                        sum((a - b) ** 2 for a, b in zip(pos, self.last_camera)) > 0.01):
                self.last_camera = pos
                self._send(P.OP_CAMERA, pos=pos)
        elif kind == "selection_local":
            ids = msg.get("ids", [])
            previous = self.last_selection
            if ids != previous:
                self.last_selection = ids
                # Do not broadcast the initial empty selection: it would wipe
                # a peer's highlight every tick. Deselections still propagate.
                if ids or previous:
                    self._send(P.OP_SELECT, ids=ids)

    # ---------------- relay ----------------

    def _connect_tcp(self):
        with self.sock_lock:
            if self.sock:
                try:
                    self.sock.close()
                except Exception:
                    pass
            self.sock = socket.create_connection((self.host, self.port), timeout=5)
            self.sock.sendall((json.dumps({"token": self.token, "name": self.name}) + "\n").encode())
        self.log(f"connected to relay {self.host}:{self.port} as {self.name}")

    def _send(self, op, **kw):
        payload = P.encode(op, **kw)
        with self.sock_lock:
            sock = self.sock
            if sock is None:
                return
            try:
                sock.sendall(P.frame(payload))
            except Exception as exc:
                self.log(f"send failed: {exc}")

    def _recv_loop(self):
        buf = b""
        while self.running:
            with self.sock_lock:
                sock = self.sock
            if sock is None:
                time.sleep(0.1)
                continue
            try:
                data = sock.recv(65536)
            except Exception:
                time.sleep(0.1)
                continue
            if not data:
                time.sleep(0.1)
                continue
            buf += data
            while True:
                msg, buf = P.unframe(buf)
                if msg is None:
                    break
                try:
                    self._apply_remote(P.decode(msg))
                except Exception as exc:
                    self.log(f"apply error: {exc}")

    def _apply_remote(self, op):
        kind = op.get("op")
        if not self.lua_ready and kind not in (P.OP_PLAYER_LIST, P.OP_NAME):
            self.pending_remote.append(op)
            return
        if kind == P.OP_PLAYER_LIST:
            self.peers = {p["id"]: p["name"] for p in op.get("players", [])}
            self._send(P.OP_SNAPSHOT, state=self.last_local_state)
            if self.last_camera is not None:
                self._send(P.OP_CAMERA, pos=self.last_camera)
            if self.last_selection:
                self._send(P.OP_SELECT, ids=self.last_selection)
            for peer in list(self.avatars):
                if peer not in self.peers:
                    self._enqueue({"type": "lua", "code": self._remove_avatar_lua(peer),
                                   "tag": "avatar-remove", "suppress": True})
                    self.avatars.discard(peer)
        elif kind == P.OP_NAME:
            self.name = str(op.get("name", self.name))[:64]
        elif kind == P.OP_FULL_SYNC:
            self.remote_state = op.get("state", [])
            self.remote_touched.update(e.get("id") for e in self.remote_state
                                       if e.get("id") is not None)
            self._enqueue({"type": "lua", "code": self._full_sync_lua(self.remote_state),
                           "tag": "full-sync", "suppress": True})
            self.log(f"full sync applied ({len(self.remote_state)} objects)")
        elif kind in (P.OP_CREATE, P.OP_SET_PROP, P.OP_REPARENT, P.OP_DELETE):
            ident = op.get("id")
            if ident is not None:
                self.remote_touched.add(ident)
            if kind == P.OP_CREATE:
                self._enqueue({"type": "lua", "code": self._create_lua(op),
                               "tag": "create", "suppress": True})
            elif kind == P.OP_SET_PROP:
                self._enqueue({"type": "lua", "code": self._set_prop_lua(op),
                               "tag": "set-prop", "suppress": True})
            elif kind == P.OP_REPARENT:
                self._enqueue({"type": "lua", "code": self._reparent_lua(op),
                               "tag": "reparent", "suppress": True})
            else:
                self._enqueue({"type": "lua", "code": self._delete_lua(op),
                               "tag": "delete", "suppress": True})
        elif kind == P.OP_CAMERA:
            peer = op.get("_from")
            pos = op.get("pos")
            if peer and peer != self.client_id and pos:
                if peer not in self.avatars:
                    self.avatars.add(peer)
                    self._enqueue({"type": "lua", "code": self._create_avatar_lua(peer),
                                   "tag": "avatar-create", "suppress": True})
                self._enqueue({"type": "lua", "code": self._move_avatar_lua(peer, pos),
                               "tag": "avatar-move", "suppress": True})
        elif kind == P.OP_SELECT:
            peer = op.get("_from")
            if peer and peer != self.client_id:
                self._enqueue({"type": "lua", "code": self._selection_lua(peer, op.get("ids", [])),
                               "tag": "selection", "suppress": True})
        elif kind == P.OP_CHAT:
            sender = self.peers.get(op.get("_from"), "?")
            self.log(f"chat {sender}: {op.get('msg', '')}")

    # ---------------- local snapshot and diffs ----------------

    def _on_local_snapshot(self, state):
        state = state if isinstance(state, list) else []
        seen = set()
        unique = []
        for entry in state:
            ident = entry.get("id")
            if ident is None or ident in seen:
                continue
            seen.add(ident)
            unique.append(entry)
        state = unique

        previous = {e["id"]: e for e in self.last_local_state}
        current = {e["id"]: e for e in state}
        remote_touched, self.remote_touched = self.remote_touched, set()

        for entry in state:
            ident = entry["id"]
            if ident in remote_touched:
                continue
            if ident not in previous:
                self._send(P.OP_CREATE, id=ident, cls=entry.get("class", "Part"),
                           parent=entry.get("parent"), props=entry.get("props", {}))
                continue
            old = previous[ident]
            if old.get("parent") != entry.get("parent"):
                self._send(P.OP_REPARENT, id=ident, parent=entry.get("parent"))
            for prop, value in entry.get("props", {}).items():
                if old.get("props", {}).get(prop) != value:
                    self._send(P.OP_SET_PROP, id=ident, prop=prop, value=value)

        for ident in previous:
            if ident not in current and ident not in remote_touched:
                self._send(P.OP_DELETE, id=ident)
                # Drop the stale userdata before a peer echoes the delete back.
                self._enqueue({"type": "lua",
                               "code": "if __TC and __TC.Objs then __TC.Objs[%s]=nil end"
                                       % lua_quote(ident),
                               "tag": "delete-cleanup", "suppress": True})

        self.last_local_state = state
        self._send(P.OP_SNAPSHOT, state=state)
        self.log(f"snapshot: {len(state)} synced objects")

    # ---------------- Lua snippets ----------------

    def _bootstrap_lua(self):
        return "_G.__TC_MARK = 'team-create-lua-state'"

    def _init_lua(self):
        return r'''
local TC = _G.__TC
if not TC then
  TC = {}
  _G.__TC = TC
end
TC.Send = __tc_send
TC.Ids = TC.Ids or {}
TC.Objs = TC.Objs or {}
TC.Next = TC.Next or 0
TC.Prefix = "__PREFIX__"

function TC.Q(s)
  s = tostring(s)
  s = s:gsub('\\', '\\\\'):gsub('"', '\\"'):gsub('\n', '\\n'):gsub('\r', '\\r'):gsub('\t', '\\t')
  return '"' .. s .. '"'
end

function TC.Register(obj, id)
  if obj == nil then return nil end
  if id == nil then
    id = TC.Ids[obj]
    if id == nil then
      TC.Next = TC.Next + 1
      id = TC.Prefix .. ':' .. TC.Next
    end
  end
  TC.Ids[obj] = id
  TC.Objs[id] = obj
  return id
end

-- 2008 has no SelectionBox class.  This is a mod-side Lua shim: a local-only
-- Part that outlines an Instance.  It is never synced and never touches C++.
function TC.SelectionBox(name, adornee, color)
  local part = Instance.new("Part")
  part.Name = name
  part.Anchored = true
  part.CanCollide = false
  local box = {Name=name, Adornee=adornee, SurfaceColor3=color or "Bright green",
    Transparency=0.6, Part=part}
  function box:Update()
    if not self.Part or self.Adornee == nil then return end
    local ok = pcall(function()
      local a = TC.ParseNumbers(tostring(self.Adornee.Size))
      if #a < 3 then return end
      self.Part.Size = Vector3.new(a[1]*1.15, a[2]*1.15, a[3]*1.15)
      self.Part.CFrame = self.Adornee.CFrame
      self.Part.BrickColor = BrickColor.new(self.SurfaceColor3)
      self.Part.Transparency = self.Transparency
    end)
    if not ok then self:Destroy() end
  end
  function box:Destroy()
    if self.Part then pcall(function() self.Part:Remove() end) end
    self.Part = nil
  end
  box:Update()
  if box.Part then box.Part.Parent = workspace end
  return box
end

function TC.ClearSelectionBoxes(prefix)
  for _, c in ipairs(workspace:GetChildren()) do
    if c.Name:sub(1, #prefix) == prefix then pcall(function() c:Remove() end) end
  end
end

function TC.Num(n)
  if n == nil then return '0' end
  return string.format('%.6f', n)
end

function TC.PropJson(obj, prop)
  local ok, result = pcall(function()
    if prop == 'CFrame' then
      return { t = 'cframe', v = tostring(obj.CFrame) }
    elseif prop == 'Size' then
      return { t = 'vec3', v = tostring(obj.Size) }
    elseif prop == 'BrickColor' then
      return { t = 'brickcolor', v = tostring(obj.BrickColor.Name) }
    elseif prop == 'Shape' or prop:sub(-7) == 'Surface' then
      local v = obj[prop]
      return { t = 'enum', v = tostring(v.Name) }
    elseif type(obj[prop]) == 'boolean' then
      return { t = 'bool', v = tostring(obj[prop]) }
    elseif type(obj[prop]) == 'number' then
      return { t = 'number', v = TC.Num(obj[prop]) }
    end
    return { t = 'string', v = tostring(obj[prop]) }
  end)
  if not ok then return nil end
  return result
end

function TC.ParseNumbers(v)
  local out = {}
  for n in tostring(v):gmatch('[^,]+') do
    table.insert(out, tonumber(n) or 0)
  end
  return out
end

function TC.SetProp(obj, prop, value)
  if obj == nil or value == nil then return end
  local t = value.t
  local v = value.v
  pcall(function()
    if t == 'cframe' then
      local a = TC.ParseNumbers(v)
      obj.CFrame = CFrame.new(a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12])
    elseif t == 'vec3' then
      local a = TC.ParseNumbers(v)
      obj.Size = Vector3.new(a[1], a[2], a[3])
    elseif t == 'brickcolor' then
      obj.BrickColor = BrickColor.new(v)
    elseif t == 'enum' then
      if prop == 'Shape' then
        obj.Shape = Enum.PartType[v]
      else
        local family = nil
        if prop == 'TopSurface' or prop == 'BottomSurface' then
          family = Enum.SurfaceType
        else
          family = Enum.SurfaceType
        end
        if family and family[v] ~= nil then obj[prop] = family[v] end
      end
    elseif t == 'bool' then
      obj[prop] = (v == 'true')
    elseif t == 'number' then
      obj[prop] = tonumber(v)
    else
      obj[prop] = v
    end
  end)
end

function TC.SetProps(obj, props)
  for prop, value in pairs(props or {}) do
    TC.SetProp(obj, prop, value)
  end
end

local CLASSES = {}
for _, c in ipairs({__CLASSES__}) do CLASSES[c] = true end
local PROPS = {__PROPS__}

local PART_PROPS = {'CFrame','Size','BrickColor','Transparency','Reflectance',
  'Anchored','CanCollide','Shape','TopSurface','BottomSurface','FrontSurface',
  'BackSurface','LeftSurface','RightSurface'}
local SCRIPT_PROPS = {'Source'}
local VALUE_PROPS = {'Value'}

function TC.PropsFor(class)
  local props = {'Name'}
  local function add(list)
    for _, p in ipairs(list) do table.insert(props, p) end
  end
  if class == 'Part' or class == 'SpawnLocation' then
    add(PART_PROPS)
  elseif class == 'Script' or class == 'LocalScript' then
    add(SCRIPT_PROPS)
  elseif class:sub(-5) == 'Value' then
    add(VALUE_PROPS)
  end
  return props
end

function TC.IsSyncable(obj)
  if obj == nil then return false end
  if not CLASSES[obj.className] then return false end
  local n = obj.Name or ''
  if n:sub(1, 9) == 'TC_AVATAR' or n:sub(1, 6) == 'TC_SEL' then return false end
  return true
end

local function buildSnapshot()
  local out = {}
  table.insert(out, '{"kind":"snapshot","state":[')
  local first = true
  local function walk(obj, parentId)
    if obj == nil then return end
    local okc, cls = pcall(function() return obj.className end)
    if not okc or cls == nil then return end
    local emit = CLASSES[cls] == true
    local id = nil
    if emit then
      -- Local avatars/overlays are Parts too.  Check their names before any
      -- property work and never recurse into them.
      local name = obj.Name or ''
      if name:sub(1, 9) == 'TC_AVATAR' or name:sub(1, 6) == 'TC_SEL' then return end
      id = TC.Register(obj)
      if not first then table.insert(out, ',') end
      first = false
      table.insert(out, '{"id":' .. TC.Q(id) .. ',"class":' .. TC.Q(cls)
        .. ',"parent":' .. (parentId and TC.Q(parentId) or 'null') .. ',"props":{')
      local pf = true
      for _, prop in ipairs(TC.PropsFor(cls)) do
        local value = TC.PropJson(obj, prop)
        if value ~= nil then
          if not pf then table.insert(out, ',') end
          pf = false
          table.insert(out, TC.Q(prop) .. ':{"t":' .. TC.Q(value.t) .. ',"v":' .. TC.Q(value.v) .. '}')
        end
      end
      table.insert(out, '}}')
    elseif obj ~= workspace then
      -- Do not enumerate children of unrelated/native objects such as Camera.
      return
    end
    local ok, children = pcall(function() return obj:GetChildren() end)
    if ok then
      for _, child in ipairs(children) do walk(child, id or parentId) end
    end
  end
  walk(workspace, nil)
  table.insert(out, ']}')
  __tc_send(table.concat(out))
end

function TC.Snapshot()
  pcall(buildSnapshot)
end

function TC.Remove(id)
  local obj = TC.Objs[id]
  if obj ~= nil then pcall(function() obj.Parent=nil obj:Remove() end) end
  if obj ~= nil then TC.Ids[obj] = nil end
  TC.Objs[id] = nil
end

function TC.ApplyCreate(id, class, parent, props)
  -- A late create echo can arrive after full sync.  Never duplicate an id:
  -- stale create props would overwrite newer values and win snapshot dedupe.
  if TC.Objs[id] ~= nil then return end
  local obj = Instance.new(class)
  TC.Register(obj, id)
  TC.SetProps(obj, props)
  if parent ~= nil and TC.Objs[parent] ~= nil then
    obj.Parent = TC.Objs[parent]
  else
    obj.Parent = workspace
  end
end

function TC.ApplyFull(state)
  for _, obj in pairs(TC.Objs) do pcall(function() obj:Remove() end) end
  TC.Ids = {}
  TC.Objs = {}
  for _, entry in ipairs(state) do
    local obj = Instance.new(entry.class)
    TC.Register(obj, entry.id)
    TC.SetProps(obj, entry.props)
  end
  for _, entry in ipairs(state) do
    local obj = TC.Objs[entry.id]
    if obj ~= nil then
      if entry.parent ~= nil and TC.Objs[entry.parent] ~= nil then
        obj.Parent = TC.Objs[entry.parent]
      else
        obj.Parent = workspace
      end
    end
  end
end

function TC.Camera()
  pcall(function()
    local a = TC.ParseNumbers(tostring(workspace.CurrentCamera.CoordinateFrame))
    if #a >= 3 then
      __tc_send('{"kind":"camera_local","pos":[' .. TC.Num(a[1]) .. ',' .. TC.Num(a[2]) .. ',' .. TC.Num(a[3]) .. ']}')
    end
  end)
end

function TC.Selection()
  local ids = {}
  local ok, selected = pcall(function() return game:GetService('Selection'):Get() end)
  if ok then
    for _, obj in ipairs(selected) do
      local id = TC.Ids[obj]
      if id ~= nil then table.insert(ids, TC.Q(id)) end
    end
  end
  __tc_send('{"kind":"selection_local","ids":[' .. table.concat(ids, ',') .. ']}')
end
'''.replace("__PREFIX__", self.client_id) \
    .replace("__CLASSES__", ",".join(lua_quote(c) for c in sorted(P.WHITELIST_CLASSES))) \
    .replace("__PROPS__", ",".join(lua_quote(p) for p in P.WHITELIST_PROPS))

    def _snapshot_lua(self):
        return "if __TC and __TC.Snapshot then pcall(__TC.Snapshot) end"

    def _create_lua(self, op):
        return ("if __TC and __TC.ApplyCreate then __TC.ApplyCreate(%s, %s, %s, %s) end" % (
            lua_quote(op.get("id")), lua_quote(op.get("cls", "Part")),
            lua_quote(op.get("parent")) if op.get("parent") else "nil",
            self._props_lua(op.get("props", {}))))

    def _value_lua(self, value):
        if not isinstance(value, dict):
            value = {"t": "string", "v": value}
        return "{t=%s,v=%s}" % (
            lua_quote(value.get("t", "string")), lua_quote(value.get("v", "")))

    def _props_lua(self, props):
        parts = []
        for prop, value in props.items():
            parts.append("[%s]=%s" % (lua_quote(prop), self._value_lua(value)))
        return "{" + ",".join(parts) + "}"

    def _set_prop_lua(self, op):
        return ("if __TC and __TC.SetProp then local o=__TC.Objs[%s] "
                "if o then __TC.SetProp(o,%s,%s) end end" % (
                    lua_quote(op.get("id")), lua_quote(op.get("prop")),
                    self._value_lua(op.get("value", {}))))

    def _reparent_lua(self, op):
        parent = op.get("parent")
        return ("if __TC then local o=__TC.Objs[%s] if o then "
                "o.Parent=(%s and __TC.Objs[%s]) or workspace end end" % (
                    lua_quote(op.get("id")),
                    "true" if parent else "false", lua_quote(parent)))

    def _delete_lua(self, op):
        return "if __TC and __TC.Remove then __TC.Remove(%s) end" % lua_quote(op.get("id"))

    def _full_sync_lua(self, state):
        entries = []
        for entry in state:
            parent = lua_quote(entry.get("parent")) if entry.get("parent") else "nil"
            entries.append("{id=%s,class=%s,parent=%s,props=%s}" % (
                lua_quote(entry.get("id")), lua_quote(entry.get("class", "Part")),
                parent, self._props_lua(entry.get("props", {}))))
        return "if __TC and __TC.ApplyFull then __TC.ApplyFull({%s}) end" % ",".join(entries)

    def _create_avatar_lua(self, peer):
        name = "TC_AVATAR_" + peer
        return (
            'local b=Instance.new("Part") b.Name=%s b.Size=Vector3.new(2,2,2) '
            'b.Anchored=true b.CanCollide=false '
            'b.BrickColor=BrickColor.new("Bright blue") b.Parent=workspace '
            'local h=Instance.new("Part") h.Name=%s h.Size=Vector3.new(1.2,1.2,1.2) '
            'h.Anchored=true h.CanCollide=false '
            'h.BrickColor=BrickColor.new("Bright yellow") h.Parent=workspace' % (
                lua_quote(name), lua_quote(name + "_HEAD")))

    def _move_avatar_lua(self, peer, pos):
        name = "TC_AVATAR_" + peer
        x, y, z = (float(v) for v in pos[:3])
        return (
            'local b=workspace:FindFirstChild(%s) local h=workspace:FindFirstChild(%s) '
            'if b then b.CFrame=CFrame.new(%s,%s,%s) end '
            'if h then h.CFrame=CFrame.new(%s,%s,%s) end' % (
                lua_quote(name), lua_quote(name + "_HEAD"),
                x, y, z, x, y + 2.2, z))

    def _remove_avatar_lua(self, peer):
        name = "TC_AVATAR_" + peer
        return ('for _,n in ipairs({%s,%s}) do local o=workspace:FindFirstChild(n) '
                'if o then o:Remove() end end' % (
                    lua_quote(name), lua_quote(name + "_HEAD")))

    def _selection_lua(self, peer, ids):
        # 2008 Studio has no native SelectionBox.  The mod-side Lua shim draws
        # peer highlights as local-only Parts; they are filtered from sync.
        prefix = lua_quote("TC_SEL_" + peer + "_")
        parts = [
            'if __TC and __TC.ClearSelectionBoxes then '
            'pcall(__TC.ClearSelectionBoxes, %s) end' % prefix
        ]
        for ident in ids:
            parts.append(
                'if __TC and __TC.SelectionBox then local o=__TC.Objs[%s] '
                'if o then pcall(__TC.SelectionBox, %s, o, "Bright green") end end' % (
                    lua_quote(ident), lua_quote("TC_SEL_" + peer + "_" + str(ident))))
        return " ".join(parts)

    # ---------------- UI-thread pump ----------------

    def _pump_windows(self):
        user32 = ctypes.WinDLL("user32")
        callback_type = ctypes.WINFUNCTYPE(w.BOOL, w.HWND, w.LPARAM)
        while self.running:
            handles = []

            def enum_cb(hwnd, _):
                proc = w.DWORD()
                user32.GetWindowThreadProcessId(hwnd, ctypes.byref(proc))
                if proc.value == self.pid:
                    handles.append(hwnd)
                return True

            user32.EnumWindows(callback_type(enum_cb), 0)
            for hwnd in handles:
                user32.PostMessageW(hwnd, 0, 0, 0)  # four arguments, always
            time.sleep(0.02)

    def _delayed_snapshot(self):
        time.sleep(1.5)
        if self.running:
            self._enqueue({"type": "lua", "code": self._snapshot_lua(),
                           "tag": "snapshot", "snapshot": True})

    def _ticker(self):
        tick = 0
        while self.running:
            if self.lua_ready:
                tick += 1
                if tick % 2 == 0:
                    self._enqueue({"type": "lua", "code": "if __TC then pcall(__TC.Camera) end", "tag": "camera"})
                    self._enqueue({"type": "lua", "code": "if __TC then pcall(__TC.Selection) end", "tag": "selection"})
                if tick % 4 == 0:
                    self._enqueue({"type": "lua", "code": self._snapshot_lua(),
                                   "tag": "snapshot", "snapshot": True})
            time.sleep(0.5)

    # ---------------- Frida script ----------------

    def _js(self):
        rows = self._rows()
        addr = lambda name: hex(rows[name])
        execute = addr("?executeInNewThread@ScriptContext@RBX@@QAEXHPBD0@Z")
        core = addr("?executeInNewThread@ScriptContext@RBX@@QAEXW4Identities@Security@2@PBD1V?$function1@IPAUlua_State@@V?$allocator@Vfunction_base@boost@@@std@@@boost@@V?$function2@XPAUlua_State@@IV?$allocator@Vfunction_base@boost@@@std@@@6@@Z")
        get_context = addr("?getContext@ScriptContext@RBX@@SAAAV12@PAUlua_State@@@Z")
        get_menu_bar = addr("?GetMenuBar@CXTPCommandBars@@UBEPAVCXTPMenuBar@@XZ")
        controls_add = addr("?Add@CXTPControls@@QAEPAVCXTPControl@@W4XTPControlType@@HPBDHH@Z")
        set_caption = addr("?SetCaption@CXTPControl@@QAEXPBD@Z")
        popup_bar = addr("?GetCommandBar@CXTPControlPopup@@UBEPAVCXTPCommandBar@@XZ")
        set_enabled = addr("?SetEnabled@CXTPControl@@UAEXH@Z")
        delay_redraw = addr("?DelayRedraw@CXTPCommandBar@@UAEXXZ")
        raise_prop = addr("?raisePropertyChanged@Instance@RBX@@QAEXABVPropertyDescriptor@Reflection@2@@Z")
        set_parent = addr("?setParent@Instance@RBX@@QAEXPAV12@@Z")
        push_cclosure = addr("?lua_pushcclosure@@YAXPAUlua_State@@P6AH0@ZH@Z")
        set_field = addr("?lua_setfield@@YAXPAUlua_State@@HPBD@Z")
        get_top = addr("?lua_gettop@@YAHPAUlua_State@@@Z")
        set_top = addr("?lua_settop@@YAXPAUlua_State@@H@Z")
        tostring_addr = addr("?lua_tolstring@@YAPBDPAUlua_State@@HPAI@Z")
        get_field = addr("?lua_getfield@@YAXPAUlua_State@@HPBD@Z")

        on_execute = addr("?OnExecute@CXTPControl@@UAEXXZ")
        on_execute_addrs = [on_execute]

        template = r'''
var ctx=null, L=null, tid=0, ident=0, send_registered=false, markedLua=null;
var queue=[], applying_remote=false, dirty_sent=false;
var menu_bar=null, command_bars=null, menu_wanted=false, menu_installed=false;
var our_controls={}, control_ptrs={};

var getMenuBar=new NativeFunction(ptr('__GET_MENU_BAR__'),'pointer',['pointer'],'thiscall');
var getTop=new NativeFunction(ptr('__GET_TOP__'),'int',['pointer']);
var setTop=new NativeFunction(ptr('__SET_TOP__'),'void',['pointer','int']);
var tostring=new NativeFunction(ptr('__TOSTRING__'),'pointer',['pointer','int','pointer']);
var getField=new NativeFunction(ptr('__GET_FIELD__'),'void',['pointer','int','pointer']);
var pushCClosure=new NativeFunction(ptr('__PUSH_CCLOSURE__'),'void',['pointer','pointer','int']);
var setField=new NativeFunction(ptr('__SET_FIELD__'),'void',['pointer','int','pointer']);
var invoke=new NativeFunction(ptr('__EXECUTE__'),'void',['pointer','int','pointer','pointer'],'thiscall');
var getContext=new NativeFunction(ptr('__GET_CONTEXT__'),'pointer',['pointer']);
var controlsAdd=new NativeFunction(ptr('__CONTROLS_ADD__'),'pointer',['pointer','int','int','pointer','int','int'],'thiscall');
var setCaption=new NativeFunction(ptr('__SET_CAPTION__'),'void',['pointer','pointer'],'thiscall');
var popupGetBar=new NativeFunction(ptr('__POPUP_BAR__'),'pointer',['pointer'],'thiscall');
var delayRedraw=new NativeFunction(ptr('__DELAY_REDRAW__'),'void',['pointer'],'thiscall');
var onExecute=new NativeFunction(ptr('__ON_EXECUTE__'),'void',['pointer'],'thiscall');
var tcSendName=Memory.allocUtf8String('__tc_send');
var tcMarkName=Memory.allocUtf8String('__TC_MARK');
var tcMarkValue=Memory.allocUtf8String('team-create-lua-state');

var tcSend=new NativeCallback(function(state){
  var top=getTop(state);
  try {
    if (top >= 1) {
      var lenp=Memory.alloc(4);
      var p=tostring(state,1,lenp);
      var n=lenp.readU32();
      if (!p.isNull() && n > 0 && n < 16*1024*1024) {
        send({kind:'lua_out', data:p.readUtf8String(n)});
      }
    }
  } catch(e) {
    send({kind:'error', message:'__tc_send: '+String(e)});
  } finally {
    setTop(state, top);
  }
  return 0;
}, 'int', ['pointer']);

function registerSend(){
  if (!L) return;
  var top=getTop(L);
  try {
    pushCClosure(L, tcSend, 0);
    setField(L, -10002, tcSendName);
  } finally {
    setTop(L, top);
  }
}

function currentContext(){
  // executeInNewThread is a thiscall.  The receiver captured at startup can be
  // replaced when Studio rebuilds its ScriptContext; resolve it from the live
  // lua_State on every UI-thread dispatch instead of trusting the stale one.
  if (L) {
    try {
      var fresh=getContext(L);
      if (!fresh.isNull()) { ctx=fresh; return fresh; }
    } catch(e) {}
  }
  return ctx;
}

function stateHasMark(candidate){
  if (!candidate || candidate.isNull() || candidate.toInt32() < 0x1000) return false;
  var top=0;
  try {
    top=getTop(candidate);
    getField(candidate, -10002, tcMarkName);
    var lenp=Memory.alloc(4);
    var p=tostring(candidate, -1, lenp);
    var n=lenp.readU32();
    return !p.isNull() && n === tcMarkValue.readUtf8String().length &&
      p.readUtf8String(n) === tcMarkValue.readUtf8String();
  } catch(e) {
    return false;
  } finally {
    try { setTop(candidate, top); } catch(e) {}
  }
}

function findLuaState(){
  // The bootstrap assignment `_G.__TC_MARK=...` goes through lua_setfield.
  // Capturing its lua_State is more reliable than scanning a ScriptContext,
  // which Studio may replace during startup.
  if (stateHasMark(markedLua)) { L=markedLua; return true; }
  if (!ctx) return false;
  for (var off=0; off<0x400; off+=4) {
    var candidate=null;
    try { candidate=ctx.add(off).readPointer(); } catch(e) { continue; }
    if (stateHasMark(candidate)) { L=candidate; return true; }
  }
  return false;
}

function markDirty(){
  if (applying_remote || dirty_sent) return;
  dirty_sent=true;
  send({kind:'edit_dirty'});
}

Interceptor.attach(ptr('__CORE__'), {
  onEnter: function(args){
    if (!ctx) {
      ctx=this.context.ecx;
      tid=Process.getCurrentThreadId();
      ident=args[0].toInt32();
      send({kind:'ready', ctx:ctx ? ctx.toString() : null, tid:tid});
    }
  }
});

// Capture the lua_State that wrote our marker.  The ScriptContext pointer can
// change during startup; the state that owns _G.__TC_MARK is the one we need.
Interceptor.attach(ptr('__SET_FIELD__'), {
  onEnter: function(args){
    if (markedLua) return;
    try {
      if (args[0].isNull()) return;
      if (args[2].readUtf8String() === '__TC_MARK') markedLua=args[0];
    } catch(e) {}
  }
});

Interceptor.attach(ptr('__RAISE_PROP__'), {onEnter: markDirty});
Interceptor.attach(ptr('__SET_PARENT__'), {onEnter: markDirty});

Interceptor.attach(ptr('__GET_MENU_BAR__'), {
  onEnter: function(){
    if (!command_bars) command_bars=this.context.ecx;
  }
});

Interceptor.attach(ptr('__SET_ENABLED__'), {
  onEnter: function(args){
    var self=this.context.ecx.toString();
    if (our_controls[self]) args[0]=ptr(1);
  }
});

__ON_EXECUTE_HOOKS__

function tryInstallMenu(){
  if (!menu_wanted || menu_installed) return;
  var controls=null;
  if (command_bars) {
    try { menu_bar=getMenuBar(command_bars); } catch(e) { menu_bar=null; }
  }
  if (!menu_bar || menu_bar.isNull()) return;
  try { controls=menu_bar.add(0xfc).readPointer(); } catch(e) { return; }
  if (controls.isNull()) return;
  try {
    var popup=controlsAdd(controls, 2, 0x9000, ptr(0), -1, 0);
    if (popup.isNull()) return;
    our_controls[popup.toString()]=0x9000;
    control_ptrs[0x9000]=popup.toString();
    setCaption(popup, Memory.allocUtf8String('Team Create'));
    var subbar=popupGetBar(popup);
    if (!subbar.isNull()) {
      var subcontrols=subbar.add(0xfc).readPointer();
      if (!subcontrols.isNull()) {
        var items=[[1,0x9001,'Host Session...'],[1,0x9002,'Join Session...'],
                   [1,0x9003,'Disconnect'],[1,0x9004,'Players & Chat...']];
        for (var i=0;i<items.length;i++) {
          var ctl=controlsAdd(subcontrols, items[i][0], items[i][1], Memory.allocUtf8String(items[i][2]), -1, 0);
          if (!ctl.isNull()) {
            our_controls[ctl.toString()]=items[i][1];
            control_ptrs[items[i][1]]=ctl.toString();
          }
        }
      }
    }
    delayRedraw(menu_bar);
    menu_installed=true;
    send({kind:'menu_ready'});
  } catch(e) {
    send({kind:'error', message:'menu: '+String(e)});
  }
}

function drain(){
  if (!ctx || Process.getCurrentThreadId() !== tid || queue.length===0) return;
  if (menu_wanted) tryInstallMenu();
  var action=queue.shift();
  if (action.type === 'snapshot') dirty_sent=false;
  applying_remote=!!action.suppress;
  try {
    if (action.type === 'lua') {
      if (!L && action.tag !== 'bootstrap') {
        send({kind:'error', message:'lua state unavailable'});
        return;
      }
      if (L && !send_registered) {
        registerSend();
        send_registered=true;
      }
      invoke(currentContext(), ident, Memory.allocUtf8String(action.code), Memory.allocUtf8String('Team Create'));
      if (action.tag === 'bootstrap') {
        if (!L) findLuaState();
        if (L && !send_registered) {
          registerSend();
          send_registered=true;
        }
        if (L) send({kind:'lua_state_found', L:L.toString()});
        else send({kind:'error', message:'lua state not found'});
      }
      send({kind:'done', tag:action.tag || ''});
    } else if (action.type === 'install_menu') {
      menu_wanted=true;
      tryInstallMenu();
    } else if (action.type === 'menu_click_test') {
      var control=control_ptrs[action.id];
      if (control) {
        send({kind:'menu_click_synthetic', id:action.id});
        onExecute(ptr(control));
        send({kind:'done', tag:action.tag || ''});
      } else {
        send({kind:'error', message:'menu control not found', tag:action.tag || ''});
      }
    }
  } catch(e) {
    send({kind:'error', message:String(e), type:(action ? action.type : ''),
      tag:(action ? action.tag : '')});
  } finally {
    applying_remote=false;
  }
}

for (var n of ['DispatchMessageW','DispatchMessageA']) {
  var p=Module.findExportByName('user32.dll', n);
  if (p) Interceptor.attach(p, {onEnter: drain});
}

function onHostMessage(message){
  if (message && message.kind === 'enqueue' && message.action) {
    queue.push(message.action);
  }
  recv(onHostMessage);
}
recv(onHostMessage);
'''
        hook_lines = []
        for address in on_execute_addrs:
            hook_lines.append(
                "Interceptor.attach(ptr('%s'), {onEnter: function(){ "
                "var id=our_controls[this.context.ecx.toString()]; "
                "if (id) send({kind:'menu_click', id:id}); }});" % address)

        return (template
                .replace("__GET_TOP__", get_top)
                .replace("__SET_TOP__", set_top)
                .replace("__TOSTRING__", tostring_addr)
                .replace("__GET_FIELD__", get_field)
                .replace("__PUSH_CCLOSURE__", push_cclosure)
                .replace("__SET_FIELD__", set_field)
                .replace("__EXECUTE__", execute)
                .replace("__GET_CONTEXT__", get_context)
                .replace("__CORE__", core)
                .replace("__CONTROLS_ADD__", controls_add)
                .replace("__SET_CAPTION__", set_caption)
                .replace("__POPUP_BAR__", popup_bar)
                .replace("__SET_ENABLED__", set_enabled)
                .replace("__DELAY_REDRAW__", delay_redraw)
                .replace("__GET_MENU_BAR__", get_menu_bar)
                .replace("__RAISE_PROP__", raise_prop)
                .replace("__SET_PARENT__", set_parent)
                .replace("__ON_EXECUTE__", on_execute)
                .replace("__ON_EXECUTE_HOOKS__", "\n".join(hook_lines)))

    # ---------------- modal UI ----------------

    def _build_ui(self):
        self.root = tk.Tk()
        self.root.withdraw()
        self.root.after(50, self._poll_ui_events)

    def _poll_ui_events(self):
        if self.chat_win is not None and self.player_text is not None:
            lines = [f"{p['name']}  [{p['id']}]" for p in self.peers.values()]
            self.player_text.delete("1.0", "end")
            self.player_text.insert("end", "Players:\n" + "\n".join(lines) + "\n")
        if self.root is not None:
            self.root.after(100, self._poll_ui_events)

    def _append_chat(self, text, system=False):
        if self.chat_text is None:
            return
        self.chat_text.config(state="normal")
        self.chat_text.insert("end", text + "\n")
        self.chat_text.see("end")
        self.chat_text.config(state="disabled")

    def _on_menu_click(self, ident):
        if ident == 0x9001:
            self._dialog_host()
        elif ident == 0x9002:
            self._dialog_join()
        elif ident == 0x9003:
            self._disconnect()
        elif ident == 0x9004:
            self._open_chat()

    def _dialog_host(self):
        port = simpledialog.askinteger("Team Create", "Host port:", initialvalue=self.port,
                                       parent=self.root)
        if not port:
            return
        import asyncio
        import relay
        server = relay.Relay(token=self.token)

        def serve():
            asyncio.run(server.run(host="0.0.0.0", port=port))

        threading.Thread(target=serve, daemon=True).start()
        self.host, self.port = "127.0.0.1", port
        time.sleep(0.3)
        self._connect_tcp()
        self._enqueue({"type": "lua", "code": self._snapshot_lua(),
                       "tag": "snapshot", "snapshot": True})

    def _dialog_join(self):
        host = simpledialog.askstring("Team Create", "Host:", initialvalue=self.host, parent=self.root)
        port = simpledialog.askinteger("Team Create", "Port:", initialvalue=self.port, parent=self.root)
        if not (host and port):
            return
        self.host, self.port = host, port
        self._connect_tcp()

    def _disconnect(self):
        with self.sock_lock:
            if self.sock:
                try:
                    self.sock.close()
                except Exception:
                    pass
                self.sock = None
        self.peers.clear()
        self.log("disconnected")

    def _open_chat(self):
        if self.chat_win is not None:
            self.chat_win.lift()
            return
        self.chat_win = tk.Toplevel(self.root)
        self.chat_win.title("Team Create - Players & Chat")
        self.chat_win.geometry("360x420+120+120")

        name_frame = tk.Frame(self.chat_win)
        name_frame.pack(fill="x", padx=8, pady=4)
        tk.Label(name_frame, text="Name:").pack(side="left")
        self.name_var = tk.StringVar(value=self.name)
        tk.Entry(name_frame, textvariable=self.name_var, width=20).pack(side="left", padx=4)
        tk.Button(name_frame, text="Set", command=self._set_name).pack(side="left")

        self.player_text = tk.Text(self.chat_win, height=7, state="disabled")
        self.player_text.pack(fill="x", padx=8, pady=4)

        self.chat_text = tk.Text(self.chat_win, height=12, state="disabled", wrap="word")
        self.chat_text.pack(fill="both", expand=True, padx=8, pady=2)

        entry_frame = tk.Frame(self.chat_win)
        entry_frame.pack(fill="x", padx=8, pady=4)
        self.chat_entry = tk.Entry(entry_frame)
        self.chat_entry.pack(side="left", fill="x", expand=True)
        self.chat_entry.bind("<Return>", lambda _: self._send_chat())
        tk.Button(entry_frame, text="Send", command=self._send_chat).pack(side="left", padx=4)

        self.chat_win.protocol("WM_DELETE_WINDOW", self._close_chat)

    def _close_chat(self):
        self.chat_text = None
        self.chat_entry = None
        self.player_text = None
        if self.chat_win is not None:
            self.chat_win.destroy()
        self.chat_win = None

    def _set_name(self):
        self.name = self.name_var.get().strip()[:64] or self.name
        self._send(P.OP_NAME, name=self.name)
        self.log(f"name set to {self.name}")

    def _send_chat(self):
        msg = self.chat_entry.get().strip()
        if not msg:
            return
        self.chat_entry.delete(0, "end")
        self._append_chat(f"{self.name}: {msg}")
        self._send(P.OP_CHAT, msg=msg)


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", default=str(DONOR / "run" / "RobloxQT.exe"))
    ap.add_argument("--host", default="127.0.0.1")
    ap.add_argument("--port", type=int, default=7777)
    ap.add_argument("--token", default="changeme")
    ap.add_argument("--name", default="Player")
    ap.add_argument("--headless", action="store_true")
    args = ap.parse_args()
    Bridge(args.exe, args.host, args.port, args.token, args.name, args.headless).run()


if __name__ == "__main__":
    main()
