# Standard subagent brief footer (paste into every native agent prompt)
Rules: CLAUDE.md; lease before editing (./roc.cmd lease take NAME paths); no __emit/byte blobs/codegen asm; // INFERRED: for guesses;
no recursive grep/find over out/ or work/; don't link/run game, don't edit canonical.rsp, don't commit, don't touch ABSORB_*.
Compile + copy objs ONLY via: python work/native-client/link/nc_build.py SRC.cpp ... (maps obj by source, never by unit index). Score: SRC.cpp:ADDR:SYMBOLPREFIX prints ADDR:status:score - no own scorer.
Proposals ONLY as PREFIX-drops.txt (FROM=TO) / PREFIX-aliases.txt (raw rsp lines) / PREFIX-objs.txt (paths) / PREFIX-swaps.txt (old=new; only for objs already in canonical.rsp - grep it first, else use -objs.txt) in work/native-client/link/.
Report <= 15 lines: counts, files changed, PREFIX, skipped-why. No tables of every item.
Main thread then: python apply_props.py canonical.rsp ../../../out/one-build/link/NAME.in.rsp PREFIX... && bash gate.sh NAME out/one-build/link/NAME.in.rsp && bash promote.sh NAME
