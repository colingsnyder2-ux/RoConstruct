# Batch 8B notes (2008-06) — second pass

No new exact matches. All six drafts remain at their first-pass best scores; nothing
was submitted, committed, pushed, or integrated. Drafts were restored to their
retained best variants after each exploratory edit.

| addr | best score | exact? | results.json path | own_class? | blocker |
|---|---:|---|---|---|---|
| `005c3ab0` | 80.904523 | No | `work/2008-06/native-check-runs/20261124-200712-f6a558c8/results.json` | Yes — `ScriptLikeObject` | EH state writes must be byte (1/2/1) not dword; frame size 0x20 vs 0x1c; edx save introduced by passing unusedEdx to callees. Requires matching analog's constructor-style EH scope without edx preservation. |
| `0057ad70` | 68.378812 | No | `work/2008-06/native-check-runs/20261124-201258-310c4cb4/results.json` | Yes — minimal `RBX` classes | Body belongs in `??1DataModel@RBX@@UAE@XZ` (mangled) not the `fn_` thunk; needs real `DataModel.h`/`Service.h` offsets verified against 0x1c8/0x1f8/0x20c/0x234/0x260. |
| `005d8540` | 63.556851 | No | `work/2008-06/native-check-runs/20261124-201348-8bf353fc/results.json` | No — uses `RBX::Instance` | Packet ABI says `__stdcall`/`ret 8` but entry uses ECX; `__fastcall` probes regressed (lost EH frame, `ret 4` vs `ret 8`). Baseline restored. |
| `005e0c20` | 56.633499 | No | `work/2008-06/native-check-runs/20261124-201908-9009bf0c/results.json` | No | Boost date_time; frame 0x1c4 vs target 0x1c0; needs vendor include profile/flags from packet. Hidden-return-pointer probe scored lower (55.990017); best `v_5e0c20_2` restored. |
| `0061f730` | 70.000000 | No | `work/2008-06/native-check-runs/20261124-202927-3fd10c63/results.json` | Yes — `InferredHeld` | `boost::any_cast<shared_ptr<T>>(any*)` + explicit throw reached 70.0; remaining gap = prologue order (`mov eax,fs:[0]` first), frame 0xc vs 0x10, EH-state offsets, final copy register order. |
| `00595840` | 14.488636 | No | `work/2008-06/native-check-runs/20261124-201407-f29aa3bb/results.json` | Yes — `Slots`, `Owner`, `Binder` | Candidate 222 vs target 482 bytes; missing SEH frame, `sub esp,0x40`, EH-state writes. `fn_006a0920` has 8 args and `fn_00595780` has 3 stack args but draft declares fewer; Binder list should be `[ebx+0x10]`, not `+0x14`. |

## Retained active sources (unchanged)

- `005c3ab0` ← `v_5c3ab0_4.cpp` (backup `bk2_005c3ab0.cpp`)
- `0057ad70` ← `bk_0057ad70.cpp`
- `005d8540` ← `bk_005d8540.cpp`
- `005e0c20` ← `v_5e0c20_2.cpp` (backup `bk2_005e0c20.cpp`)
- `0061f730` ← `v_61f730_6.cpp` (backup `bk2_0061f730.cpp`)
- `00595840` ← `bk_00595840.cpp`

## New backups created this pass

- `auto/manual/gemini/bk2_005c3ab0.cpp`
- `auto/manual/gemini/bk2_005e0c20.cpp`
(0061f730 already had `bk2_0061f730.cpp` matching current best.)