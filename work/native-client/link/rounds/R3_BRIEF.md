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
