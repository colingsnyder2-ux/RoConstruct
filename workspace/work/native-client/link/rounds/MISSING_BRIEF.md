# Missing-function integration brief

Input: `rounds/missing-tiers.tsv` (addr, tier, server score, instrs, kind, registry name).
These are original 2008-06 functions with no counterpart in our linked exe (`missing_check.py`).

## Do not mine what we have
- **exact-src (562)**: `src/2008-06/ADDR.cpp` is already 100% server-exact. Never rewrite or mine it. The job is to get it **linked**.
- **partial-src / src-nostatus (54)**: an existing source is the starting point. Improve it; don't start fresh.
- **no-src (53)**: only these need new recovery (R3_BRIEF.md loop).

## Step 1: diagnose why exact-src functions are absent (script it, don't do it by hand)
For each address, find out which case applies:
1. **Unit obj not linked.** Its symbol is in no obj of `canonical.rsp`.
2. **Linked but dead-stripped (/OPT:REF).** Nothing in our build references it, because the original caller is ours-different or missing.
3. **Folded/renamed.** It exists under another name, or the body differs only through a header/flag (then it's near-match work, not missing).

Write `rounds/missing-why.tsv` (addr, case, evidence). Report the counts per case first.

## Step 2: integrate
- **Case 1:** package as `Fn_ADDR.cpp` (copy the source, `hand-written` on line 2, sibling flags). Verify with:
  `python stg_pipeline.py --only --redo --out rounds-mis --src ../../../rebuild/2008-06/native-classes/Fn_ADDR.cpp --addrs ADDR`
  - Only EXACT + thr5-clean rows produce lines in `rounds-mis-inserts.txt`.
  - Batch many addresses in one `--addrs` call.
- **Case 2:** report the missing caller. The fix belongs to the caller (it may already be in the 298 differing list). Don't force-reference.
- **Case 3:** list them, don't fix them.

## Rules
- Run no link, gate or try.sh: the owner gates.
- Touch only `Fn_ADDR.cpp` files for addresses in this list, plus your `rounds-mis*` outputs and `rounds/missing-why.tsv`.
- Don't edit rounds.py, state.json, gate.sh, try.sh, src/, clients/ or tools/.
- No `__emit`, byte blobs or inline asm for codegen. Mark guesses `// INFERRED:`.
- No recursive grep over `out/` or `work/`. Use the map, rsp and `rounds/src.json` directly.
- Other agents edit `Fn_*` files for `rounds/r3-batch*.txt` addresses concurrently. Skip any address listed in those files.

## Report (≤12 lines)
- Counts per case.
- Number of EXACT inserts written.
- Top 3 blockers or bug classes, with one example address each.
