# Batch 8 notes (2008-06)

No exact matches were reached. Nothing was submitted, committed, pushed, or integrated.

| addr | best score | exact? | results.json path | own class/struct? | external DEF? | blocker |
|---|---:|---|---|---|---|---|
| `005c3ab0` | 80.904523 | No | `work/2008-06/native-check-runs/20261124-200712-f6a558c8/results.json` | Yes — `ScriptLikeObject` | Yes — `g_00838*`, `fn_005c3960`, `fn_00555af90` | Target has constructor-style EH-state setup and byte writes `1/2/1`; draft emits flat dword stores and `xor edi,edi`. Near the local attempt cap. |
| `0057ad70` | 68.378812 | No | `work/2008-06/native-check-runs/20261124-201258-310c4cb4/results.json` | Yes — minimal `RBX` classes | Yes — `g_00830*` vtables | The ~674-byte compiler-generated destructor sequence belongs in `??1Local_0057ad70@@QAE@XZ`, not the scored `@fn_0057ad70@8` thunk. |
| `005d8540` | 63.556851 | No | `work/2008-06/native-check-runs/20261124-201348-8bf353fc/results.json` | No — uses `RBX::Instance` | No | Exact vendor body found (`Instance::visitDescendents`), but packet ABI says `__stdcall`/`ret 8` while entry uses ECX. C-linkage `__fastcall` probes regressed (lost EH frame, `ret 4` vs `ret 8`); baseline restored. |
| `005e0c20` | 56.633499 | No | `work/2008-06/native-check-runs/20261124-201908-9009bf0c/results.json` | No | Yes — `fn_005be120`, `fn_005e01b0`, `fn_005e0020` | Candidate frame `sub esp,0x1c4` vs target `0x1c0`; local offsets and register/spill order differ. Hidden-return-pointer probe scored lower (55.990017); best `v_5e0c20_2` restored. |
| `0061f730` | 70.0 | No | `work/2008-06/native-check-runs/20261124-202927-3fd10c63/results.json` | Yes — `InferredHeld` | No | Improved from 50.344828 to 70.0 with `boost::any_cast<shared_ptr<T>>(any*)` + explicit throw. Candidate is 168 bytes vs target 172; prologue order (`mov eax,fs:[0]` first), `sub esp,0xc` vs `0x10`, EH-state store offsets, and final copy register order still diverge. Six-attempt cap reached. |
| `00595840` | 14.488636 | No | `work/2008-06/native-check-runs/20261124-201407-f29aa3bb/results.json` | Yes — `Slots`, `Owner`, `Binder` | Yes — many `fn_0059*`/`fn_006a0920` and `g_0047d410` | Candidate 222 bytes vs target 482; missing SEH frame, `sub esp,0x40`, and EH-state writes. Packet says `fn_006a0920` has 8 args and `fn_00595780` has 3 stack args, but the draft declares fewer; Binder list should be `[ebx+0x10]`, not `+0x14`. |

## Retained active sources

All six active drafts under `rebuild/2008-06/native-classes` were hash-checked against their retained best variants:

- `005c3ab0` ← `v_5c3ab0_4.cpp`
- `0057ad70` ← `bk_0057ad70.cpp`
- `005d8540` ← `bk_005d8540.cpp`
- `005e0c20` ← `v_5e0c20_2.cpp`
- `0061f730` ← `v_61f730_6.cpp` (backup: `bk2_0061f730.cpp`)
- `00595840` ← `bk_00595840.cpp`
