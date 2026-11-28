# Hand-Fix Campaign Report (2008-06)

## Overview
- `review_targets.txt` total: 103
  - Skipped (29 — already defined natively in non-AutoRecover or `vendor/` units)
  - Already exact pre-campaign (1 — `0041c8f0`, defines `struct Local_0041c8f0_Shared`)
  - Processed in Batches 1–6 (51 targets): **47 exact**, **4 blocked**
  - Processed in Batches 7–9 (22 targets): **2 exact**, 18 near-miss/blocked (details below)
- Extra requested functions:
  - `005016f0` (`Render::getCPUSpeed`): **exact 1/1 []**, `own_class=False`, external `DEF=True` -> added to `llm_candidates.txt`
  - `00501590` (`Render::getCPUMake`) & `005019f0` (`Render::getMaxRes`): **exact 2/2 []** & **7/7 []** as `static` (matching `RenderSpecData.cpp`); MSVC 2008 only hoists `sret` (`esi`) to prologue on `static` internal linkage (non-static scored 90.2% / 75.6%). Restored exact `static` versions; excluded from `llm_candidates.txt` (`DEF=False`).
  - `006dba00` (`func_006dba00`): **exact 1/1 []**, 1-arg `__fastcall` thunk (`add ecx, 0x54; jmp`), `own_class=False`, external `DEF=True` -> added to `llm_candidates.txt`
  - `0067c4b0` (`func_0067c4b0`): verified **exact 1/1 []**, external `@fn_0067c4b0@12` (`DEF=True`), already in `llm_candidates.txt` line 93
  - `MainLogManager::getLogFileName`: implemented natively in `rebuild/2008-06/native-classes/MainLogManagerRecovery.cpp` (`00427f30` **100% byte-exact**, `DEF=True`; `??1MainLogManager` still exact, `??0MainLogManager` unchanged 76.65%; backup `gemini/bk_MainLogManagerRecovery.cpp`)
  - `ATL::CImage::Create`: verified absent from `work/donorfree-route/linkexp/qt_und.txt` (resolved by library fix)

## Total New Exact Addresses: 51 AutoRecover + 1 Native (`MainLogManager::getLogFileName`)

### Appended to `auto/llm_candidates.txt` (24 clean external exacts, `fake_names=[]`, zero struct/class defs, `DEF=True`)
`004c66c0`, `004c6710`, `004c0420`, `005d1bb0`, `0062b970`, `005d7d20`, `005a7770`, `00502f40`, `006448f0`, `005d2410`, `0062c1c0`, `004a4830`, `005ee310`, `007baf50`, `00629ac0`, `005cc690`, `006662f0`, `00473980`, `00473350`, `00474c60`, `005016f0`, `006dba00`, `004ab7f0`, `0050f2e0`

### Exact with internal `static` linkage (`own_class=False`, `DEF=False`, excluded from `llm_candidates.txt`: 4)
`00501590`, `005019f0`, `00474a50`, `00472f10`

### Exact with file-local `Local_*` / helper structs (`fake_names=[]`, excluded from `llm_candidates.txt`: 23)
`004c6980`, `004c67f0`, `004c9930`, `004c6870`, `004c69e0`, `00492ea0`, `005d9db0`, `005d2990`, `005da7e0`, `005fe930`, `005ad2b0`, `005d4d20`, `005d8170`, `005d81d0`, `005fdcf0`, `006188e0`, `005d5690`, `007015c0`, `00704da0`, `00667ec0`, `004737b0`, `00472920`, `00475d60`

## Skipped Addresses (29 — already defined natively)
- `0047e1d0`: `vendor/g3d-6.09/GLG3Dcpp__roc_header_0bc5fec577e8514a__O2GSEHscMD.cpp`
- `0048dca0`: `AppUnit48C_2008Signals.cpp`
- `0049edb0`: `NetworkClientServer2008Client.cpp`
- `004a0780`: `AppUnit4A0ClientDescriptors.cpp`
- `004a1580`, `004a42c0`: `NetworkClientServer2008Server.cpp`
- `004aa150`, `004aa2c0`: `NetworkSettings.cpp`
- `004db220`, `004db400`: `ViewNewPartMesh2008.cpp`
- `00540440`: `SceneManagerAggregating2008.cpp`
- `00540830`: `AppUnit540_2008AggregatingSceneManager.cpp`
- `00564a60`, `00564be0`, `00564d70`: `DebugSettings.cpp`
- `00598710`, `00598750`: `AppUnit594_2008Decal.cpp`
- `005b2670`: `AppUnit5B0_2008Accoutrement.cpp`
- `005bb940`: `AppUnit5B4SoundReflection.cpp`
- `005d2670`: `ServiceProviderSpawnCreate.cpp`
- `005edde0`, `005ee120`, `005ee4a0`, `005eea70`: `SurfacePropDescriptor.cpp`
- `0062b5c0`: `AppUnit628Explosion.cpp`
- `0062e460`: `BodyMovers.cpp`
- `0063c430`: `Seat.cpp`
- `006f4e60`: `vendor/xtp-11.2.2-shared-mfc-string-calls/roc_espclaude_3b1ba1467e3c49e0__O2MDGSEHscOb.cpp`

## Blocker Categories (4)
- `/Od` free `__thiscall` forbidden (`C3865` -> `__fastcall` spills `edx` under `/Od`): **2** (`00550f60` 93.3%, `0054aed0` 89.7%)
- x87 register scheduling swap (3 insns in `598B`): **1** (`005ce480` 99.2%)
- Deleting-destructor `??_E` vs `??_G` symbol-map mismatch: **1** (`0068b6a0` 0.0%)

## Untouched / Paused Targets (Batches 7–9: 22)
`0054e6b0`, `0054f3f0`, `0054b520`, `00543670`, `00544780`, `005500a0`, `00540240`, `0053fa50`, `005c3ab0`, `0057ad70`, `005d8540`, `005b23f0`, `005b2bb0`, `005e0c20`, `0061f730`, `00595840`, `004ab7f0`, `004f0b60`, `0050f2e0`, `0049d480`, `005cdbf0`, `007a8290`

## Batches 7-9 progress (partial, updated 2026-11-25)
- New exacts (clean external, DEF=True, fake_names=[], own_class=False):
  - 004ab7f0 (??_EFilePacketLogger@@UAEPAXI@Z, 58 B exact) -> work/2008-06/native-check-runs/20261124-200640-c3a99c6c/results.json
  - 0050f2e0 (unc_0050f2e0 / G3D::GImage::encode, 128 B exact) -> work/2008-06/native-check-runs/20261124-201056-28b12f1b/results.json
- Already exact (confirmed, already in llm_candidates.txt): 005b23f0, 005b2bb0.
- Compile failures fixed: 0054f3f0, 00543670, 0049d480.
- Batch 7 (8 targets): no new exacts; shared blocker is C __fastcall emulation of __thiscall forcing EDX spills/xor edx,edx absent from originals. Best scores 40.50-81.04%.
- Batch 9 near-misses: 004f0b60 65.33%, 0049d480 51.65%, 007a8290 82.70%, 005cdbf0 60.89%.
- Batch 8 (6 targets): no new exacts. Best scores: 005c3ab0 80.90%, 0061f730 70.00% (improved from 50.34% via boost::any_cast + explicit throw_exception), 0057ad70 68.38%, 005d8540 63.56%, 005e0c20 56.63%, 00595840 14.49%. 005b23f0/005b2bb0 left untouched.
