# Fixing wrong functions in the 2008-06 layout tree

Goal: every function in `rebuild/2008-06/layout/client` does what the shipped client does. File count is secondary: merge a small stand-in file only when a fix touches it.

## Loop
1. `python work/native-client/layout/brief.py list real` (then `field`, `inline`). `same` differs only in registers or order: ignore. Folded constants (0.8585 * 1.3 = 1.11605) and differently inlined helpers are harmless too.
2. `python work/native-client/layout/brief.py ADDR` shows source, home file, neighbours and the difference. `ADDR full` prints the whole shipped body. `brief.py app/x/File.cpp` lists a file's functions, shipped addresses and the real names behind its aliases.
3. Write an edit script `X.py` in your scratchpad: `rep(old, new)` (must match once), `add(text)`, `<<<a|||b>>>` tries spellings. Never edit `layout/client` directly.
4. `shipped.py HOME X.py NAME ADDR` compares with the shipped code. HOME is the path below `layout/client` without `.cpp`. Differences that are only `push A` / `push 0` or `call [A]` / `call A` are unresolved addresses, so the function is exact.
5. `trytext.py HOME FRAG[,FRAG] X.py OUTDIR` (FRAG may be `""`) checks every other function of the file and writes OUTDIR/op.json when nothing else changed. A function you fixed on purpose is reported as DIFF. That is expected if shipped.py says it is exact; then add a `text` op by hand.
6. Collect 20-30 fixes in one `ops.json`: `{"op":"text","into":"client/...cpp","text":"<abs path>","flags":"<C.flags(file) from fold.comp()>"}`, `{"op":"delete","path":"client/...cpp"}`, `{"op":"subst","files":[...],"pairs":[[old,new]]}`. `deadalias.py ops.json` fills the first alias-removing subst op.
7. `precheck.py ops.json` must print `0 problems`. For `winner`, move the unit in `work/native-client/link/srcgate-order.txt` to the place of the one it replaces.
8. Gate in the background: `nice -n 19 python work/native-client/layout/layout_auto.py ops.json nNNNNN "layout: ..." --rounds 2`. It commits and pushes `layout/2008-06` and the working branch when clean. If it gives up, the tree is half-applied: restore it from the newest `%TEMP%/layout_auto_*` snapshot with `layout_auto.revert(ops, ops, snap)`.
9. After a clean gate: `python work/native-client/layout/addrmap.py nNNNNN out/one-build/addr.json`, then `brief.py list real` again.

## Rules
- Three tries per function, then park it in `out/one-build/parked.tsv` (address, name, one line on what is left) and move on.
- Use the real classes in `rebuild/2008-06/native-headers`. Header edits must be additive because the wasm build shares them. Commit them with the batch and list them in the report.
- Evidence only: mark guesses `// INFERRED: <evidence>`. No `__emit`, byte blobs, or inline asm that only reproduces codegen.
- One heavy job at a time: no compile test while a gate runs. Default is 6 low-priority workers. Delete leftover `ABSORB_*` files in `layout/client` before a gate, only when no tool is running.
- Keep output small: pipe through `head` / `cut`, never print whole logs. No repo-wide grep.

## Clues that paid off
- A stand-in with its own global usually hides a bug: the shipped code reads a constant or a class static.
- If the shipped caller reloads `ecx` after a call, the callee was a header inline.
- If the shipped caller evaluates the object before copying an argument, the object had its own variable.

## After a clean gate: find real bugs the gate cannot see

The gate compares bodies by name, not call targets or data addresses. Run these after `addrmap.py TAG out/one-build/addr.json`:

- `targets.py TAG`: calls that reach a different function than the shipped client.
- `globals.py TAG`: one shipped variable that our build holds in several private copies.
- `deadtwins.py OUTDIR [SKIP...]`: writes files without uncalled `fn_ADDR` functions that have a real twin (library units count as callers).
- `tidy.py`: `tidy(text)` removes mechanical recovery leftovers.
- `bodydiff_check.py EXE MAP REGEX`: use it for functions with a `switch`; `shipped.py` does not compare jump tables.

## Batches from several sources (12-26)
- `scoreall.py HOME EDIT.py [REGEX]`: one compile, every function of the file against the shipped client (seconds; use instead of one `shipped.py` run per function).
- `assemble.py OUT.json TEXTDIR LAYER...` merges folders of edited files (three-way, renames, new files, dead aliases) into one gate batch.
- `deadinst.py` template instantiation lines, `deadglobals.py` hand-copied globals, `deadfns.py` made-up functions the link drops.
- Do not kill a running gate: an object can stay on disk that the compile cache believes is newer. If it happened, touch the reverted sources and run `link/srcgate_compile.py` before the next gate.
- Header snapshots (`pre` argument of `fold.comp()`) turn some inlined `c_str()` calls into real calls: never judge exactness with them.
