# Team Create — plan and verification notes

## Architecture

- **Relay** (`relay.py`): asyncio TCP, token auth, length-framed messages,
  monotonic sequence numbers, player-list broadcast, cached host snapshot and
  `full_sync` for late joiners. Live ops use `P.frame(...)`; raw JSON broadcast
  was a bug and has been fixed.
- **Bridge** (`bridge.py`): one Frida script and one `create_script()` per
  Studio process. `qt.map` is parsed once. Lua/XTP/native calls are queued and
  drained only on the captured UI thread in `DispatchMessageW`/`DispatchMessageA`.
- **Lua discovery**: the bootstrap assignment `_G.__TC_MARK` is observed through
  a `lua_setfield` hook, which captures the owning `lua_State`. Before each
  `executeInNewThread` call the `ScriptContext*` is refreshed with
  `ScriptContext::getContext(lua_State*)`; the old captured pointer could go
  stale. A scan of the initial context remains as a fallback.
- **Lua bridge**: `__tc_send(json_string)` C closure registered with
  `lua_pushcclosure`/`lua_setfield`. Every Lua read restores the stack with
  `lua_gettop`/`lua_settop`.
- **Native menu**: Codejock XTP popup installed from a fresh
  `GetMenuBar(command_bars)` lookup in the UI drain; item ids
  `0x9000`–`0x9004` in source order.
- **Snapshots**: Lua emits class-filtered JSON with stable ids in `_G.__TC.Ids`
  and `_G.__TC.Objs`; Python diffs snapshots into relay ops. Snapshot walking
  checks `className` first, skips local `TC_AVATAR_*` / `TC_SEL*` parts, and
  does not recurse into unrelated classes such as `Camera`.
- **Echo suppression**: IDs received from the relay are added to
  `remote_touched` and skipped once by the next local snapshot. `ApplyCreate`
  returns early for an existing ID. This fixed the duplicate-instance race
  seen with a third client. `applying_remote` still never suppresses
  `_run_lua()`; remote ops always execute their Lua.
- **Overlay shim**: `__TC.SelectionBox` is a mod-side Lua helper that creates
  local-only `Part` outlines and is filtered from sync. No native
  `SelectionBox` class or C++ port is used.
- **Throttling/feedback**: snapshots are taken every 2s with
  `snapshot_pending` dedupe; broad `edit_dirty` hooks request immediate
  snapshots, but Python does not gate edits on a local-dirty flag because 2008
  `Name` edits do not always raise that hook. Camera/selection polling was
  removed: repeated `CurrentCamera.CoordinateFrame` and `Selection:Get()` reads
  destabilized 2008 in longer sessions.
- **Avatars/chat/names**: the inbound camera path can still move local-only
  cube avatar parts, but no camera ops are published by the delivered bridge;
  presence is the peer list in the Players & Chat window. Chat and player names
  are relayed and shown there; the name field calls `OP_NAME`.

## Verified 2008 constraints

Confirmed against `work/donorfree-route/run/RobloxQT.exe` and the original
`RobloxOrig.exe`:

1. `SelectionBox`, `Adornee`, and `SurfaceColor3` are not present in either
   binary or `qt.map`. `Instance.new("SelectionBox")` returns a userdata that
   stringifies as `Script Context`; property access raises native
   `system error`/access violation.
2. `Selection:Set`, `Selection:Add`, and `Selection:Remove` cannot be used;
   `Selection:Get()` works for reading local selection.
3. `Archivable = false` on a `Part` raises native `system error`.
4. `obj.ClassName` (uppercase) and `obj:IsA(...)` crash; use lowercase
   `obj.className`.
5. Properties must be class-specific. `Source`/`Value` on `Part` and unknown
   enum/property names cause native SEH, which `pcall` cannot catch.
6. `Enum.PartType.Ball` / `Shape` is not reliably usable; avatar heads use
   plain cube parts.
7. `Instance:Destroy()` raises native `system error`. Deletes use
   `Parent = nil` then `:Remove()`, with the instance held in a local variable.
8. Frida reports both Lua parse errors and native crashes as generic
   `Error: system error`; tagged actions/trace sends are needed to localize
   failures.

## Design consequences

- Peer selection uses local-only `TC_SEL_*` overlay parts instead of a native
  `SelectionBox` or mutating real part `Transparency`.
- Avatars are local-only `TC_AVATAR_*` parts and never set `Archivable` or
  `Shape`.
- Snapshots use `obj.className` and `TC.PropsFor(class)`.
- Generated Lua property tables use `["Name"]={...}` syntax. The earlier
  `"Name"={...}` form was invalid Lua and caused `ApplyFull` to fail before
  its first trace.
- Live relay messages use `P.frame(...)`; sending raw JSON caused clients to
  ignore all create/set/camera/chat ops.
- Remote create/prop/reparent/delete ops are marked by ID so late-join echoes
  cannot resurrect duplicates. No global apply-suppression is used.
- Delete Lua keeps a local reference (`local o=...; o.Parent=nil; o:Remove()`);
  re-looking up the object after unparenting returns nil in 2008.
- The edit harness applies delete and `Source` as separate tagged actions,
  because a native error in the delete statement otherwise hid later edits.

## Rejected experiments

Tried and rejected while stabilizing the 2008 client (do not re-apply blindly):

- Continuous camera/selection polling from `_ticker`: native errors and stalled
  peers after roughly 30–70s. Baseline-with-polling recheck was 0/3 on the 120s
  gate.
- One-shot camera+selection presence, static camera point, selection-only
  one-shot, and slow polling: all produced mixed or failing 120s runs.
- Lua `wait()` loop, `spawn(...)`, `RunService.Stepped`/`RenderStepped`, direct
  `luaL_loadbuffer`/`lua_pcall`, UI-thread capture, startup-created `Script`
  with `Source`: unstable or non-functional in this build.
- Snapshot watchdog / `dirty_sent` / snapshot-cadence changes: made the
  one-tick lag worse (0/3 on the 120s gate); reverted.
- Synthetic `menu_click_test` dispatch remains the only available harness
  verification because real XTP `OnExecute` clicks did not fire there.

## Test checklist and final evidence

Gates on the delivered bridge, with two/three real Studio windows:

1. Both clients report `frida ready`, `lua state found`, and
   `native Team Create menu installed` — `test_two_final3.out`.
2. A starts with one synced part; B receives the full sync and finds the
   renamed instance — `test_two_final3.out`.
3. Live rename produces `set-prop` on B; textual presence, chat, player names,
   and a peer `TC_SEL_*` overlay (`sel: "true"`) are present with zero tagged
   errors — `test_two_final3.out`.
4. Move/resize/recolor/rename/create/reparent/delete/`Source` all reach B with
   zero errors on both clients — `test_edits_b_to_a_final.out`.
5. XTP ids `0x9000`–`0x9004` install and dispatch through the synthetic menu
   path with zero errors — `test_menu_final.out`.
6. Third-client late join and 120s editing: **not consistently green**. Earlier
   no-poll runs passed 3/3 (`test_three_120s_origthread_nopoll1-3.out`), but the
   delivered runs (`test_three_120s_deliverable1-3.out`) were 0/3: intermittent
   one-tick lag, two native access violations (`0x0`, `0x545f439f`), and one
   stall with no tagged errors.

`OnExecute` did not fire for the synthetic/direct harness calls, so item 5
verifies the menu actions rather than a real mouse click. A real user click
through Studio's message loop remains unverified in this environment.

## Status notes

- Items 1–5 pass on the delivered bridge. The earlier duplicate instances on
  third-client join, stale menu pointer, `Enum.PartType.Ball` error, and
  native-crashing snapshot walker were fixed and retested.
- Long three-client sessions remain flaky on this 2008 build; treat item 6 as
  a known limitation, not a passing gate. Short two-client sessions and the
  functional checklist are stable in the captured evidence.
- Remaining limitations are inherent to the verified 2008 client: no literal
  native `SelectionBox`, no reliable selection mutation methods, no safe
  repeated camera/selection reads, presence shown textually instead of via
  3D camera avatars, and no real mouse-click verification for the XTP menu.
- `work/team-create/debug_*.py`, `probe_*.py`, and older `*.out` files are
  exploratory artifacts. They are not part of the mod or the final gate.
