# Strategy for finishing the remaining AutoRecover functions (2008-06)

Goal: byte-exact C++ drafts in `rebuild/2008-06/native-classes/AutoRecover_<addr>.cpp`.
Local proof: `python auto/manual/hdiff.py <addr>` prints `exact N/N []` for the target symbol.
Only the group server grants mining credit; this campaign's local ledger is
`work/donorfree-route/auto/llm_candidates.txt` (clean external exacts only).

## 0. Set up and triage before editing

- Run shell commands from `work/donorfree-route`.
- Back up the current draft to `auto/manual/gemini/bk_<addr>.cpp` before the first variant
  (already done for the 22 paused targets). Never leave a file scoring below the backup.
- Get all scores in ONE pass instead of one compile per target:
  `python work/donorfree-route/exact_check.py native-classes/AutoRecover_<addr>.cpp ...`
  from the repo root (prints `exact x/y [bad]` per file; `COMPILE FAIL` for broken drafts).
  Ignore the shared `?what@logic_error@std` COMDAT in the ratio.
- Group by `auto/orig_hash.json` + domain. Same-hash siblings share a fix: solve the
  highest-scoring sibling, then remap `fn_`/`g_` address operands mechanically.
  Current groups: `0054b520/00543670/00544780/005500a0` and `0054e6b0/0054f3f0`.
- Prune native duplicates by checking COFF symbols and masked bytes in compiled
  non-AutoRecover `.obj`s (don't trust `defined_cache.json` or `// <addr>` grep alone).

## 1. Per-target fix order (cap ~6 compiles; stop at exact)

1. **Compile failures first.** Read `compile.log` in the newest
   `work/2008-06/native-check-runs/<run>/unit-NNN/`. Usually a missing real header,
   an invented type name, or an unavailable class definition.
2. **Flags/header profile.** Make line 1 `// native-flags:` match the packet's
   `// roc-flags:`. Add `/fp:fast` or `/arch:SSE2 /fp:fast` when the packet shows it;
   toggle `/EHs` vs `/EHsc` on any `FS:[0]`/EH-state difference; add `/U_RELEASEASSERT`
   for extra assert branches; use the real vendor/native include profile instead of
   inventing structs.
3. **`exact 0/0 []` = symbol mismatch, not a byte mismatch.** For `func_XXXXXXXX`
   targets define `extern "C" ... fn_<addr>(...)` (never an unrelated C++ member).
   For mangled targets (e.g. `??_EFilePacketLogger@@UAEPAXI@Z`) use the real class
   header and force vtable/deleting-destructor emission. Watch `??_E` vs `??_G`.
   For vendor targets use the authentic vendor source named in the packet.
4. **Spurious `xor edx,edx` before 0-stack-arg `__thiscall` callees.** If the target
   never writes `edx`, declare `extern "C" ret __fastcall fn_<addr>(void* self)` and
   drop the dummy `int unusedEdx`. This fixed five earlier targets and is the first
   thing to try on the `0054b520` family.
5. **Follow `## START FROM THIS`** in `auto/packet_<addr>.md` literally: same
   statements, locals, sizes, inline expansions, control flow; only rename the
   invented helpers/globals to real callees or `fn_<addr>` / `g_<addr>`.
6. **Real headers, unique helper names.** Never define a class/struct that exists
   in `rebuild/2008-06/native-headers`; include it. Use `Local_<addr>*` only when
   MSVC truly needs RAII dtors/vtable/bitfield/proxy scheduling; raw pointer
   arithmetic keeps `own_class=False` and the file eligible for the ledger.

## 2. Parallelism

At most three disjoint workers, each with its own addresses and its own notes file
under `gemini/`. Workers never edit `llm_candidates.txt`, `REPORT.md`, headers or
shared build scripts; the owner merges serially. Native-check runner manifests are
per-address (`auto/manual/m_<addr>.json`), so disjoint workers are safe.

## 3. Mandatory post-audit before appending to `llm_candidates.txt`

Run `python auto/manual/gemini/postaudit.py <addr> ...`. For each candidate verify:

- target check is `exact` in the newest `results.json` and the path is recorded;
- `coff_externals(obj)[matched_symbol] == True` — `static __declspec(noinline)`
  can score exact while exporting nothing (`DEF=False` must NOT be listed);
- `lib.fake_names(src) == []` and ideally `lib.own_class(src) == False`;
  `own_class()` misses `__declspec(novtable)` structs, so also grep uncommented
  `\b(class|struct)\s+[^{;]*\{`;
- no `__emit`, `__asm`, byte blobs, or hardcoded `0x00[4-9a-f][0-9a-f]{5}` outside
  comments; no regression against `bk_<addr>.cpp`.

Then append `<addr> <results.json path>` to `auto/llm_candidates.txt`, and update
`gemini/REPORT.md` with exacts, skips and blocker categories.
