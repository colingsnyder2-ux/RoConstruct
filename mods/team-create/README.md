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
- Full snapshots are taken every two seconds with deduplication; edit hooks
  request an immediate snapshot. Periodic camera/selection reads were removed:
  they destabilized the 2008 client in longer sessions, so this build publishes
  no camera position from Lua. Presence is shown as peer names in the
  Players & Chat window rather than as camera-driven 3D avatars.
- The avatar code path remains available for inbound camera ops (local-only
  parts whose bodies/heads follow a peer camera), but the shipped configuration
  does not publish camera ops. Peer selection is drawn with local-only
  `TC_SEL_*` parts when a `SELECT` op arrives. Neither avatars nor overlays are
  synced.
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
and avatars avoid `Archivable` and `Ball`. Reading
`workspace.CurrentCamera.CoordinateFrame` or calling `Selection:Get()` works
once, but polling either one repeatedly produced native errors and stalled
peers; both are left unpolled in the delivered bridge.

## Tests

Evidence from the delivered bridge (under `work/team-create/`, ignored by Git):

- `test_two_final3.out` — two real Studios: late full sync, live rename,
  textual presence (`b_avatars` lists only the peer), chat, player names,
  peer `TC_SEL_*` overlay (`sel: "true"`), zero tagged errors.
- `test_edits_b_to_a_final.out` — B→A move/resize/recolor/rename/create/
  reparent/delete/`Script.Source` checklist all true, zero tagged errors.
- `test_menu_final.out` — native XTP menu installed; ids `0x9000`–`0x9004`
  dispatched; zero tagged errors. The `OnExecute` hook did not fire in the
  harness, so this uses synthetic menu dispatch rather than a real mouse click.
- Late join with a third client was observed in several 120s runs, but the full
  gate is **not consistently green** (see below).

Known stability limitation: the 120s, three-client editing gate
(`test_three_stability.py`) passed 3/3 in earlier no-poll runs
(`test_three_120s_origthread_nopoll1-3.out`), but the final runs
(`test_three_120s_deliverable1-3.out`) were 0/3: one peer intermittently lagged
a tick, two runs showed native access violations (`0x0`, `0x545f439f`), and one
stalled with no tagged errors. Runs with the original polling were also 0/3 on
recheck. Treat long three-client sessions as best-effort on this 2008 build.

The `debug_*.py` / `probe_*.py` scripts and older `*.out` files in that folder
are exploratory artifacts from the 2008 API investigation, not part of the
verification gate.
