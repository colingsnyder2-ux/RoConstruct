# Team Create (external mod)

External, optional multiplayer “Team Create” for Roblox Studio 2008. It does not
edit RoConstruct C++ source: one Frida script is attached per Studio process and
traffic goes through a small asyncio TCP relay.

## Layout

- `bridge.py` — per-Studio Frida bridge, Lua/XTP calls, sync, avatars, chat, UI.
- `relay.py` — token-authenticated framed relay with player list and late-join full sync.
- `protocol.py` — op codes, framing, class/property allowlists.
- `cli.py` — `teamcreate host|join` launcher.
- `teamcreate.cmd` — Windows launcher wrapper.
- `PLAN.md` — architecture, verified 2008 constraints, test checklist.

The harnesses and raw evidence under `work/team-create/` are not part of the mod.

## Usage

```bat
python mods/team-create/cli.py host --port 7777 --token secret
python mods/team-create/cli.py join --host 127.0.0.1 --port 7777 --token secret --name Alice
python mods/team-create/cli.py join --host 127.0.0.1 --port 7777 --token secret --name Bob
```

The first client becomes the relay host; its snapshot is cached and sent to
late joiners. Studio is spawned with `-script "local _=workspace"` so the
injected Lua bootstrap runs at startup.

## Native menu

A Codejock XTP “Team Create” popup is installed next to Help with:

- `Host Session...`
- `Join Session...`
- `Disconnect`
- `Players & Chat...`

Item IDs are `0x9000`–`0x9004` in the order above. The menu bar is looked up
again through `GetMenuBar(command_bars)` on each UI drain; a cached pointer went
stale during earlier runs. Host/Join/Chat dialogs are created only from menu
clicks.

All native/Lua/XTP calls run on the Studio UI thread inside the
`DispatchMessageW`/`DispatchMessageA` drain. There is exactly one
`create_script()` call per process and `qt.map` is parsed once.

## Sync model

- Lua emits a stable `id -> Instance` map in `_G.__TC.Ids` / `_G.__TC.Objs`.
- A snapshot fallback in Python detects create/rename/move/resize/recolor/
  reparent/delete changes and sends framed ops. The Lua walker only inspects
  whitelisted classes and does not recurse into unrelated native objects such
  as `Camera`.
- Remote ops are applied through `__TC.ApplyFull`, `__TC.ApplyCreate`,
  `__TC.SetProp`, `__TC.Remove`, and `__TC.Register`. `ApplyCreate` is
  idempotent so a late create echo cannot duplicate a full-synced object.
- IDs applied from the relay are marked in `remote_touched` and skipped once by
  the next local snapshot. This is deliberately per-ID: `applying_remote` only
  suppresses outbound edit hooks and never prevents remote Lua from running.
- Camera and selection are broadcast every second; full snapshots are taken
  every two seconds with deduplication.
- Avatars are local-only parts whose bodies/heads follow peer cameras. Peer
  selection is drawn with local-only `TC_SEL_*` parts. Neither is synced.
- `__TC.SelectionBox` is a documented mod-side Lua shim: it creates a local-only
  `Part` overlay sized/positioned from the adornee. No native `SelectionBox`
  class or C++ port is used.

## Verified 2008 client limitations

The following are verified against `work/donorfree-route/run/RobloxQT.exe`:

- `SelectionBox` does not exist in this build. `Instance.new("SelectionBox")`
  returns a bogus `Script Context` userdata and any property access raises a
  native `system error`/access violation.
- `Selection:Set`, `Selection:Add`, and `Selection:Remove` are broken or absent;
  `Selection:Get()` works.
- Assigning `Instance.Archivable` raises a native `system error`.
- Uppercase `obj.ClassName` and `obj:IsA(...)` crash; lowercase `obj.className`
  is safe.
- Applying properties to the wrong class (e.g. `Source` or `Value` on `Part`)
  causes native SEH, not a catchable Lua error.
- `Enum.PartType.Ball` / `Shape` is not reliably usable here; avatar heads are
  plain cubes.
- `Instance:Destroy()` raises a native `system error`. Deletes use
  `Parent = nil` followed by `:Remove()`, with the object held in a local
  variable so unparenting cannot make a second name lookup return nil.
- Frida surfaces Lua parse errors and native crashes both as generic
  `Error: system error`.

Peer highlights therefore use local-only `TC_SEL_*` parts filtered from sync,
and avatars avoid `Archivable` and `Ball`.

## Tests

Final evidence (under `work/team-create/`, ignored by Git):

- `test_two_marked2.out` — two real Studios: full sync, live rename, avatars,
  chat, player names, peer selection, zero tagged errors.
- `test_edits_marked.out` — move/resize/recolor/reparent/delete/`Source`
  checklist on two real Studios, zero tagged errors.
- `test_menu_final5.out` — native XTP menu installed; ids `0x9000`–`0x9004`
  dispatched; zero tagged errors. The `OnExecute` hook did not fire in the
  harness, so this uses synthetic menu dispatch rather than a real mouse click.
- `test_three_final5.out` — third-client late join plus 60s stability, zero
  tagged errors.

The `debug_*.py` / `probe_*.py` scripts and older `*.out` files in that folder
are exploratory artifacts from the 2008 API investigation, not part of the
verification gate.
