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
