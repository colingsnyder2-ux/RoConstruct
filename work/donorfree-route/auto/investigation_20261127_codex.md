# Investigation 2026-11-27

## R7 / hinge

- The `SubEntity` and `RbxSubEntity` RTTI descriptors in `func_0067daf0` point to the corresponding named descriptors in the linked map. Its indirect `call ebp` resolves to `Ogre::SubEntity::getSubMesh` in both original and relinked client. These observations do not prove all RTTI structures are correct.
- Frida on the hinge repro observed both a registered sphere key subsequently used successfully and, in a separate run, an unregistered second lookup (`0x676e69`). Instrumentation timing changed observed behavior; capture the corresponding object and writer before concluding why it is invalid. Temporary probes/logs: `%TEMP%\roc_sphere_probe*.py`, `%TEMP%\roc_sphere_probe*.txt`.
- Startup can take over 20 seconds in these probes; early Run commands may not reproduce the failure. Avoid concluding success from process survival alone.

## Additional reported regressions

- New Part displays weld-like top instead of studs.
- Explosion particles are white instead of textured.
- Loaded map parts default to 2x2x4 and lose properties (color may survive). User was asked for a sample map path.
- The scorecard's save/load row checks interactive survival, not loaded property values. Its score does not establish round-trip property fidelity.
- `auto/test_open.rbxl` contains duplicate surface property names and an empty `<Enum name="FormFactor">`; provenance not yet verified. Do not assume this file caused the user's issue. `auto/interactive_test.rbxl` has no duplicate property names for its first Part.

## Confirmed map size regression

- User sample: `C:\Users\colin\OneDrive\Documents\roblox junk\OnlyRetroRobloxHere-v1.2.0.1\maps\Base\2008E\Miners Haven.rbxl\Miners Haven.rbxl` (the path ending in `.rbxl` provided first is a directory containing this file).
- Original size descriptor initializer at `0x7f49c8` names it `size`, not `Size`. `StubLive_DescStatics.cpp` now matches it.
- `auto/map_size_test.py`: original and rebuilt client both load and retain 112 x 0.4 x 496 from a lowercase-size fixture after the fix. The user's full map invoked the setter 7,472 times, including that size and 12 x 12 x 12. Other properties remain to be checked.

## Colliding converted data bindings

- `auto/collision_alias_audit.py` finds converted functions whose data symbols still resolve to targets shared by distinct original globals; unlike alias filtering this inspects COFF relocations. 70 raw objects flagged, 25 entries ambiguous. Link passes may already repair candidates: e.g. `PartInstance::reportTouches` correctly references `event_Touched` in the linked image. Verify each candidate before changing it.
- `auto/collision_pilot.json` redirects cylinder and explosion material references to their own constructed storage. `auto/renderer_storage_test.py` verifies those linked addresses. Runtime/visual verification remains.

## Reordered switch cases

- `auto/switch_table_audit.py` found reordered local jump destinations in eight converted functions, including `Part::updateMesh`, keyboard controllers and geometry. `auto/switch_table_audit.json` records the validated cases. `switchfix.py` repairs their COFF label relocations; no target instruction bytes are patched. `auto/switch_table_test.py` checks linked destinations against the original. Before repair all 15 recorded table ranges failed.
- Full features original reaches R7 (10 passes). Pilot build produced no Explorer roots, so its R7 result is inconclusive; investigate window closure or harness behavior.

## Post-relink verification

- `auto/switch_table_test.py`: all 15 audited ranges across eight functions now match original destinations. `auto/renderer_storage_test.py`: cylinder + explosion use their own constructed globals.
- `auto/explosion_texture_test.py`: both clients enter explosion draw and open `explosion.png`. This does not prove the final pixels look identical.
- `auto/map_properties_test.py`: original passed seven checks; rebuilt passed six, failing `TopSurface == Enum.SurfaceType.Studs`. Both values print `Enum.SurfaceType.Studs`, and each equals itself on repeated lookup; likely distinct enum item identity. Position, size, anchored, collision, transparency and color passed. Current test includes two additional identity checks (9 total).
- Full-features regression on original reached R7; rebuilt still had no Explorer roots after 60 seconds. `auto/r7_trace_codex.log` / `auto/throwtrace_codex_r7.json` contain subsequent throw diagnostics when available.
- R7 tracing identified `Invalid type SurfaceType for enum TopSurface`; the script fails before R7, and error cleanup then closes its document. `auto/enum_probe.log` shows two distinct `SurfaceType` descriptors (`dat_0097af40` and native `doSingleton`) behind identically named enum items. Pilot: rename converted `func_005ed5c0` definition and redirect its callers to native `EnumDesc<SurfaceType>::doSingleton`. `auto/surface_enum_binding_test.py` failed before relink; verify it and the map/R7 tests after.
