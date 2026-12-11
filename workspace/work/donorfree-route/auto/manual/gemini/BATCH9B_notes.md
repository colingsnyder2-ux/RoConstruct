# BATCH9B notes (second pass, local exact matching only; no submit)

Addresses worked: `004f0b60`, `0049d480`, `007a8290`, `00540240`, `0053fa50`.
Commands run from `work/donorfree-route`. No `roc submit`, commit, push, or ledger/report edits.

| addr | best score | exact? | results.json path | own_class? | blocker |
|---|---:|---|---|---|---|
| 004f0b60 | 65.326633% | no | `C:\Users\colin\RoConstruct\work\2008-06\native-check-runs\20261124-203323-4f60dd33\results.json` | No | MSVC emits an EBP frame (`push ebp; mov ebp,esp`) plus `push ebx; push edi` and a rethrow funclet, while the target is ESP-frame only (`push ecx; push esi`) with EH state at `[esp+0x10]`. Tried `/EHsc`, `/EHs`, `__try/__finally`, guard RAII, and flag variants; the EBP frame is inherent to the hand-written try/catch rethrow. |
| 0049d480 | 51.648352% | no | `C:\Users\colin\RoConstruct\work\2008-06\native-check-runs\20261124-203734-aefe3962\results.json` | Yes (`Local_0049d480_*`) | Candidate is 295 B vs 418 B target: EH prologue order, `sub esp,0x4c` vs `0x50`, EBX-vs-EBP for saved context, and missing inlined boost `shared_ptr` destructor/refcount/EH state stores. |
| 007a8290 | 82.700422% | no | `C:\Users\colin\RoConstruct\work\2008-06\native-check-runs\20261124-203800-97e70a82\results.json` | Yes (`Local_007a8290_*`) | Target enters with `strm` in EBX and `out` in EAX (register ABI) and has no argument-load prologue, `lea eax,[ebp+1]`-free `mov eax,1`, and different pops. Not expressible in allowed C++/MSVC form. |
| 00540240 | 81.038961% | no | `C:\Users\colin\RoConstruct\work\2008-06\native-check-runs\20261124-203808-bd93ec13\results.json` | Yes (`Handle`, `Bucket`, `Local_00540240_S`) | Only EDX home slot + two `xor edx,edx` remain; emulating `__thiscall` with `extern "C" __fastcall fn_` forces the dummy EDX spill. |
| 0053fa50 | 40.648379% | no | `C:\Users\colin\RoConstruct\work\2008-06\native-check-runs\20261124-203853-cf122ca3\results.json` | Yes (`Local_0053fa50_*`) | Analog shape partially reproduced; EBP frame `+0xc`, EDX home slot, and tail-call order not fully aligned under `__fastcall` emulation. Flag change to `/Od /Ob0 /GS /EHsc` with `strict_gs_check(on)` lifted 40.50% -> 40.65%. |

## Best drafts retained
- `AutoRecover_004f0b60.cpp` = `gemini/v6_004f0b60.cpp` (65.33%)
- `AutoRecover_0049d480.cpp` = `gemini/v4_0049d480.cpp` (51.65%)
- `AutoRecover_007a8290.cpp` = `gemini/bk_007a8290.cpp` (82.70%)
- `AutoRecover_00540240.cpp` = prior best (81.04%)
- `AutoRecover_0053fa50.cpp` = `gemini/v10_0053fa50.cpp` (40.65%)

Backups created: `gemini/bk2_004f0b60.cpp`, `bk2_0049d480.cpp`, `bk2_00540240.cpp`, `bk2_0053fa50.cpp` (current drafts differed from older `bk_` files); `007a8290` already matched `bk_`.

No exact results achieved in this pass. No submit/commit/push performed.