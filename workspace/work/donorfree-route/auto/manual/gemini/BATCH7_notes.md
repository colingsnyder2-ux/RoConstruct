# Batch 7 notes — 2008-06 AutoRecover drafts

All numbers were produced locally with
`python auto/manual/hdiff.py <addr>` from `work/donorfree-route`.
No `roc submit`, commit, or push was performed. The drafts in
`rebuild/2008-06/native-classes/` were left at the best-scoring variant
measured for each address.

## Summary table

| addr | best score | exact? | results.json path | own class/struct? | blocker if any |
|---|---:|---|---|---|---|
| `0054b520` | 69.148672% (target only) | No | `work/2008-06/native-check-runs/20261124-201829-aaa17655/results.json` | Yes — file-local `TreeIter`, `TreeObj` | `__thiscall` vs emulated `__fastcall`: unwanted EDX home/spill and frame +0x8 |
| `00543670` | 69.494451% (target only) | No | `work/2008-06/native-check-runs/20261124-201834-2d324de3/results.json` | Yes — same remapped family structs | Same 4-way-family EDX/frame mismatch |
| `00544780` | 69.494451% (target only) | No | `work/2008-06/native-check-runs/20261124-201839-e21fe538/results.json` | Yes — same remapped family structs | Same 4-way-family EDX/frame mismatch |
| `005500a0` | 72.325639% (target only) | No | `work/2008-06/native-check-runs/20261124-201844-f92ebe97/results.json` | Yes — same remapped family structs | Same 4-way-family EDX/frame mismatch |
| `0054e6b0` | 66.695577% (target only) | No | `work/2008-06/native-check-runs/20261124-201848-90f666a2/results.json` | Yes — file-local `Local_0054e6b0` | `__fastcall` dummy EDX forces a spill and `xor edx,edx` absent in target |
| `0054f3f0` | 66.869037% (target only) | No | `work/2008-06/native-check-runs/20261124-201853-cdb0218c/results.json` | Yes — remapped `Local_0054e6b0` | Same pair EDX/frame mismatch |
| `00540240` | 81.038961% (target only) | No | `work/2008-06/native-check-runs/20261124-201857-98b2c63b/results.json` | Yes — file-local `Handle`, `Bucket`, `Local_00540240_S` | Only EDX home + two `xor edx,edx` remain; `__thiscall` cannot be expressed with a C `__fastcall` symbol |
| `0053fa50` | 40.500569% (target only) | No | `work/2008-06/native-check-runs/20261124-201933-e7c9280f/results.json` | Yes — file-local `Local_0053fa50_Key/Container/S` | Analog shape only partially reproduced; frame +0xc, EDX home, tail-call order not fully aligned |

## What worked

- **4-way family (`19e63ffce0586c68`)**: solved `0054b520` first by changing only
  `/GS-` → `/GS` (EH cookie matches the target), then dropping dummy EDX
  parameters from 0-stack-arg callees. Call sequences in the four packets are
  identical modulo callee addresses, so the winning source was remapped:
  - `54c600`→`541d90`/`542e00`, `54db80`→`5428f0`/`542660`,
    `54c5f0`→`543630`/`544720`, `54cd10`→`550900`/`544fc0`,
    `54cee0`→`544070`/`545130`, `54ce80`→`545510`/`5450f0`,
    `54ce40`→`5454d0`/`545ae0`, `54d100`→`5442d0`/`545b70`/`54f900`.
  - `00543670`/`00544780` scored slightly higher with the dummy-EDX variant
    (69.49%) and `005500a0` with the no-dummy variant (72.33%); each draft keeps
    its own best.
- **2-way pair (`502b4ff6c34758d2`)**: `0054e6b0` was kept at its original
  66.70% draft. Its call sequence maps 1:1 to `0054f3f0`
  (`54f980`→`543650`, `54fb80`→`550a30`, `54c5f0`→`543630`,
  `54cd10`→`550900`, `54cee0`→`544070`), lifting the previously non-compiling
  `0054f3f0` to 66.87%.
- **Compile repairs**: `0054f3f0` needed a forward declaration of
  `Unknown543650` and the correct arity for `fn_00543650`; `00543670` needed
  its accessor macros changed from three arguments to one.
- **Unique `00540240`**: the server-verified analog shape in the packet was
  reproduced with `fn_` externs. `/EHs` (not the packet's `/EHsc`) is required
  to emit the target's EH frame; removing `#pragma strict_gs_check(on)` raised
  the score from 73.87% to 81.04%.
- **Unique `0053fa50`**: the analog source from the packet was translated to
  `fn_` externs. `/O2 /Ob2 /Oy /GF /GS /EHs` with `#pragma optimize("", off)`
  scored 40.50% (the `/Od /Ob0` form scored 38.81%), improving on 25.90%.

## Shared blocker

The remaining byte differences in every family come from emulating a
`__thiscall` member with `extern "C" __fastcall fn_<addr>(self, int dummyEdx, ...)`.
MSVC 2008 spills the dummy EDX into a home slot and emits `xor edx,edx` at
call sites, while the original functions (and most of their callees) set only
ECX. `__thiscall` on a free function is rejected (`C3865`). Several flag and
declaration variants were measured and discarded:

- `/Od /Ob0 /GS /EHsc` (no pragma) removes the EH frame entirely for these
  sources (`0054e6b0`: 33.97%; `00540240` analog: 59.10%).
- `/GS` with the original `/O2 ... /EHs` pragma structure: `0054e6b0` 47.65%.
- Unnamed dummy EDX parameter: still emits the EDX home (`0054b520`: 66.67%).
- `/Od /Ob0 /GS /EHs` with an explicit `std::string` temporary:
  `0054e6b0` 50.00%; with a named string local: 44.29%.
- `#pragma strict_gs_check(on)` on `00540240`: 73.87% vs 81.04% without it.

Scratch variants, remapping scripts, and backups live in
`auto/manual/gemini/`; only the eight assigned drafts and gemini scratch files
were touched.
