# 2008 browser client work

## Working WebAssembly Browser Client (whole-tree build)

Builds the recovered 2008 C++ engine (`DataModel`, `Workspace`, `SerializerV2`,
`Lua 5.1`, physics pipeline) to WebAssembly using the whole `native-classes/`
tree (excluding isolated matching fragments `AutoRecover_*`, `NetRecover_*`,
`StaticInit*`, `X<N>_*`, `_tmp_*`) with browser subsystem replacements linked
first (`BrowserFmodCompat.cpp`, `BrowserNetworkCompat.cpp`,
`BrowserPlatformCompat.cpp`) so native C++ updates flow in with zero per-file
manifest edits.

```
python rebuild/2008-06/wasm-client/build_browser_client.py            # fast relink (~8s)
python rebuild/2008-06/wasm-client/build_browser_client.py --rebuild  # incrementally recompile new/edited native-classes/*.cpp
node rebuild/2008-06/wasm-client/test_browser_client.cjs              # headless Edge WebGL + .rbxl + Lua 5.1 verification
python -m http.server 8088 --directory work/wasm-client/browser-build # open http://127.0.0.1:8088/
```

Verified in headless Microsoft Edge (2026-12-05): boots `DataModel`, loads real
2008 `.rbxl` maps (`Crossroads` 1,679 parts, `Happy Home` 1,310 parts, `SFOTH`
206 parts, `Balance` 5 parts), steps `DataModel::step(dt)`, runs Lua 5.1 in the
console, renders live `PartInstance` CFrames/sizes/BrickColors/shapes in WebGL,
and switches maps cleanly with 0 console/page errors.

Multiplayer recovery checks use isolated local servers and test browsers:
`node rebuild/2008-06/wasm-client/test_mp_physics_clock.cjs [client-build-dir]`
checks that moving parts catch up when latency improves. Set `TEST_SOURCE=1`
and run `test_mp_player_desync.cjs [client-build-dir]` to exercise walking and
the timebomb through a 1.5-second server stall. Optional `TEST_RESPAWN=1`,
`TEST_FORGE=1`, and `TEST_NO_STALL=1` cover respawns, rejected forged position
updates, and normal movement. `TEST_LAG_MS` adds client-to-server delay.

## Legacy diagnostic commands

The legacy scripts below remain for targeted diagnostics and unit tests. The
Castle demo stays a reference; its runtime renderer and scene are not
integrated. Shared `port_patches.py` prepares browser-compatible copies of
dependency headers. This does not run or translate RobloxQT.exe.

From the repository root:

```
python rebuild/2008-06/wasm-client/inventory.py
python rebuild/2008-06/wasm-client/probe_datamodel_parallel.py --native-profile --jobs 12
python rebuild/2008-06/wasm-client/link_datamodel.py --skip-probe --allow-multiple-definition
python rebuild/2008-06/wasm-client/link_datamodel.py --all-native-classes --allow-compile-failures --jobs 12 --allow-multiple-definition
python rebuild/2008-06/wasm-client/tls_smoke.py
python rebuild/2008-06/wasm-client/tls_browser_smoke.py
python rebuild/2008-06/wasm-client/dialog_smoke.py
python rebuild/2008-06/wasm-client/name_browser_smoke.py
python rebuild/2008-06/wasm-client/lua_browser_smoke.py
python rebuild/2008-06/wasm-client/test_fast_close.py
python rebuild/2008-06/wasm-client/test_find_definers.py
python rebuild/2008-06/wasm-client/test_audit_native_roster.py
python rebuild/2008-06/wasm-client/test_probe_source_compat.py
```

The probe caches objects using compiler dependency hashes, include-tree names,
toolchain hashes and object hashes. Unchanged units are reused; use
`python rebuild/2008-06/wasm-client/link_datamodel.py --clean` for a full rebuild.
`--jobs 12` prepares shared headers once, compiles independent source shards in
parallel, then runs the strict link. The link always reruns. Cache hits are not runtime proof.

The legacy inventory records source candidates in RobloxQT's result receipts, their
current hashes, missing receipts, and the count of converted object entries.
These are historical candidates, not the browser build manifest. The compile probe
recreates generated headers from current sources and applies browser-only
compatibility edits to those copies. `sources.json` lists current compile targets;
individual filenames can be passed to the probe. Per-unit logs and objects are in
`work/wasm-client/datamodel-probe/`. The manifest includes DataModel and engine
providers, recovered Wasm-only units from `recovered/`, Boost thread and signals
sources, and browser adapters. This is not a linked-provider
manifest. Compilation alone
would not prove linking, DataModel initialization, or map rendering.

`sources.json` is a curated DataModel probe list, not a full-client manifest or
a source snapshot. For the current recovered native tree, run
`python rebuild/2008-06/wasm-client/probe_datamodel_parallel.py --all-native-classes --jobs 12`.
That mode compiles every top-level `.cpp` in `rebuild/2008-06/native-classes`
and applies each file's `native-flags` profile. It does not use `layout/`.
To compile that tree and strictly link every object that compiled, including
when some translation units fail, run
`python rebuild/2008-06/wasm-client/link_datamodel.py --all-native-classes --allow-compile-failures --jobs 12 --allow-multiple-definition`.
Duplicate definitions are allowed; undefined symbols stay fatal. It is still a
DataModel-rooted diagnostic, not proof of full-client startup or runtime.

Prerequisites are existing local Emscripten, Ogre, G3D and Boost inputs.
The compatibility patch fails when expected source text
changes, so updates do not silently bypass the adaptation. Run the inventory
again after source updates; it reports current hashes and is not a file watcher.

Renderer audit starting point: Castle compiles selected recovered Ogre/RBX units,
but supplies its own WebGL compatibility layer and authored scene. The recovered
`OgreVisualEngine.cpp` is inactive, and `OgreRbxSceneManager.cpp` documents
unbuilt methods. Thus the demo does not establish 2008 renderer equivalence.
Compare recovered renderer providers and actual browser frames against the 2008
client before choosing any Castle rendering component.

The project's Lua 5.1.4 C++ module builds separately to Wasm. An isolated Edge
test executes closures, tables and protected errors. This tests the interpreter,
not the recovered Roblox ScriptContext, bindings, or multiplayer behavior.

The DataModel destructor/clear candidate now compiles with browser-only Lua and
platform header fixes. The link probe rebuilds the manifest and roots the actual
`DataModel::createDataModel(bool)` path with unresolved symbols treated as errors;
its diagnostics are in `work/wasm-client/datamodel-probe/link.log`. The strict
link does not pass yet, so DataModel initialization is not demonstrated.

The link-closure tooling is meant to be rerun as recovered sources change:

```
python rebuild/2008-06/wasm-client/autoclosure.py --rounds 12 --per-round 8
python rebuild/2008-06/wasm-client/audit_candidate_batch.py 16 --source-limit 200
python work/wasm-client/add_creators.py                  # close FactoryProduct<C>::Creator::create gap
python rebuild/2008-06/wasm-client/find_definers.py        # symbol -> compiled object
python rebuild/2008-06/wasm-client/find_source_definers.py # symbol -> candidate .cpp
python rebuild/2008-06/wasm-client/datamodel_browser_smoke.py
```

`autoclosure.py` ranks recovered `native-classes` units by the undefined symbols
they name, probes them, keeps only units whose object really defines a missing
symbol, and bans units that introduce duplicate definitions. Its state is in
`work/wasm-client/autoclosure-state.json`. `find_definers.py` maps a missing
symbol to the already-compiled object that defines it (an object outside the
manifest is the next unit to add). `find_source_definers.py` gives a text-only
candidate ranking when no object exists yet.

`audit_candidate_batch.py` compiles ranked recovered units in parallel, links
successful candidates together in a temporary manifest, saves diagnostics, then
restores the source manifest. It runs both a strict link and a duplicate-tolerant
diagnostic link, so duplicate errors cannot hide the full undefined-symbol set.
The summary reports old symbols resolved, new dependencies exposed, and duplicate
providers separately. Increase `--source-limit` to scan more than the default 40
text-ranked candidates in one parallel batch. New undefined symbols are dependencies to investigate, not
reasons to discard a source. Do not use `fast_close.py` to explore recovered sources:
its undefined-count-only rule can discard real providers that expose downstream
dependencies. Use it only for a deliberate final closure pass after candidate
dependencies and duplicate ownership are understood.

Browser-only compatibility units live beside this README and are listed under
`browser_sources`; they are not part of the recovered source tree:
`JointInstanceFramesBrowserCompat.cpp` supplies recovered C0/C1 getter behavior when no recovered JointInstance body is present; `RefPropDescriptorBrowserInstantiations.cpp` supplies the key virtuals for
reference-property specializations whose defining unit was not recovered,
`InstanceHandleBrowserCompat.cpp` supplies the out-of-line `InstanceHandle`
constructor, `G3DDebugBrowserCompat.cpp` replaces G3D's Win32 assertion
dialog with a console reporter, and `XmlNameValuePairBrowserCompat.cpp` supplies
the `XmlNameValuePair::isValueType<std::string>()` specialization. Compatibility edits to recovered *sources* stay
in `probe_datamodel.py` (per-file patches) and `compat_headers.py` (generated
header rules) so the checkout itself is never edited.
The browser header supplies the default `UIEvent` initialization documented by
the recovered 2008 Mouse constructor, allowing the Workspace unit to compile.
G3D support units compile from the recovered 2008 source tree, not the Castle
archive. Header and library fidelity still require validation against 2008.
Service creation currently uses the documented non-exact recovered stopgap.
The recovered network Peer, Client and Server units compile with browser-specific
RakNet header adaptations. Networking transport and multiplayer are not yet linked or
tested in Wasm; browsers cannot directly use the native UDP socket transport.
Boost uses the Emscripten pthread API; locking and thread behavior require a
browser runtime test and have not yet been established by compilation.
The TLS adapter uses pthread keys; Node and isolated Edge Wasm tests verify
independent keys and separate worker-thread values. The Edge test uses
cross-origin isolation and runs main in a worker. The client link probe is not
yet configured as a threaded build; broader browser threading remains untested.
The isolated Edge Name test compiles the recovered 2008 internment source and
checks identity, dictionary index, null name and cross-worker reuse. It does not
prove DataModel or client initialization.
World lifetime uses the recovered 2008 World and stage include profiles.
RootInstance compiles with a browser confirm adapter, but its PartInstance header
profile still requires comparison. The isolated Edge smoke test verifies both
confirmation outcomes and prompt text; the real insertion flow remains untested.
Compilation does not prove world layout, class integration, or runtime equivalence.

## Current strict-link status

- Selected manifest has 879 main source units, 3 source-reuse units, 2 recovered
  Wasm units, 9 Boost units, 25 browser units, and 29 Lua units: 947 link targets.
  One extra smoke entry is built only by `datamodel_browser_smoke.py`.
- Latest selected-manifest compile passed or reused cache for 918 C++ units and
  all 29 Lua units. Strict link with undefined symbols fatal and duplicate
  definitions allowed: **FAIL, 214 unique undefined symbols, 0 duplicate**
  (2026-12-04). DataModel creation does not link yet.
- Full top-level `native-classes/*.cpp` sweep covered 4,824 C++ units, including
  4,785 native-class files plus curated non-native inputs; 3,453 compiled or
  reused cache, 1,371 failed compile. Lua's 29 units were cached. No `layout/`
  sources were included.
- Broad link allowed duplicate definitions but stopped before undefined-symbol
  resolution: Wasm found conflicting `fn_005410b0` function types (`void` vs
  `int`). Three other function-type conflicts were warnings. A browser-only copy
  patch aligns the ignored-return declaration to `int`, and targeted compile
  passed. Next link exposed a fatal `Vector3::hashCode()` mismatch: two recovered
  callers modeled an extra EDX parameter. Browser copies now use actual G3D
  one-argument method ABI; focused tests pass and targeted compiles are queued.
- No DataModel initialization, place load, renderer frame, input/simulation, or
  recovered scripting runtime has been proven in a browser yet.
- Link inputs use response files for Windows command-line limits. Native source
  compatibility edits are generated in browser-only copies.

### Earlier closure history (point-in-time; not current counts)

- Baseline strict link before body-source integration (2026-12-03): `FAIL
  DataModel link`, **268 unique undefined, 0 duplicate**.
- Earlier manifest snapshot (222 recovered sources): `FAIL DataModel link`, **315 unique
  undefined, 0 duplicate** (`work/wasm-client/datamodel-probe/link.log`), after a
  full manifest compile and strict link. New body/physics sources are
  `PartInstanceProperties.cpp`, `PartInstanceCoordinate.cpp`, `BodyMovers.cpp`,
  `AppUnit5E4PrimitiveParts.cpp`, `AutoRecover_00630570.cpp`, and
  `ContactUnit2008Contact.cpp`. First three resolved 18 baseline symbols and
  exposed 38 dependencies; next three closed most of that dependency set, moving
  288 to 285 undefined with no duplicate providers. Keep this coherent group while
  tracing remaining dependencies. `PartInstanceProperties.cpp`'s generated
  browser copy uses 2008 contact iteration and enum ABI, and omits its `findParts`
  body because `DragUtilitiesPvsToPartsBrowserCompat.cpp` already provides that
  exact symbol. Browser copy of `ContactUnit2008Contact.cpp` omits its duplicate
  `Primitive::setCanSleep`; full 2008 primitive unit remains selected provider.
  `HumanoidCamera.cpp` also compiles after retaining its source-local 2008
  `Connector` declaration. Added it to preserve camera/render behavior: it resolves
  12 current symbols and exposes 13 dependencies, with 0 duplicate definitions.
  Added eight Humanoid/selection providers (`HumanoidStateStep.cpp`,
  `AppUnit454_2008WndServices.cpp`, `SelectionLifetime.cpp`,
  `InitStatics_PartInstance.cpp`, `HumanoidStates1Leaves.cpp`,
  `HumanoidStateTransition.cpp`, `ClassStaticsHumanoid2008.cpp`,
  `Inferred_00666da0.cpp`): they resolve 5 current symbols and expose 32
  dependencies, with 0 duplicate definitions. Keep state code as a dependency
  cluster; current count rises because recovered methods reference missing state
  constructors and helpers. Full strict gate at that stage compiled manifest and
  left 313 undefined, 0 duplicate.
  `WorldTicklePrimitive.cpp` then adds its verified world tickle body: resolves
  one current symbol, exposes `Primitive::getAssembly` and
  `SleepStage::onWakeUpRequest`, 0 duplicates. `PrimitiveLifetime.cpp` and
  `PrimitiveState.cpp` resolve 10 symbols and expose 11 lower-level body/world
  dependencies, 0 duplicates. Their generated browser copies use the actual
  `native-headers/part-embedded/v8world/Primitive.h`; duplicate setters stay with
  `AppUnit5E4PrimitiveParts.cpp`. Full strict gate leaves 315 undefined,
  0 duplicate.
  `find_definers.py` maps 42 baseline undefined symbols to already-compiled
  objects outside the manifest; 226 had no provider among compiled objects.
- Earlier batch audit (2026-12-03): 21 of 37 ranked sources compile; 16 fail with
  browser compile errors. Linking viable candidates together after removing
  duplicate bodies clears duplicates but exposes 390 unresolved symbols,
  including 149 new dependencies. This confirms candidate code must be explored
  as a dependency set; undefined-count-only rollback loses useful providers.
- Native one-build comparison (2026-12-03): latest `STATUS.json` finished at
  12:02. Its native source step succeeded; input roster has 744 unique `.cpp`
  names (748 lines), built with MSVC 2008. Separate layout status last
  reported 2,194/2,194 at 09:09. `onebuild.exe` is still partial: autoresolve and
  final link steps failed; report has 388 unresolved symbols, 2,429 duplicate
  definitions, 240 native stopgap sources, and 25 rescued analog objects. Exe
  hash `0631582e...` differs from last runtime test hash `75dfa340`, so current exe
  has no matching runtime proof. `one-build-native-sources.txt` is useful candidate
  roster, not a Wasm object source: compile recovered `.cpp` files under Emscripten
  and keep Windows COFF objects out of Wasm link.
- Closed: `FactoryProduct::Creator::create`, `FactoryProduct`, `NonFactoryProduct`,
  `StringConverter<T>`, `TypedPropertyDescriptor<T>`, `RefPropDescriptor`,
  `DragUtilities`, `Debugable` typeinfo/vtable, `Workspace::{verifyCamera,
  find<Workspace>,showHashGrid,showWorldCoord}`, `Selection::{addToSelection,
  removeFromSelection,isSelected,setSelection}`, `PartInstance::findParts`,
  `DragUtilities::pvsToParts`, `ServiceProvider::find<Workspace>(const Instance*)`.
- Browser-only shims (not recovered edits): `FactoryProductClassNameBrowserCompat`,
  `StringConverterContentIdBrowserCompat`, `TypedPropertyDescriptorBrowserCompat`,
  `RefPropDescriptorBrowserInstantiations`, `InstanceHandleBrowserCompat`,
  `G3DDebugBrowserCompat`, `XmlNameValuePairBrowserCompat`,
  `DragUtilitiesPvsToPartsBrowserCompat`, `WorkspaceDebugFlags-
  BrowserCompat`, `ServiceProviderFindWorkspaceBrowserCompat`, `ServiceProviderCreate-
  SelectionBrowserCompat` (not in manifest), `DebugableDump`/`MetadataContainers-
  Lifetime` (recovered), plus `DragPrimitiveBounds`, `TypedPropertySpecializations2008`,
  `NetworkPlayer`, `MetadataContainersLifetime`, `RefPropDescriptorGetRefValue`
  per-file patches.
- `autoclosure.py` batch mode is **net-negative** in the ~291 tail (it ADDs units
  that pull in more and drops duplicates); a `--per-round 32 --rounds 50` sweep
  worsened ~291 -> ~356. Recovered units that can't link in browser:
  `StopgapLuaPush2008` (Lua), `*Creators`/`AppUnit418`/`FactoryProductCreators2008Html`
  (`afxwin.h` MFC), `AppUnit48C_2008Services`/`AppUnit418_2008Creators`/`PartInstanceProperties`/
  `HumanoidCamera`/`Metadata*` (MSVC `_Container_base_*`, `template<>`, `_snprintf`,
  `SimBody/Cofm/Body` redefinition, 3-arg `Creatable::create`, `_Vector_*_iterator`,
  `#ifdef`-gated bodies, `static_cast<const char*>(0)`, ...).
- Known differences: no playable client yet; no `DataModel::createDataModel` runtime;
  no `datamodel_browser_smoke`; no place load/render; no input/simulation; no
  scripting/UI; networking transport not linked; `__declspec`/`forceinline` shims;
  wasm32 sizeof differs from 2008 MSVC layout (size self-checks dropped per-file).
  Browser GUID scope uses Web Crypto UUIDv4; monotonic GUID index is single-threaded
  and has not been runtime-checked against the Windows `CoCreateGuid` path.





