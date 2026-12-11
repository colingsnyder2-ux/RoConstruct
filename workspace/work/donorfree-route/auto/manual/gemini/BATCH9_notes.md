# BATCH9 notes (local exact matching only; no submit)

Priority order: `004ab7f0`, `004f0b60`, `0050f2e0`, `0049d480`, `007a8290`, `005cdbf0`.

| addr | best score | exact? | results.json path | own class/struct? | external DEF? | blocker if any |
|---|---:|---|---|---|---|---|
| 004ab7f0 | 100% (1/1) | yes — `@fn_004ab7f0@12` 58 bytes IDENTICAL (relocs masked) | `C:\Users\colin\RoConstruct\work\2008-06\native-check-runs\20261124-200639-28b19a3e\results.json` | No | No — `fn_004baa40`, `fclose`, `operator delete` externs only | None locally. Exact is via hand-written `fn_004ab7f0`, not the real `??_EFilePacketLogger@@UAEPAXI@Z` symbol. |
| 004f0b60 | 65.326633% | no | `C:\Users\colin\RoConstruct\work\2008-06\native-check-runs\20261124-200919-50610a79\results.json` | No | No — `fn_004f0840` extern only | Generated EBP frame plus `push ebx; push edi`; target has no EBP and a different EH scratch layout (`push -1; push 0; mov eax, fs:[0]; ...; push ecx; push esi; mov [esp+4],esi; mov [esp+0x10],0`). |
| 0050f2e0 | 100% (1/1) | yes — `@fn_0050f2e0@16` 128 bytes IDENTICAL | `C:\Users\colin\RoConstruct\work\2008-06\native-check-runs\20261124-201054-490d6555\results.json` | No | No — callee externs only | None. Odd-case callees use `(self, outReg, outStack)` and are called `(self, out, out)` to force `mov edx,[esp+8]; push edx`. |
| 0049d480 | 51.648352% | no — exact 6/7 checks | `C:\Users\colin\RoConstruct\work\2008-06\native-check-runs\20261124-201238-7a8ea517\results.json` | Yes — `Local_0049d480_*` file-local stand-ins | No — boost headers plus `fn_<addr>` externs | Compile failure fixed by replacing `_internal_count` with a raw `boost::detail::shared_count` copy from `reinterpret_cast<char*>(p)+4`. Target is 418 bytes vs candidate 295: EH prologue order (`mov eax, fs:[0]` before `push -1`), `sub esp,0x4c` vs target `0x50`, EBX vs EBP for prior context, missing inlined boost `shared_ptr` destructor/refcount block and EH state stores. |
| 007a8290 | 82.700422% | no | `C:\Users\colin\RoConstruct\work\2008-06\native-check-runs\20261124-201258-6554564d\results.json` | Yes — `Local_007a8290_*` zlib mirrors | No — `memcpy` CRT only | Target enters with `strm` in EBX and `out` in EAX and has no argument-load prologue. The cdecl draft emits `push ebx; mov ebx,[esp+8]`, `push edi; mov edi,[esp+0x18]`, extra pops and `lea eax,[ebp+1]` instead of `mov eax,1`. Register ABI is not expressible in the allowed C++/MSVC form. |
| 005cdbf0 | 60.892388% (baseline 5.357143%) | no | `C:\Users\colin\RoConstruct\work\2008-06\native-check-runs\20261124-202123-2466433f\results.json` | Yes — `Local_005cdbf0_*` file-local stand-ins | No — callee externs only | Missing destructor EH prologue/state stores: target has `push -1; push 0; ...; push ecx; push esi; mov esi,ecx; push edi; mov [esp+8],esi` and state writes `1/0/-1`. The hand-inlined C-linkage body has no EH frame, pushes EDI late, and has a volatile sink store/load after the last call. The byte-exact 216-byte shape exists only as compiler-generated `??1Local_005cdbf0_S@@QAE@XZ`; MSVC will not inline that EH destructor into `@fn_005cdbf0@8`. |

## Current on-disk drafts

- `AutoRecover_004ab7f0.cpp` = gemini `v5_004ab7f0.cpp` (exact).
- `AutoRecover_004f0b60.cpp` = gemini `v6_004f0b60.cpp` (best near-miss).
- `AutoRecover_0050f2e0.cpp` = gemini `v4_0050f2e0.cpp` (exact).
- `AutoRecover_0049d480.cpp` = gemini `v4_0049d480.cpp` (compile failure fixed; best near-miss).
- `AutoRecover_007a8290.cpp` = `bk_007a8290.cpp` (baseline restored; best near-miss).
- `AutoRecover_005cdbf0.cpp` = gemini `v3_005cdbf0.cpp` (best near-miss restored after the last trial).

## Rejected trials in this batch

- `005cdbf0`: baseline `bk_005cdbf0.cpp` 5.357143%; probe without relocation-backed vtable stores 5.357143%; v2 with relocatable vtable stores and inline callee externs 49.73262%; v4 probe `__try/__except` and `__try/__finally` both emit EBP frames and were not promoted; v3 restored at 60.892388%.
- Earlier rejected attempts for the other five addresses are listed in the summary context; no source was left worse than its retained best.

No `roc submit`, commit or push was performed.
