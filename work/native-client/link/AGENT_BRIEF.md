# Standard subagent brief footer (paste into every native agent prompt)
Rules: CLAUDE.md; lease before editing (./roc.cmd lease take NAME paths); no __emit/byte blobs/codegen asm; // INFERRED: for guesses;
no recursive grep/find over out/ or work/; don't link/run game, don't edit canonical.rsp, don't commit, don't touch ABSORB_*.
Compile + copy objs ONLY via: python work/native-client/link/nc_build.py SRC.cpp ... (maps obj by source, never by unit index). Objs already in canonical.rsp go to out/one-build/native-sources/cand/ (never overwritten in place): swap old=cand path. Score: SRC.cpp:ADDR:SYMBOLPREFIX prints ADDR:status:score - no own scorer.
Proposals ONLY as PREFIX-drops.txt (FROM=TO) / PREFIX-aliases.txt (raw rsp lines) / PREFIX-objs.txt (paths) / PREFIX-swaps.txt (old=new; only for objs already in canonical.rsp - grep it first, else use -objs.txt) in work/native-client/link/.
Report <= 15 lines: counts, files changed, PREFIX, skipped-why. No tables of every item.
Main thread then: bash work/native-client/link/try.sh NAME PREFIX... -- "msg" (apply_props + gate + promote/commit/push on GATE PASS). After a header change run stale_objs.py RSP HEADER TOKEN before proposing.
Evidence rules: address proof = ORIGINAL exe address (identity registry / target bytes), never a VA in our own link map. An alias FROM counts as "defined elsewhere" only if a linked obj's symbol table defines it (check dumpbin/COFF), not because it shows in the map (resolved aliases show there too). Never create alias chains.
Scripts that edit sources must restore from git on any failure and end with `git diff --quiet -- <files they touched>` unless the edit is the deliverable.
objdefs.py builds obj-defined symbol set; use alias_resolve_check --safefix PREFIX (never --fix) for chain flattening.

## Triage first (speed audit 2026-12-06)
- Before hand work on a batch, write/run a triage script that classifies every item (convertible / blocked + reason) in seconds; if 0 convertible, report the table and stop. Reuse: unit_native.py, collide_classify.py, data_classify.py, creator_audit.py, rtti_apply.py, objdefs.py.
- Check alias proposals with `python proposal_check.py PREFIX` (run from link/) before reporting. Report <=10 lines; no per-item narration.
- Main thread: batch independent proposals into one try.sh run (`try.sh NAME a b c`); try.sh runs proposal_check before and diag.sh on NOT SHIPPED.

## Speed rules (audit 2026-12-06 11:00)
- Report ONCE: final SubagentHandback only (no duplicate SendMessage copy unless asked for interim). <=10 lines, numbers + file paths, no restating the task.
- Crash dumps: `python dumpsite.py DUMP` (eip, map function+offset, instr, regs). Don't hand-run cdb + map scans.
- Mined-analog replacement pattern: per-function .cpp (only that function), native-flags WITHOUT /D_AFXDLL (afx prelude adds ATL/MFC data that steals first-definer slots), nc_build exact 100.00, objdefs: no new non-COMDAT defs. Ship via PREFIX-inserts.txt (`PREDECESSOR_BASENAME=path`, placed right before the mined winner).
- CRT-init drops: initializer calls (other than _atexit/__onexit) = UNSAFE (registration side effects). Rerun crtfix_audit.py after any drop set.
- Weak externals (??_E -> ??_G): objdefs.weak()/weak_all(); alias chains via weak hops flap - flatten only with map-address proof.
- Keep cl.exe <= 4 total (gate waits on >4; EXEC_PROBE timing fails under load).

## Call-target guard
- `roc check` 100% ignores which function a call reaches (the 004ef930 arm/leg swap passed it). Before submitting/linking a mined or native source run `python work/native-client/link/mined_calls_check.py ADDR [SRC.cpp]` (compiles, pairs call relocs with the original sites by registry name, exit 1 on MISMATCH, seconds, no link); after a link run `calltarget_check.py EXE MAP`.
- Any game launch (tests, repros, cdb runs) must hold the gate walk lock: `until mkdir /tmp/roc_walk.lock 2>/dev/null; do sleep 5; done; ...; rmdir /tmp/roc_walk.lock`. Shared Roblox log dir: foreign script output fails gate walks (playsolo90).
