# Client byte-exactness evidence

Static percentages use different denominators and inferred identities; there is no overall literal byte-exact percentage.
Runtime survival does not prove behavior. Keyboard shortcuts were not exercised when the client could not take foreground.
The five API parity failures (`stringvalue_default`, `weld_part0`, `weld_part1`, `weld_c0`, `weld_c1`) are identical in the untouched baseline and all audited candidates; they are pre-existing, not new candidate mismatches.
No main build was replaced; the evidence/tooling branches were pushed.
Mew's 22 listed native files are present byte-for-byte from his integration branch, but they are uncommitted and not linked/runtime-proven; they were not silently folded into an accepted candidate.
The donor-free relink path has an opt-in, hash-guarded post-link stage that reapplies the accepted PE deltas after relink; the source/alias-level port remains in progress.

## Static snapshots
| Label | SHA-256 | direct match | direct different | direct zero | import call same | import data same | vtable match | literal body |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| baseline | `2f52de7b6f9e3e13d3237b40f7d94257a90eab2f16b5da55f2b139d0809e3fa4` | 41946 | 677 | 3 | 17914 | 1895 | 48357 | 2378/17842 |
| sweep | `a68c187322bb31068f983acb6ea05695942bf87c4047e62a5a128a9113939abd` | 41955 | 668 | 3 | 17937 | 1896 | 48357 | 2378/17842 |
| max_safe | `5cd29fe1632d3e32084876eaafcc4148f3366a8c4e6bd181742ead4a16dbe9cd` | 42257 | 366 | 3 | 17937 | 1896 | 48357 | 2378/17842 |
| vt | `779dec811de6e693eafe2a5cec048f1cca29932d59d0b945e3ea9b0b2a266980` | 42257 | 366 | 3 | 17937 | 1896 | 48359 | 2378/17842 |
| ir | `8ddb079a43682d5bf70cd027b26d23fb9b74f46dc07f26ed708e933a97e473ef` | 42257 | 366 | 3 | 17938 | 1896 | 48359 | 2378/17842 |
| ir2 | `aed58ee1596a5e2790a0025e34f388b35e10813aaceac04dec53272d83400e2f` | 42258 | 365 | 3 | 17938 | 1896 | 48359 | 2378/17842 |
| ir3 | `19b2c67f9e6ec921e649b4262bd546b422e946d600bdd7beddaa055ce85c3e0c` | 42279 | 344 | 3 | 17938 | 1896 | 48359 | 2378/17842 |
| ir3z | `0b9fe71b36cba307d721781eebcb6a1d5aa9711b1ca5b59f107a3bc9e1f39b09` | 42282 | 341 | 0 | 17938 | 1896 | 48359 | 2378/17842 |
| ir4 | `93d5e2f57fdae0d0984bfd3ec09786c9e49fdf669c71393347a92e050d2c3c50` | 42280 | 343 | 3 | 17938 | 1896 | 48359 | 2378/17842 |
| ir4z | `0d03b8f27423aaf962db056887b841d665302407e17d3201715fa0bc53bab198` | 42283 | 340 | 0 | 17938 | 1896 | 48359 | 2378/17842 |
| ir5 | `503133b3bec2ae0699829d19a72debc7abbe18a444fcbd9001951339dc23e19a` | 42289 | 334 | 3 | 17938 | 1896 | 48359 | 2378/17842 |
| ir5z | `6109e75a18040a9f933e8910520bc1300ecd8402b91dd0c47734123ad37610bd` | 42292 | 331 | 0 | 17938 | 1896 | 48359 | 2378/17842 |
| ir6 | `c491568be4cea0f0693d02d335d72eea1996643eb826895d3f2d8938d7602e7c` | 42292 | 331 | 0 | 17938 | 1896 | 48785 | 2378/17842 |
| callretarget | `83f24506e48b1a9495c6d6ad7073b09e6f67a6e48adf62891d0df4afff6e0136` | 42292 | 331 | 0 | 17938 | 1896 | 48785 | - |
| bindingdedup | `3aa9cb4cba7606b02712560d57c63e96f24b71618bd9d4c201207936ad103d38` | 42292 | 331 | 0 | 17938 | 1896 | 51275 | - |
| bindingworld | `7351dc40aed2cb0540b47b7fa2014bdf94a78d1be9f920f16877ad9ad6ea4c43` | 42292 | 331 | 0 | 17938 | 1896 | 43608 | - |
| bindingrootfix | (static-only: full audit not generated) | - | - | - | - | - | - | - |

## Runtime sweeps
| Snapshot | Results |
|---|---|
| sweep-max2-20261128 | featladder=9/9; insertsweep=ours 25/25, broken={}; propsweep=199 cases, 0 crashes; milestone_cases=9/9; scorecard=137/146; keybinds=0/9 (foreground unavailable); api_parity=122 pass / 5 fail / 34 original-failed / complete=True / 18 batches |
| sweep-vt-20261128 | featladder=9/9; insertsweep=ours 25/25, broken={}; propsweep=199 cases, 0 crashes; milestone_cases=9/9; scorecard=137/146; keybinds=0/9 (foreground unavailable); api_parity=122 pass / 5 fail / 34 original-failed / complete=True / 18 batches |
| sweep-ir2-20261128 | featladder=9/9; insertsweep=ours 25/25, broken={}; propsweep=199 cases, 0 crashes; milestone_cases=9/9; scorecard=137/146; keybinds=0/9 (foreground unavailable); api_parity=122 pass / 5 fail / 34 original-failed / complete=True / 18 batches |
| sweep-ir3-20261128 | status=not runtime-verified |
| sweep-ir3z-20261128 | status=not runtime-verified |
| sweep-ir4-20261128 | status=not runtime-verified |
| sweep-ir4z-20261128 | status=not runtime-verified |
| sweep-ir5-20261128 | featladder=9/9; insertsweep=ours 25/25, broken={}; propsweep=199 cases, 0 crashes; milestone_cases=9/9; scorecard=146/146; keybinds=9/9; api_parity=122 pass / 5 fail / 34 original-failed / complete=True / 18 batches |
| sweep-ir5z-20261128 | featladder=9/9; insertsweep=ours 25/25, broken={}; propsweep=199 cases, 0 crashes; milestone_cases=9/9; scorecard=137/146; keybinds=0/9 (foreground unavailable); api_parity=122 pass / 5 fail / 34 original-failed / complete=True / 18 batches |
| sweep-ir6-20261128 | featladder=9/9; insertsweep=ours 25/25, broken={}; propsweep=199 cases, 0 crashes; milestone_cases=9/9; scorecard=136/146; keybinds=0/9 (foreground unavailable); api_parity=122 pass / 5 fail / 34 original-failed / complete=True / 18 batches |
| sweep-callretarget-20261128 | featladder=9/9; insertsweep=ours 25/25, broken={}; propsweep=199 cases, 0 crashes; milestone_cases=9/9; scorecard=137/146; keybinds=0/9 (foreground unavailable); api_parity=122 pass / 5 fail / 34 original-failed / complete=True / 18 batches |
| sweep-bindingdedup-20261128 | featladder=0/9; insertsweep=ours 0/25, broken={'Accoutrement': 'CRASH 0xC0000005', 'Backpack': 'CRASH 0xC0000005', 'BoolValue': 'CRASH 0xC0000005', 'BrickColorValue': 'CRASH 0xC0000005', 'CFrameValue': 'CRASH 0xC0000005', 'Color3Value': 'CRASH 0xC0000005', 'Explosion': 'CRASH 0xC0000005', 'Flag': 'CRASH 0xC0000005', 'FlagStand': 'CRASH 0xC0000005', 'ForceField': 'CRASH 0xC0000005', 'Hint': 'CRASH 0xC0000005', 'Hole': 'CRASH 0xC0000005', 'HopperBin': 'CRASH 0xC0000005', 'Humanoid': 'CRASH 0xC0000005', 'IntValue': 'CRASH 0xC0000005', 'LocalScript': 'CRASH 0xC0000005', 'Message': 'CRASH 0xC0000005', 'NumberValue': 'CRASH 0xC0000005', 'ObjectValue': 'CRASH 0xC0000005', 'Script': 'CRASH 0xC0000005', 'Sound': 'CRASH 0xC0000005', 'StarterPack': 'CRASH 0xC0000005', 'StringValue': 'CRASH 0xC0000005', 'Tool': 'CRASH 0xC0000005', 'Vector3Value': 'CRASH 0xC0000005'}; propsweep=199 cases, 0 crashes; milestone_cases=9/9; scorecard=136/146; keybinds=0/9 (foreground unavailable); api_parity=122 pass / 5 fail / 34 original-failed / complete=True / 18 batches |
| sweep-bindingworld-20261128 | status=not runtime-verified |

## Camera controls (PrintWindow only)
- gui/max2 vs orig: 37531/622688 pixels changed, mean 10.315, viewport stddev 35.8
- gui/vt vs orig: 370016/622688 pixels changed, mean 28.145, viewport stddev 28.1
- gui/ir2 vs orig: 370016/622688 pixels changed, mean 28.145, viewport stddev 28.1
- gui/ir5 vs orig: 335036/622688 pixels changed, mean 18.115, viewport stddev 28.1
- gui/ir5z vs orig: 334986/622688 pixels changed, mean 18.108, viewport stddev 28.1
- gui/ir6 vs orig: 334993/622688 pixels changed, mean 18.110, viewport stddev 28.1
- run/max2 vs orig: 37650/622688 pixels changed, mean 10.338, viewport stddev 35.8
- run/vt vs orig: 370135/622688 pixels changed, mean 28.190, viewport stddev 28.1
- run/ir2 vs orig: 370135/622688 pixels changed, mean 28.190, viewport stddev 28.1
- run/ir5 vs orig: 365353/622688 pixels changed, mean 27.533, viewport stddev 28.1
- run/ir5z vs orig: 335309/622688 pixels changed, mean 18.179, viewport stddev 28.1
- run/ir6 vs orig: 335169/622688 pixels changed, mean 18.158, viewport stddev 28.1

## Audit caveats
- No overall byte-exact percentage is established.
- Normalized function matches are not literal byte matches; the separate literal-body column counts exact bytes at inferred linked addresses.
- Direct/import/vtable identities are inferred from the map and can be wrong.
- Zero-call and masked-handler repairs require runtime evidence before acceptance.
- Static audits do not launch the client; runtime sweeps do not prove every code path.

## World / Notifier binding fault (2026-11-28)
- Code-level root cause: original `0x0070bdf0` is `ret 8` (`c2 08 00`) while rebuilt `0x005dd850` is `ret 4` (`c2 04 00`). Eight World Notifier vtable slots inherited the ret-4 folded stub where the caller supplies two arguments, so the stack is not balanced at the virtual listener call.
- Source fix: `renamed/rename.json` now maps original `0070bdf0` to the already-correct ret-8 provider `func_00458e90` (rebuilt `0x0044cc10`), splitting the identity instead of changing the 152-symbol shared ret-4 stub.
- `0070bdf0` is not stored into `ContactManager+4`, `World+0x88`, or `World+0x84`; those constructor/caller paths are byte-equivalent to the original. The defect is the vtable slot ABI mismatch plus a distinct direct-call retarget, not a code pointer assigned to an object field.
- The three reachable code sites (`0x50f196`, `0x55db28`, `0x57e5c0`) are byte-equivalent to their originals (`0x5a0e36`, `0x60d6e8`, `0x629de0`); no logic change is warranted in `World::update`.
- `bindingworld` applies the 557 conflict-free World subsystem patches (byte check: all 557 new values present in `run/RobloxQTBindingWorld.exe`, none in IR6). Under the frozen folded-identity convention (`python recheck_bindingworld_folded.py`, result in `auto/folded-identity-provenance.json`) IR6 has 557 World / 3265 recorded bad slots and bindingworld has 0 World / 2708 — a reduction of exactly 557. A fresh slot audit against the current split-identity `linkexp/qt.map` is not comparable with the frozen 2876 baseline because the map/pkl inputs drifted; no improvement is claimed from that fresh audit.
- `callretarget` repairs the separate rel32 at rebuilt `0x005fc7c5` (calls `0x005dd850` where the correct provider is `0x0043a120`).
- Alias cleanup is behavior-preserving first-wins deletion across 22 loader alias files; `aliases_override.txt` is untouched and loader-order conflicting rows are now 0 (180 conflicting keys / 560 removable rows before cleanup).
- Rejected `bindingrootfix`: the post-link ret-8 plan regresses the audit to `different_expected=10828` because `linkexp/qt.map` still encodes the old `func_0070bdf0` identity; the source fix requires a regenerated map/relink before it can be proven.
- Rejected `bindingfull`: the 6437-row full plan has colliding file offsets at folded vtables, so its applier context check fails; no candidate was produced from it.
- Count reconciliation (`python reconcile_binding_counts.py`, result in `auto/binding-count-reconciliation.json`): the whole-client `2876` and the World/Notifier/ContactManager `557 = 503 function-to-wrong-function + 54 data-to-function` are EXACTLY reproducible from `auto/sweep-ir6-20261128/vtable-audit.json` when MSVC mangling is classified correctly (`??_E`/`??_G` are deleting-destructor functions, not data; only `??_7`/`??_8`/`??_R`/`dat_`/`??_C`/`@@6B@`/`@@3` are data/vtable/RTTI). An earlier draft misclassified deleting destructors as data and wrongly called these counts unreproducible; that error is corrected here. The frozen audit stores at most 8 bad slots per table; the full `nbad` total is 6437, which is reported in the same reconciliation file so the count definition is explicit.
- Alias `331` and map `418` are not reproduced by the current frozen artifacts: the loader-order cleanup plan accounts for 180 conflicting-key rows and 380 duplicate-same-target rows (560 deletions total), while the map has 1338 broad or 3 strict function-vs-data-address overlaps. No count is invented; `reconcile_binding_counts.py` records the exact provenance for the three that are proven.

## Candidate lineage
- `max_safe` (Max2) is the runtime-verified fallback: 33 audited sites plus 302 safe direct-clone retargets.
- `vt` adds two vtable-only gains over Max2 and is runtime-verified.
- `ir2` adds one late masked-equivalent clone retarget over IR.
- `ir5` adds nine call-site retargets from eight groups whose original body is masked-identical at the current and expected candidate addresses, whose callers are masked-identical, and whose normalized transfer targets agree.
- `ir5z` is IR5 plus three zero-call repairs; those sites have no current target body, so whole-runtime evidence was required before acceptance even though the static call count improves.
- `ir6` is IR5Z plus 426 masked-equivalent vtable slot retargets (111 strong, 315 redirect-only) after layout-shift and duplicate-offset filtering; a whole runtime sweep and valid PrintWindow captures were required before acceptance.
- A broader normalized recheck found additional semantic leads, but after requiring masked body equality at both addresses only the eight groups already applied remain safe; 64 groups / 249 sites remain rejected.
- No main build was replaced; the evidence/tooling branches were pushed. Acceptance requires clean whole runtime sweeps and valid PrintWindow camera captures.
