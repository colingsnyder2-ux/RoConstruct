# Codex Task Prompt — Finish the RoConstruct 2008-06 AutoRecover Campaign

You are continuing an in-progress hand-fix campaign for the Roblox 2008-06 client
(`C:\Users\colin\RoConstruct`). Goal: produce byte-exact C++ drafts in
`rebuild/2008-06/native-classes/AutoRecover_<addr>.cpp`. Local proof:
`python auto/manual/hdiff.py <addr>` prints `exact N/N []` for the target symbol.
Mining credit only comes from the group server; this campaign's local ledger is
`work/donorfree-route/auto/llm_candidates.txt` (clean external exacts only).

## 0. Setup

- Working dir for commands: `work/donorfree-route` (so paths resolve). Repo root = `C:\Users\colin\RoConstruct`.
- Read `CLAUDE.md` and `work/donorfree-route/auto/manual/gemini/STRATEGY_FOR_CLAUDE.md` first.
- Read `work/donorfree-route/auto/manual/gemini/REPORT.md` for the running tally.
- Read `work/donorfree-route/auto/manual/gemini/BATCH7B_notes.md`, `BATCH8B_notes.md`, `BATCH9B_notes.md`.
- Read `work/donorfree-route/auto/manual/gemini/F0B60_exact_notes.md` for the newest exact.
- Read `work/donorfree-route/exact_check.py` and `work/donorfree-route/auto/manual/hdiff.py`.
- Read `work/donorfree-route/auto/manual/gemini/postaudit.py`.
- Windows shell (PowerShell). Python is available. Compile via the native-check runner.

## 1. Hard rules (do not violate)

- Only edit assigned `AutoRecover_<addr>.cpp` files and new files under
  `work/donorfree-route/auto/manual/gemini/`. No headers, scripts, blockers,
  `tools/`, `clients/`, commit, push, or `roc submit`.
- Ledger/report changes (`llm_candidates.txt`, `REPORT.md`) are OWNER-ONLY merge
  steps, performed only after a full post-audit (section 5). Do not touch them
  until a candidate is proven exact and audited.
- Backup the current draft to `gemini/bk_<addr>.cpp` before the first variant.
  Never leave a draft scoring worse than its best backup (restore from `bk_`/`best_`).
- Cap ~6 compile attempts per address; stop at exact.
- Local proof must print `exact N/N []` via `python auto/manual/hdiff.py <addr>`.
- No `__emit`, inline asm, byte blobs, or hardcoded exe addresses; mark guesses
  `// INFERRED:`.
- Unknown global: `extern "C" T g_<8hex>;`; unknown callee:
  `extern "C" ret __fastcall fn_<8hex>(...)`.
- Raw byte matches using own-class member symbols are NOT ledger-mergeable exacts
  (`exact_check` does not recognize them; post-audit fails `own_class=False`).
- `extern "C" __thiscall` is illegal (C3865); byte-identical Render member
  functions cannot be recast as checkable free `fn_<addr>` symbols.

## 2. Current state (as of 2026-11-25)

- Merged clean external exacts in `llm_candidates.txt`: 24 (+ 004ab7f0, 0050f2e0
  pending merge; 005b23f0/005b2bb0 already in ledger).
- Struct-based exacts (own_class=True, excluded from ledger): 24 (23 listed in
  REPORT + 004f0b60).
- 004f0b60 is now BYTE-EXACT (`exact 1/1 []`, `DEF=True`,
  `own_class=True`) — guard RAII + `void operator delete(void*) throw();`, `/EHs`.
  Documented in `F0B60_exact_notes.md`. NOT yet merged into REPORT/ledger.
- 005cdbf0 is structurally blocked: exact body exists only as compiler-generated
  EH destructor COMDAT `??1Local_005cdbf0@@QAE@XZ` (220 B), not `@fn_005cdbf0@8`.
- Render family 0054e6b0 / 0054f3f0 are byte-identical via own-class member
  `_Insert` but fail proof (`exact 0/2`, `own_class=True`).
- Render family 0054b520/00543670/00544780/005500a0: frame 0x64 vs target 0x60
  (`this` home spill), free `__fastcall` reintroduces EDX spill.
- Persistent blockers: 0068b6a0 (`??_E` vs `??_G`), 005ce480 (x87 scheduling),
  `_updatewindow` (007a8290) register ABI.

## 3. Remaining paused targets (22) and their best scores

| addr | best % | status |
|---|---:|---|
| 007a8290 | 82.70 | `_updatewindow` register ABI blocker |
| 00540240 | 81.04 | near-miss, push to exact |
| 005c3ab0 | 80.90 | near-miss (xor edi vs xor eax, EH state, stack offsets) |
| 0061f730 | 70.00 | near-miss (boost::any_cast + explicit throw_exception) |
| 0057ad70 | 68.38 | near-miss |
| 005d8540 | 63.56 | near-miss |
| 005e0c20 | 56.63 | near-miss |
| 0049d480 | 51.65 | near-miss (compile fixed) |
| 0053fa50 | 40.65 | near-miss |
| 00595840 | 14.49 | near-miss / likely blocked |
| 0054e6b0 | byte-identical | proof-blocked (member symbol) |
| 0054f3f0 | byte-identical | proof-blocked (member symbol) |
| 0054b520 | frame-blocked | proof-blocked |
| 00543670 | frame-blocked | proof-blocked |
| 00544780 | frame-blocked | proof-blocked |
| 005500a0 | frame-blocked | proof-blocked |
| 005cdbf0 | 60.89 | structurally blocked |
| 004ab7f0 | exact | merged earlier (verify) |
| 0050f2e0 | exact | merged earlier (verify) |
| 005b23f0 | exact | already in ledger |
| 005b2bb0 | exact | already in ledger |
| 004f0b60 | exact | byte-exact, own_class=True (documented) |

Focus effort on the 9 near-misses (00540240, 005c3ab0, 0061f730, 0057ad70,
005d8540, 005e0c20, 0049d480, 0053fa50, 00595840) and reconcile 004f0b60 into
REPORT.md. Treat the proof-blocked ones as parked (document, do not chase).

## 4. Workflow per target

1. Back up: `copy rebuild\2008-06\native-classes\AutoRecover_<addr>.cpp gemini\bk_<addr>.cpp`.
2. Read the packet: `work/donorfree-route/auto/packet_<addr>.md` (disassembly + ABI).
   Follow `## START FROM THIS` literally.
3. Run `python auto/manual/hdiff.py <addr>` to get baseline score + instruction diff.
4. Make ONE hypothesis per compile. Edit the draft. Compile:
   `python auto/manual/hdiff.py <addr>` (overwrites draft from `--src` if given;
   otherwise compiles in place). Or batch with `exact_check.py`.
5. If score regresses, restore from backup: `copy gemini\bk_<addr>.cpp rebuild\2008-06\native-classes\AutoRecover_<addr>.cpp`.
6. Cap ~6 compiles. If not exact, park with notes in `gemini/<addr>_notes.md` and
   restore best.
7. When exact: run `python auto/manual/gemini/postaudit.py <addr>` and verify
   `fake_names=[]`, `own_class` value, `DEF=True`, no forbidden tokens.

Batch scoring (one pass, from repo root):
`python work/donorfree-route/exact_check.py rebuild/2008-06/native-classes/AutoRecover_<a>.cpp ...`
prints `exact x/y [bad]` per file; `COMPILE FAIL` for broken drafts.
Ignore the shared `?what@logic_error@std` COMDAT in the ratio.

Group by `auto/orig_hash.json` + domain: same-hash siblings share a fix (solve
highest-scoring sibling, then remap `fn_`/`g_` address operands mechanically).
Current groups: 0054b520/00543670/00544780/005500a0 and 0054e6b0/0054f3f0.

## 5. Post-audit (mandatory before any ledger/report change)

`python auto/manual/gemini/postaudit.py <addr> ...`
Verify for each candidate:
- target check is `exact` in the newest `results.json` and path recorded;
- `coff_externals(obj)[matched_symbol] == True` (static noinline can score exact
  while exporting nothing — DEF=False must NOT be listed);
- `lib.fake_names(src) == []` and ideally `lib.own_class(src) == False`;
  (own_class() misses __declspec(novtable) structs — also grep uncommented
  `\b(class|struct)\s+[^{;]*\{`);
- no `__emit`, `__asm`, byte blobs, or hardcoded `0x00[4-9a-f][0-9a-f]{5}`
  outside comments; no regression vs `bk_<addr>.cpp`.

Then (owner merge step only):
- append `<addr> <results.json path>` to `auto/llm_candidates.txt`;
- update `gemini/REPORT.md` (exacts, skips, blocker categories);
- update the overview counts.

## 6. Key gotchas discovered

- `/EHs` vs `/EHsc`: `/EHsc` removes the EH prologue entirely for targets needing
  it. Use `/EHs` when the target has FS:[0] setup.
- `void operator delete(void*) throw();` (nothrow declaration) suppresses the
  extra EH-state `-1` reset that `::operator delete` from `<new>` emits. This was
  the key to 004f0b60.
- Declaring `extern "C" ret __fastcall fn_<addr>(void* self)` (no dummy edx)
  eliminates spurious `xor edx,edx` before 0-stack-arg `__thiscall` callees.
- MSVC member functions allocate an extra 4-byte `this`-copy slot, so frame is
  0x64 not 0x60 — that's the Render family blocker.
- `exact 0/0 []` means symbol mismatch, not byte mismatch. Define
  `extern "C" ... fn_<addr>` for `func_XXXXXXXX` targets.
- Watch `??_E` vs `??_G` deleting-destructor symbol-map mismatch (0068b6a0).
- `hdiff.py --src` copies the variant over the assigned draft; restore from best
  file if an experiment regresses.
- `postaudit.py` picks newest `results.json` by mtime — verify the actual hdiff
  results path directly.
- Donor evidence never substitutes for selected-target proof.

## 7. Deliverables

- Byte-exact drafts where achievable, with `// INFERRED:` on guesses.
- Backup files `gemini/bk_<addr>.cpp` (and `best_<addr>_vN.cpp` where used).
- Notes files `gemini/<addr>_notes.md` for blocked/parked targets.
- Updated `gemini/REPORT.md` and `auto/llm_candidates.txt` (owner merge step).
- No commits, pushes, or `roc submit`.

## 8. Suggested starting order

1. Reconcile 004f0b60 into REPORT.md (byte-exact, own_class=True — add to the
   struct-based exact list, do NOT add to llm_candidates.txt).
2. Push the 9 near-misses to exact in score order: 00540240 (81.04), 005c3ab0
   (80.90), 0061f730 (70.00), 0057ad70 (68.38), 005d8540 (63.56), 005e0c20
   (56.63), 0049d480 (51.65), 0053fa50 (40.65), 00595840 (14.49).
3. Document the proof-blocked ones (0054e6b0, 0054f3f0, 0054b520, 00543670,
   00544780, 005500a0, 005cdbf0, 007a8290) with blocker notes; do not chase.
4. Run a final full post-audit pass over all newly exact addresses, then perform
   the owner merge step (ledger + REPORT).

Start now. Work target by target. Show evidence (command output) for each exact.
