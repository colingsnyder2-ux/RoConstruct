GOAL: Native 2008-06 client that behaves 1:1 with the original Roblox.exe (2008-06), built only from C++ sources with VS2008, then byte exact. Work stages in order; a stage is done only when its DONE line holds with a receipt (command + output file). Give progress and an ETA in every update. Never stop while a stage is open.

STAGE 0, Build provenance (stops fixes from vanishing). Root cause of today's regressions: the curated link list was deleted by disk cleanup and links were rebuilt from old lists, so fixes made after 12-01 (wait returning 2 values, ScoreHud, data globals, ContactUnit2008 header) silently fell out.
- One canonical link list, checked into git (work/native-client/link/canonical.rsp). Every exe is linked from it. Never regenerate it from scratch.
- A fix registry (work/native-client/link/fixes.json): one row per fix (source, obj, symbol or address, reason, test). The gate fails if any registered fix is missing from the link or is shadowed by an earlier provider in the map.
- Stale-object gate: every obj built from rebuild/ source is rebuilt when its .cpp or any included header is newer (dependency file per obj). Stage-dir objs from 12-01 (stage/a2517696 etc.) are audited once and replaced.
- Every link writes exe, map, rsp, link.log and SHA-256 receipts to out/one-build/run/ and the receipts go in git.
DONE: rebuild of the current working client from canonical.rsp gives the same map; fixes.json gate passes; 0 stale objs.

STAGE 1, Playable. Play Solo on a real place for 30+ s while the character walks, jumps and turns (work/donorfree-route/walk_test.py), with no crash and no script errors in the Roblox log.
- Restore lost fixes: YieldingThreadsResume2008 (wait returns elapsed, total), RefPropertyDescriptorVirtuals, the TypedPropertyDescriptor stopgaps, RenderSceneNew2008, ViewNewSurfaceMaterial2008, AutoRecover_00403ab0, AppUnit58CXmlSerializer, the GUI TopMenuBar and UnifiedWidgetLayout providers.
- Character scripts: Animate moves limbs, Health regenerates, Sound creates sounds (test_play_solo_character.py EXEC_PROBE passes).
DONE: walk_test PASS 3 runs in a row; EXEC_PROBE all true; 0 "Error:" lines other than test markers.

STAGE 2, Zero compile failures. Every rebuild/2008-06 and layout source compiles with its own native-flags (192 to 0; 186 were missing per-file -I/-D flags, so fix the runner, not the sources). Untangle donor-vs-2008 header conflicts (C2011 Body/Connector/SimBody, as in HumanoidStates3.cpp) with unit-local patterns or header ports.
DONE: failed_sources = 0 in a full census.

STAGE 3, Identity. Close original_identity_map conflicts (example: Surface::flat 005f1690 vs FaceInstance::reset; create<BodyGyro/BodyVelocity/Rocket/BodyPosition> mapped to Backpack ctors).
- Alias audit: all ~1933 /alternatename lines and *_alias.obj directives. Each alias target must be the function the original calls at that address (check: original call target == alias target address). Known bad: rotateY -> rotateAboutYGlobal (005df140) where the original calls 005df0c0. Delete chained aliases (A -> B -> C); link.exe resolves them unpredictably (putInPipeline vanished between two identical links).
- Placeholder names (func_XXXXXXXX, fn_XXXXXXXX, S_func_*, Unused, Frame, Signal analog types) replaced by real names and real types.
- Access-specifier mangling: callers and definitions must agree (AAE vs QAE, PAU vs PAV, struct vs class).
DONE: 0 identity conflicts; alias audit 0 wrong targets, 0 chained aliases.

STAGE 4, Clean link without FORCE. Baseline 1091 unresolved, 4787 duplicates in 993 obj pairs, 301 NULL vtable/RTTI placeholders, 2801 source-less objs.
- One canonical TU per class or symbol; drop standalone duplicates of compile-layout objs (G3DQuat, G3DRenderDevice, XTP*, Ogre*).
- Replace source-less objs (pre59xx unplaced libs, Unit_*, V4_*, AutoRecover_*) with real native C++ classes.
- Remove OneBuildDataZero and OneBuildDataGaps: each vtable, messageMap, CRuntimeClass, type_info and data pointer comes from the real class that owns it.
- No undersized fake .bss structs (004aae80.obj, UnclassifiedMisc{CX,CQ,CY,CB} overflowed into boost tss).
- No lib-member pull-order dependence: a symbol has one provider whatever the link order.
DONE: VS2008 link.exe without /FORCE: exit 0, 0 unresolved, 0 duplicates, no LNK4088, every remaining /alternatename passes the Stage-3 alias audit (alias target == the original call target, link/alias_audit.py). Owner decision 2026-12-07: proven aliases are fine for Stage 4; rewriting callers to remove them is a later source-cleanup step, not a Stage 4-6 blocker.

STAGE 4b, Recovery categories (batch bug-class passes that feed stages 3-5; run in parallel, max 3 agents). Baseline 2026-12-06 in brackets.
- Toy-name collision aliases: aliases whose placeholder target (??0S@@QAE@UArgument@@@Z, ?f@@YAPAXXZ ...) binds to another address's body (alias_audit.py collide pass, alias-collide.tsv) [17 WRONG, 148 UNKNOWN]. Fix with per-address unique names (Unit_ADDR pattern) or real natives.
- ABI-mismatch aliases (alias-audit.tsv abi) [24 rows: 5 real, 4 fixed; Function ctor 005618e0 open].
- RTTI names: vtables/COL/TypeDescriptors from the exe give Class + slot for placeholder functions (rtti_names.py, rtti-rename-candidates.tsv).
- Donor names: 2013 iOS symbolized pseudo-C (docs/GHIDRA_REFERENCE.md) matched by strings/call graph, marked // INFERRED.
- Near-miss byte exact: sources that compile "different", sorted by diff kind (regalloc, inlining, frame, flags), rc.py autovariants per class.
- Real data: OneBuildDataZero/OneBuildDataGaps globals [~770 + 80] replaced by named, initialized data from the owning class.
- STOPGAP recovery: rebuild/2008-06/native-classes STOPGAP sources [324, list in link/stopgap-list.txt] replaced by recovered originals (FunctorInst_* stay: VC9 SFINAE limit).
- Real libraries: CRT/MFC/boost/G3D/Ogre analog copies replaced by recipe-built server-exact libs (roc/libs.py). [2026-12-06: all recipe libs already linked from out/one-build/libs (zlib, zlib-winapi, libpng, jpeg, Lua, LuaCpp, Boost, G3D, G3D-GL; XTP/Scintilla from ms5956/ms5955); loose fresh/G3D* objs are census-exact bodies, keep (lib1 vetoed); table link/reallibs-inventory.tsv]
DONE: collide WRONG 0, abi real 0, every placeholder with RTTI or donor identity renamed, STOPGAP count 0 (except documented VC9 limits), OneBuildData* gone, analog lib copies of recipe libs gone; walk_test + EXEC_PROBE pass after each batch.

STAGE 5, Byte exact. 518 mismatched plus 97 mixed functions, class by class: native_check_runner run, then analyze --require-proof (score 100, diff 0, reloc 0/0, no data errors, verified call and ref bindings). "draft" (masked bytes match, identity unproven, like YieldingThreads::resume 00621590) does not count. Data: data_mismatch_scan.py with 0 real scalar, string, vtable or RTTI mismatches. Section layout, import table and resources compared with the original.
DONE: every function in the map proven exact; data scan 0; section and import diff 0.

STAGE 6, Behaviour 1:1 with the original. Same script, same place, both exes, compare outputs (behavior_oracle.py / api_parity_scorecard.py):
- Engine: physics (joints, contacts, ball/block, sleep, kernel stages), humanoid states (run, jump, climb, freefall, seated, dead, falling down, getting up), tools and backpack, explosions, BodyGyro/BodyVelocity/BodyPosition/Rocket, welds and hinges.
- Lua: wait/delay/spawn semantics, events and connections, Instance API, reflection properties (get/set every property of every class), Enum, errors and tracebacks.
- Data: open and save .rbxl and models, XML round trip byte identical to the original's output, content and asset loading, texture cache.
- Rendering: Ogre/D3D9 screenshots per test scene match the original (textures, decals, surfaces, sky, lighting, shadows, GUI); device lost and reset; resize; fullscreen.
- Studio and GUI: File menus, Explorer, Properties grid, toolbars, docking panes (XTP), drag/move/resize/rotate tools, grid edit, undo/redo (ChangeHistory), command bar, output window, insert and toolbox, IE/CHtmlView pages (hang on hidden desktop is intended).
- Network: server start, client join (RakNet), replication, chat, NetworkClient/NetworkServer, Replicator.
- Sound: FMOD sounds play, 3D position, stop on shutdown.
- Shutdown: clean exit with no crash (Case 0053 event_itemChanged null deref, Case 0052 exe+7), no leaks reported.
- Crash cases: 0052, 0053, 0054, 0056, 0062 retested and closed with a receipt each (0053/0054/0056 may already be fixed). PageHeap (verifier.dll) off on rgmain.dll for normal runs; Ogre 1.4.4 mFloatConstants overread documented.
- Long run: 30 min Play Solo plus 30 min Studio editing without crash or memory growth.
DONE: oracle diff 0 on the full scene suite; all features listed pass on the active desktop session.

STAGE 7, Reproducible release. Two clean rebuilds from an empty out/ give identical exe hashes. Fresh-checkout build script documented in docs/NATIVE_AGENT.md. Commit per finished family.
DONE: hashes equal; fresh checkout builds and passes stages 1 and 6.

RULES: Follow CLAUDE.md, docs/NATIVE_AGENT.md and docs/NATIVE_SWAP_BATCH.md (native task). Lease files before editing. Never use __emit, byte blobs, patched bytes or COFF patching. Inferred fields and names only when the original plausibly had them, marked // INFERRED. Fix bug classes in batches with static tools first; link rarely. Never delete files you did not create; back up before cleanup. Every fix goes in fixes.json in the same step.

## Live undefs at playsolo61 (8, 2026-12-06) - triage
- FunctionRef::operator== : no exe address (registry FunctionRef fns 00594400/470/4e0/680/6e0; gaps 00594310=ThreadRef::operator=, 00594740=shared_ptr holder ctor). Referencer is toy pre2592 ScriptContext obj; original likely has no out-of-line op==. Owner triage.
- @fn_004097c0@20 : 352B SEH GetVersionEx>=6 string builder, caller AutoRecover_00408a70. Needs native 0x409750, 0x569ae0, 0x5df620 first.
- _check : toy-only refs (00492320.obj, 00629ac0.obj, ?f@S@@QAEXHM@Z). No exe definer.
- Player::apply 004930d0 / Players::apply 004995d0 : AutoRecover drafts 46.65 / 40.66; need real recovery (+ fn_004984d0, fn_004974f0).
- Skipped by policy: BrickMesh 3-arg ctor, CApp::CreateGame (74.78), Ray::dummy (alias vetoed).
- Near-miss lane: cheap rows exhausted (near5 0 gains); remaining rows have logged rejected variants.
- apply1 (12-06): identity proven from 00578c20 target bytes: 0x578c6f jmp 004995d0 = Players::apply, 0x578c84 jmp 004930d0 = Player::apply (both thiscall ret 4). Apply1_Players.cpp 62.50 (by-value Array arg block construction differs); 004930d0 needs rewrite (callees 5d75a0, 598cb0, 5185f0). Not linked: non-exact.
- ver1 (12-06): 004097c0 = thiscall std::string member (this=string token, sret, address, suggestion; ret 0xc); deps 0x409750 Http::Http / 0x5df620 Http::~Http / 0x569ae0 Http::get already body_exact (pending-rsp-edits2 note stale). Http_004097c0.cpp (HttpNegotiation::negotiate, INFERRED names) 63.53: target uses biased EH frame (lea ebp,[esp-0x40]) with strings above SEH record + inlined OSVERSIONINFO init. Alias once exact: @fn_004097c0@20=?negotiate@HttpNegotiation@@QAE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PBD1@Z.
- rtti (12-06): rtti_apply.py applied 134/323 RTTI slot identities to registry (backup identity-registry.2026-12-06-pre-rtti.json); 65 skipped (low/medium conf, shared fn), 124 conflicts kept. Suspect: ~10 Creator addrs carry Script Creator name though RTTI differs (e.g. 00406020 = RunService Creator) - Stage 3 identity conflict to fix. 45 canonical.rsp lines reference the old placeholder names.
- data1 (12-06): data_classify.py -> data-classify.tsv. 267 linked g_ globals: 147 zero-correct (.data), 34 WRONG (nonzero in original, zero/wrong in ours: cat b*), 86 already ok, 43 single-class xref candidates. ~100 are untyped char[16] STOPGAP blocks; types from data_zero_audit are guesses, so no moves. 0x00973a2c = Name::getNullName local static nullNameFlag (belongs in that fn's obj). ATL CVarTypeInfo VT/pmField + AtlLimits _Min/_Max (105 syms) duplicated across dz7/Gaps_dz4/Zero2/Zero3.
- creator1 (12-06): creator_audit.py: 93/94 registry Creators named Script Creator were wrong; renamed from COL-verified vtables (backup identity-registry.2026-12-06-pre-creator.json). No canonical.rsp alias references. Open: shared_ptr<Object> return assumed for all variants; registry reformatted (indent=1, sort_keys).
- coll2 (12-06): collide_classify.py proof: WRONG 9 (6 live), DEAD 86, RIGHT 137, UNKNOWN 55 (vtable g_ aliases, @fn@N, alias-only toy names). Live WRONG without body: 00542e00, 00543640, 0054c640, 00541d90, 005618e0 (coll3 recovering).
- unit1 (12-06): unit_native.py: 76 local-class unit copies = 71 placeholder identity (no class to convert to), 4 superseded (relabeled), Unit_006a9450 XTPControlEdit 72.73.
- wrongdata1 (12-06): dz8 fixes 10/34 wrong-data globals; 24 point at undefined funclets/vtable slots.
- fn5618 (12-06): 005618e0 = boost::function<void(RequestResult,istream&)>::function<bind_t>(Functor,int) converting ctor (caller ContentProvider::load 00562f70 @00563002); 005616e0 = function2<...> ctor (assign_to inlined), only caller 005618e0. Inferred_005618e0.cpp 53%: our compile inlines function2 ctor into function<>; target keeps it out of line. Mangled: ??$?0V?$bind_t@XP6AXHAAV?$basic_istream@DU?$char_traits@D@std@@@std@@V?$function@$$A6AXHV?$shared_ptr@V?$vector@V?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator@V?$shared_ptr@VInstance@RBX@@@boost@@@std@@@std@@@boost@@@ZV?$allocator@X@std@@@boost@@@ZV?$list3@V?$arg@$00@boost@@V?$arg@$01@2@V?$value@V?$function@$$A6AXHV?$shared_ptr@V?$vector@V?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator@V?$shared_ptr@VInstance@RBX@@@boost@@@std@@@std@@@boost@@@ZV?$allocator@X@std@@@boost@@@_bi@2@@_bi@4@@_bi@boost@@@?$function2@XW4RequestResult@RBX@@AAV?$basic_istream@DU?$char_traits@D@std@@@std@@V?$allocator@X@4@@boost@@QAE@V?$bind_t@XP6AXHAAV?$basic_istream@DU?$char_traits@D@std@@@std@@V?$function@$$A6AXHV?$shared_ptr@V?$vector@V?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator@V?$shared_ptr@VInstance@RBX@@@boost@@@std@@@std@@@boost@@@ZV?$allocator@X@std@@@boost@@@ZV?$list3@V?$arg@$00@boost@@V?$arg@$01@2@V?$value@V?$function@$$A6AXHV?$shared_ptr@V?$vector@V?$shared_ptr@VInstance@RBX@@@boost@@V?$allocator@V?$shared_ptr@VInstance@RBX@@@boost@@@std@@@std@@@boost@@@ZV?$allocator@X@std@@@boost@@@_bi@2@@_bi@4@@_bi@1@H@Z
- abi1 (12-06): abishim_triage.py: 20/24 abi-shim lines not linked (mislabeled thunks/stubs). LuaBridge2008Instance.cpp + DataModelRecovery_00578ef0.cpp carry uncommitted pre-existing edits mixed with abi1 label edits - left uncommitted for owner review (LuaBridge STOPGAP setParent2 shim label must stay until on_newindex 0061bda0 is exact: 59.55). StopgapLuaPush2008 / ZN_SpatialChangeMinMax blocked.
- additem (12-06): CPropGrid::addItem<XItem<T>> 00439810/940/a70/ba0 stuck 65.65: original calls folded vector push_back 004213a0 out of line, ours inlines. Tried push_back variants, explicit instantiation, auto_inline(off) late, inline_depth 1-3: no change. Untried: auto_inline(off) at TU top before STL includes; call-site size/order.
- msvcp1 (12-06): 84 LNK4006 vs MSVCPRT.LIB(MSVCP90.dll): original imports 69 of them. Winners: roc-lib units unplaced/004908a0 (10), 004a6ea0 (8), 005a83b0 (8), 00407450 (2), analog lib pre5962_pre5872_analog_nodz.lib(0058f230) (40), hand fake std::string 004a6560 (1). Cause: roc/libs.py preprocess() runs /EP without _DLL (libs.py warns at 502-505), so std members are local COMDATs instead of __imp_. Fix = regenerate these units with _DLL via the openrbx-client-dll recipe; needs roc check (mining-side) to prove exactness - owner call.
