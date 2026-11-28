# Client byte-exactness evidence

Static percentages use different denominators and inferred identities; there is no overall literal byte-exact percentage.
Runtime survival does not prove behavior. Keyboard shortcuts were not exercised when the client could not take foreground.
The five API parity failures (`stringvalue_default`, `weld_part0`, `weld_part1`, `weld_c0`, `weld_c1`) are identical in the untouched baseline and all audited candidates; they are pre-existing, not new candidate mismatches.
No main build was replaced and nothing was pushed.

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

## Runtime sweeps
| Snapshot | Results |
|---|---|
| sweep-max2-20261128 | featladder=9/9; insertsweep=ours 25/25, broken={}; propsweep=199 cases, 0 crashes; milestone_cases=9/9; scorecard=137/146; keybinds=0/9 (foreground unavailable); api_parity=122 pass / 5 fail / 34 original-failed / complete=True / 18 batches |
| sweep-vt-20261128 | featladder=9/9; insertsweep=ours 25/25, broken={}; propsweep=199 cases, 0 crashes; milestone_cases=9/9; scorecard=137/146; keybinds=0/9 (foreground unavailable); api_parity=122 pass / 5 fail / 34 original-failed / complete=True / 18 batches |
| sweep-ir2-20261128 | featladder=9/9; insertsweep=ours 25/25, broken={}; propsweep=199 cases, 0 crashes; milestone_cases=9/9; scorecard=137/146; keybinds=0/9 (foreground unavailable) |
| sweep-ir3-20261128 | status=not runtime-verified |
| sweep-ir3z-20261128 | status=not runtime-verified |
| sweep-ir4-20261128 | status=not runtime-verified |
| sweep-ir4z-20261128 | status=not runtime-verified |
| sweep-ir5-20261128 | status=not runtime-verified |
| sweep-ir5z-20261128 | status=not runtime-verified |
| sweep-ir6-20261128 | status=not runtime-verified |

## Camera controls (PrintWindow only)
- gui: original PrintWindow capture missing
- run: original PrintWindow capture missing

## Audit caveats
- No overall byte-exact percentage is established.
- Normalized function matches are not literal byte matches; the separate literal-body column counts exact bytes at inferred linked addresses.
- Direct/import/vtable identities are inferred from the map and can be wrong.
- Zero-call and masked-handler repairs require runtime evidence before acceptance.
- Static audits do not launch the client; runtime sweeps do not prove every code path.

## Candidate lineage
- `max_safe` (Max2) is the runtime-verified fallback: 33 audited sites plus 302 safe direct-clone retargets.
- `vt` adds two vtable-only gains over Max2 and is runtime-verified.
- `ir2` adds one late masked-equivalent clone retarget over IR.
- `ir5` adds nine call-site retargets from eight groups whose original body is masked-identical at the current and expected candidate addresses, whose callers are masked-identical, and whose normalized transfer targets agree.
- `ir5z` is IR5 plus three zero-call repairs; those sites have no current target body, so they need runtime evidence even though their static call count improves.
- `ir6` is IR5Z plus 426 masked-equivalent vtable slot retargets (111 strong, 315 redirect-only) after layout-shift and duplicate-offset filtering; it is static-only until its whole runtime sweep and PrintWindow captures pass.
- A broader normalized recheck found additional semantic leads, but after requiring masked body equality at both addresses only the eight groups already applied remain safe; 64 groups / 249 sites remain rejected.
- No main build was replaced and nothing was pushed; acceptance requires clean whole runtime sweeps and valid PrintWindow camera captures.
