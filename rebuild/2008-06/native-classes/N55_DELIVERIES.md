# n52/n55 delivery manifest (bdiff 9 -> 7 -> 5)

Rows cleared after the n51 gate. Object-level deliveries live under
`out/one-build/native-sources/cand/n52/` and `.../n55/` (gitignored) and are
staged through `work/native-client/link/rounds-n5{2,5}-*.txt`. The recipes below
reproduce them from the libcache preprocessed corpus.

## 00647190 GlueJoint::putInKernel  (n52)

- Source: rbxgs `.i` (`work/libcache/rbxgs/21022/roc_trial_5f2510aaf1d0b5ed.cpp.i`),
  extract up to the end of `GlueJoint::putInKernel`.
- Compile bare (no recipe defines; the `.i` is already preprocessed):
  `/O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast`.
- Insert before `client_app_v8tree_V8treeMiscI.cpp.obj` (same mangled name).
- `.debug$F` relocations in the extract obj are zeroed (debug-only references).
- `?getPV@NativeBodyPVView@...` is referenced only from debug data; supplied by
  `rebuild/2008-06/native-classes/KernelGetPVStub.cpp` plus
  `/include:?getPV@NativeBodyPVView@RBX@@QBEABVPV@2@XZ`.

## 00630610 BodyThrust::computeForce  (n52)

- Source: rbxgs `.i`, extract of `NativeThrust::computeForce`, then the stand-in
  class is renamed `NativeThrust` -> `BodyThrust` (same-length rewrite).
- Compile `/O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast`; insert before
  `client_app_util_DataModelEvaluate.cpp.obj`.
- `.debug$F` relocations zeroed.

## 00609da0 Feature::computeLocalCoordinateFrame  (n55)

- Source: rbxgs `.i`. Lane fixes before compiling:
  - `extern const char* s{Glue,Instance,JointInstance,Motor,Rotate,RotateP,RotateV,Snap,Weld};`
    -> `extern const char* const ...` and `extern const char* sPart;` ->
    `extern char* sPart;` to match the real build's mangled data symbols
    (`QBDB`, `PADA`).
  - `Instance::predelete` and `~Instance` made public.
- Compile `/O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast`, extract the function.
- Obj surgery on the extract (all reproducible with `objdefs`):
  - `.CRT$XC*` initializer relocations zeroed (stand-in descriptor registration
    is never needed by a getter).
  - `?getRenderCoord@Feature@RBX@@IBE_NAAVCoordinateFrame@G3D@@@Z` renamed
    `?getRenderCoorx@...` so the original feature TU's copy wins the COMDAT.
- Stage: swap `client_app_v8datamodel_feature.cpp.obj` with a copy whose
  `computeLocalCoordinateFrame` symbol is renamed `...FramX...`; append the
  extract and `/include:?computeLocalCoordinateFrame@Feature@RBX@@QBE?AVCoordinateFrame@G3D@@XZ`.
