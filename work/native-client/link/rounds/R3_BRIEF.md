# R3 subagent brief (rounds.py r3 batch)

Batch file: one line per function: `ADDR<TAB>SYMBOL<TAB>why r0/r2 failed`. Work from work/native-client/link.

Per function (stop after 3 compile→diff→fix rounds; move on):
1. `python ../fn_dossier.py ADDR` and `python odis.py ADDR` (original asm with callee names).
2. Fix the cause named in `why`:
   - `no source found` / `no out-of-line definition`: write rebuild/2008-06/native-classes/Fn_ADDR.cpp yourself (real headers, real names, `// INFERRED:` for guesses).
   - `different NN`: edit Fn_ADDR.cpp (operand order, types, inline vs call, constness), not flags first.
   - `call-mismatch` / `call-count`: our source calls the wrong callee; bind the original one.
3. Verify: `python stg_pipeline.py --only --redo --out rounds-r3 --src ../../../rebuild/2008-06/native-classes/Fn_ADDR.cpp --addrs ADDR` (exact + thr5 + call check → rounds-r3-inserts.txt).

Rules: no `__emit`/byte blobs/inline asm for codegen; never invent code to force a match; lease headers before editing
(`roc.cmd lease take`); never edit clients/ tools/ canonical.rsp; cl.exe ≤ 3; no game launches.
Report ≤ 10 lines: `ADDR exact|NN.NN|blocked <reason>` per function, then any new bug class seen in 2+ functions.

## Known fixes (from batches 1-2; try first)
- "no native-flags" / "no out-of-line definition": packaging. Copy the existing native-classes body into Fn_ADDR.cpp, "hand-written" on line 2, sibling flags.
- Wrong default unit: pass the right one with --src.
- TypedPropertyDescriptor<T>::equalValues, non-int T: original evaluates getValue(b) first. Use overlay /I{headers}/equal-ab.
- By-value boost::shared_ptr param: drop /I boost-noinline-shared-destructor.
- XTP hand units keep /D_AFXDLL.
- An inlined helper that still leaves an extra COMDAT fails thr5. Report it as blocked; don't fight it.
- extract_fn drops TU-local context (an earlier same-TU helper the original inlined, static helpers, local classes, prototypes). Hand-write the unit and keep each helper `static`/`inline` as in the original.
- extract_fn regenerates MFC-header units without /D_AFXDLL. Hand-write those (line 2 "hand-written").
- Registry name ??_E vs our ??_G, or a stale registry label: report the needed rename, don't touch the registry.

## Parking and report (speed audit 12-06)
- A function still not exact after 3 tries: put `// PARKED: <one-line reason + best score>` in the first 3 lines of its Fn file. rounds.py then stops re-queuing it.
- Report ≤6 lines: exact addresses on one line, then one line per blocked group (reason: addrs). No per-function narrative.
- Missing functions (mis-batch*): when its own symbol is the only def canonical lacks, stg_pipeline now emits it to OUT-objs.txt (whole obj added) instead of failing thr5. Extra COMDATs still fail; trim them.
