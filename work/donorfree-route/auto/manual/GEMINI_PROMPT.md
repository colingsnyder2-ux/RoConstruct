# Task: hand-fix near-miss C++ drafts so they compile byte-exact (RoConstruct 2008-06)

You work in the repo `C:\Users\colin\RoConstruct` on Windows. Run shell commands from `work\donorfree-route` unless a step says otherwise.

## Goal

Make as many as possible of these 103 functions byte-exact: `work\donorfree-route\auto\manual\review_targets.txt` (one 8-hex address per line).
- Each one has a C++ draft at `rebuild\2008-06\native-classes\AutoRecover_<addr>.cpp`.
- That draft is compiled with MSVC 2008 (`/O2`) and compared with the original function in the 2008 Roblox client.
- LLM workers already tried each function 3 or more times without reaching byte-exact. Many score 60–96%.

## Tools

- `python auto\manual\hdiff.py <addr>`
  - Compiles the current draft and prints the result line, for example `exact 1/1 []` (all good) or `exact 0/1 [('<addr>', '<symbol>', 93.5)]` (93.5% byte match).
  - Then prints an instruction diff: lines starting with `-` are the original, lines starting with `+` are yours. Relocations are masked.
  - Its first line is `results <path>\results.json`; keep that path.
- `python auto\manual\hdiff.py <addr> --src <file>` copies `<file>` over the draft first, then does the same.
  - Before your first variant of an address, back up the draft to `auto\manual\gemini\bk_<addr>.cpp`.
- `auto\packet_<addr>.md` holds the original annotated disassembly, the target ABI, callee conventions and earlier feedback.
- Headers live in `rebuild\2008-06\native-headers` and are included relative to it, e.g. `"v8tree/Instance.h"`.
- Existing native sources in `rebuild\2008-06\native-classes` show real usage. Grep the address and the class name.
- `docs\GHIDRA_REFERENCE.md` describes optional donor pseudo-code; treat it as evidence only.

## Per-address loop (up to 6 compile attempts each)

1. Read the draft and run `hdiff.py <addr>`.
2. Fix the source from the diff. Usual causes:
   - Stack frame size, from local object sizes or padding.
   - Calling convention or argument count.
   - Call order.
   - Inlining: `__forceinline` vs out-of-line.
   - Exception-handling state. Compare `/EHs` with `/EHsc` in the first line, `// native-flags: ...`, and keep the better.
   - Static helpers that take arguments in registers.
   - Branch layout and condition order.
   - Member offsets.
3. If the address is exact, go on to the next one.
4. After 6 attempts, restore the best-scoring version. Never leave a file that scores worse than the backup. Write a one-line blocker to `auto\manual\gemini\blockers.txt` as `<addr> <best score> <reason>`, then go on.

## Hard rules

- Never define a class or struct whose name already exists in `rebuild\2008-06\native-headers`. Include the real header instead.
  - A stand-in copy exports constructors, destructors, vtables and exception type info under the real names. That broke the client before.
  - File-local helper types get unique names such as `Local_<addr>`.
- Never use `__emit`, inline asm, byte blobs or hardcoded exe addresses.
  - An unknown global is `extern "C" <type> g_<8hex>;`.
  - An unknown callee is `extern "C" <ret> <conv> fn_<8hex>(...)`. A thiscall helper is `__fastcall` with the object pointer first and a dummy int second.
- Mark every guess with `// INFERRED: <evidence>`.
- Skip addresses that another non-AutoRecover native file already defines. Grep `rebuild\2008-06\native-classes` for `// <addr>`.
- Skip static initializers: names starting `??__E` or `??__F`, or addresses 007c0000–007fffff.
- Only edit `AutoRecover_<addr>.cpp` files from the target list, plus files you create under `work\donorfree-route\auto\manual\gemini\`.
  - Do not edit headers, other sources, `autorecover.py`, `quicktest.py` or `linkexp\qt_results.txt`.
  - Do not commit or push. Do not delete files.
- Another process (the main session) links candidates. It runs no edits on these files.

## When an address becomes exact

`hdiff.py` should print `exact N/N []`. If the draft defines no class or struct of its own, append one line to `work\donorfree-route\auto\llm_candidates.txt`:

```
<addr> <results.json path from hdiff.py's first line>
```

## Report

Keep `auto\manual\gemini\REPORT.md` up to date as you go. When you finish the list, give:
- the number of new exact addresses, with the list;
- the number of skipped addresses, with the reasons;
- the top blocker categories, with counts.
