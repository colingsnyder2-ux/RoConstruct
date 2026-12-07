# Lane rules (12-07, read fully; also read work/native-client/SUBAGENT_BRIEF.md)
Repo C:\Users\colin\RoConstruct, Git Bash (`cd /c/Users/colin/RoConstruct`). Goal: GOAL_1TO1 2008-06 native client (0 unresolved, every function exact).
Canonical gate = work/native-client/link/canonical.gate. Triage: `python work/native-client/link/refby.py GATE` -> rounds/unrtriage-GATE.tsv.
Native source: edit rebuild/2008-06/native-classes/X.cpp (lease first: `./roc.cmd lease take TAG PATH...`), then
`bash work/native-client/link/nativeswap.sh TAG PATH` (repo-relative PATH) and `SMOKE=1 bash work/native-client/link/qd.sh TAG`.
Accept only: unresolved not up, no "rows new" (006a16be is a known flapper), SMOKE ok.
Header edit: rebuild EVERY includer (`grep -l` inside rebuild/2008-06/native-classes only); never hand-copy objs.
Layout units (rebuild/2008-06/layout-snapshot/<REL>, merged pinned text): do NOT run layoutobj/layoutpatch. Copy the SNAPSHOT file
(not rebuild/2008-06/layout/, which is a different tree) to work/native-client/link/rounds/TAG-layout/<REL>, edit minimally, list it.
Never: stubs, stand-ins, volatile, __emit, byte blobs, invented members (`// INFERRED: evidence` for guesses); edit src/2008-06, clients/,
tools/, roc/; grep -r or `find .` over repo/work/out; commits; gates (try.sh); background jobs left running at report time.
Newer donor reference (read only): `git -C tools/rbxgs show origin/master:Client/<path>`.
Report <=10 lines: fixed rows, qd line, files (+layout scratch), blockers. Stop after ~60 min.
