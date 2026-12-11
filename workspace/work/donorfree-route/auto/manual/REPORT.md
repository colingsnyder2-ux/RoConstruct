# Manual triage report (no LLM; Codex unavailable)

Scripts in this folder: inventory.py (-> inventory.json), adapt.py (sibling adaptation), litfix.py (address literal -> g_ extern),
edxfix.py (drop dummy edx), diff1.py (one-address instruction diff), chunk_check.py (exact_check in chunks of 100; Windows arg limit).
Backups of every overwritten draft: backup/. Lists: new_exact.txt (below), adapted.txt, ehs_applied.txt.

## Inventory (846 LLM-only targets)
- 96 initializers (skipped); 381 already defined by other native objects.
- Actionable non-init: never tried 133, tried-not-exact 134, claimed exact 113.
- Last failure of non-exact: none/never 136, diff 63, addr_literal 25, nocode 17, compile_other 16, misc C-errors ~14.
- 167 non-exact targets sit in a same-orig_hash group; 45 have an exact group member.
- Note autorecover skips any target that already has an AutoRecover_<addr>.cpp (NATIVE includes them), so tried-not-exact drafts are never retried without --force.

## Finding 1: metrics "exact" is stale for ~30 files
Re-running exact_check on the 174 claimed-exact files: ~45 do not re-verify (13 non-initializer, e.g. 00434470, 0049b160, 005e4dd0, 0044bee0, 0048b690, 005c99f0; rest are 007f* initializers). Cause below (/EHsc). Fixed ones re-verified.

## Finding 2: /EHsc vs /EHs (biggest cluster)
Originals contain an EH frame (fs:[0] prologue) that /EHsc drops because extern "C" callees are assumed nothrow. Switching line 1 to /EHs:
519 drafts have /EHsc; re-checked all with /EHs: 38 files gain exact, 6 lose (007f6910, 007f8fb0, 007f8ff0, 007f9070, 007f9090, 007f9f80 need /EHsc).
Applied to 20 in-inventory non-init files (19 verified exact). 10/63 diff-failed packets show a missing EH frame as the diff.
Proposed autocompile: always compile each draft with both /EHsc and /EHs and keep the better score (cost: one extra compile).

## Finding 3: same-hash sibling adaptation (adapt.py)
Pairs address operands of both disassemblies in order, renames fn_/g_ names. 40 adapted, ~25 exact at once (9-member family 004d8700/004db9e0/004ea260... from 004db9e0: all exact; 0042b870 family; 007f8ff0 family; 00499aa0 9/9).
Caveat: orig_hash masks displacements, so a sibling can differ in struct offsets (006448f0, 005d2670 stayed ~65%). Always exact_check; I restored the better old draft for 006448f0.
Remaining adapted failures: 0054e6b0/0054f3f0 (sibling 00541f70 no longer compiles), 00540300/410/a9c0 (target exact, shared helper 00540330 Triangle dtor 82%).

## Finding 4: hardcoded exe address literals (litfix.py)
25 drafts failed only on `0x826bf4`-style literals. Replacing with `extern "C" char g_<8hex>[]` (cast kept) turned 9 compile-fails into scored drafts (50-87%).
Then two small source fixes made 5 exact (004d8dc0/e30/ea0/f10/f80, a G3D hash-table clear family): `next` offset (+0x18 needs one more pad dword) and callee declared __fastcall with ONE arg.
Proposed automatic pre-compile fix: do the g_ rewrite instead of rejecting (bindcheck error becomes a fix), add the one-arg fastcall rule below.

## Finding 5: extra `xor edx,edx` (19/63 diff-failed drafts)
Callee declared `__fastcall f(self, int unusedEdx)` and called `f(p, 0)` -> compiler zeroes edx; original never sets it. edxfix.py (declare callee fastcall with only self, call f(p)) changed only 3 files and gave +0.3 points at best: the simple form is rarer than the diff tag suggests. Prompt change instead: if the disassembly does not write edx before the call, declare the callee `__fastcall fn_X(T* self)` (no dummy), only use the dummy int when edx is set.

## Other counts
- C3861 `_invalid_parameter_noinfo` x54 and `fabsf`/`_InterlockedDecrement` come from packets of non-LLM-only targets (22 files); a header-level decl would fix them.
- 4 older ABI-mismatch packets: 23 __cdecl-vs-__fastcall mismatches in earlier drafts; packet now gives the ABI.
- Not resolved: 005 never-tried 133 (need LLM), 40/63 diff drafts with unclassified diffs.

## Addresses made exact by this pass (exact_check on current file; no qt_results entries)
00442fc0 00491690 00499aa0 0049b8e0 004d8700 004d8760 004d8dc0 004d8e30 004d8ea0 004d8f10 004d8f80 004dba40 004e9e80 004e9ee0 004ea260 004ea2c0 004ea320 004ea380 00540300* 00540410* 0054a9c0* 0055d670 005613b0 00579100 00584590 00597a00 0059a880 0059a910 005a12e0 005ab090 005ab120 005e4c60 00618130 00638660 00666520 007f27c0 007f6570 007f69b0 007f8fb0 007f9090 007f9f80
(* target exact, but file also defines helper 00540330 which scores 82%)
Re-verified previously stale-"exact": 00434470 0044bee0 0048b690 0049b160 0049b810 005c99f0 005e4dd0 0063c650 00630570 006388b0 007f2720 007f2740 007f2760.
Caveats: a concurrent worker edits native-classes so some runs said "inputs changed during compile"; each listed address was exact in at least one clean run of its current text. Check the 6 files I did not verify twice (007f6570, 00442fc0 in final runs). Sibling-derived sources use `// INFERRED` carried from the sibling; callees named per fn_<addr> from the target's own disassembly. Check no draft defines a class name that exists in native-headers (struct names like Holder/BadCast/PairVal are file-local inventions).
