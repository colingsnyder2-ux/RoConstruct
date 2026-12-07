# Stage 5 import diff: remaining blockers (12-06, canonical playsolo156: missing 7, extra 5)

Fixed today: #265 new[] (149), #3659/#3936 CRobloxApp no DECLARE_DYNAMIC (150), #3545 CClassImages + FMOD setUserData (151), freopen Lua 5.1.x (152/156), stdinl no-PCH (153), gdiplus alias (154), 10 msvcp90 via MachineConfiguration link order (155).

| diff | cause | needed |
|---|---|---|
| rgmain Node::getLights (orig 0069fd20 = linker import thunk) | rebuild/2008-06/layout/client/app/humanoid/Humanoid.cpp ~649-670 defines a stand-in `Ogre::Node::getLights` calling `g_0080414c`; dup5_client_app_humanoid_Humanoid.obj then defines it locally | remove the stand-in in the layout source (owner route); the thunk comes from a real Node-derived vtable reference. Same file has `int volatile dummy = 0;` (~line 645): keep-variable, not 1:1 |
| rgmain Quaternion(Real x4) ctor (00674790 cylinderAlongX), extra Vector3::normalisedCopy (AdornRbxGfxShapes.obj) | Ogre headers in native-headers/OgreRbxEntityImports declare inline vs exported differently from Roblox's Ogre build | match inline/out-of-line declarations to the original import set |
| basic_string(size_t,char) (0064e660 Mouse::update) | Mouse::update not linked (dropped by /OPT:REF: no caller/vtable ref in our build) | recover its referrer |
| _String_val copy ctor (007a6276 thunk), allocator<char>() (0044f480, 00451210), locale::id(size_t) (007ee940 static init) | stage objs 004908a0/004ad8b0/005a83b0 (src/2008-06 analogs) define inline COMDATs that beat the import | real units for those analogs |
| mfc90 #3726 GetString (00412f40) | fresh_XTPDockingPaneManager.obj (old baseline, unknown provenance) calls #910 operator const char* | rebuild that XTP unit from source |
| extra _Xlen (004908a0.obj) | analog src/2008-06/004908a0.cpp carries string code the original lacks | real unit |
| extra codecvt<wchar_t,char> ctor/dtor (Boostconvert), ios_base ctor (Sparkles attribution) | not examined | - |

Registry relabels: 00664ac0 = read_string, 006279d0 = scanformat (owner-approved, applied 12-06). Awaiting owner: 00625d80 = math_floor (not math_ceil; calls _floor); 00585420 = `?getVariant@?$RefPropDescriptor@VJointInstance@RBX@@VPartInstance@2@@Reflection@RBX@@UBEXPBVDescribedBase@23@AAVValue@23@@Z` (ours exact 85/85 from Fn_00585420.cpp; the abstract-base label pairs bodydiff with a stand-in); 0060285d = inline GuiBuilder::getVerb, mark placeholder (it cuts buildMenu 00602770, which is exact 399/399).

Remaining __FILE__ path leaks after 157: G3DWin32Window.obj / Unit_0050eef0.obj (devlib analog lib) reach Table.h/GWindow.h/GImage.cpp via native-headers/../../../tools/libs/g3d-6.09; MFC afxwin1/2.inl original path is `C:\Program Files\Microsoft Visual Studio 9.0\VC\atlmfc\include` (would need that directory on C:, owner call).

## Data axis (datascan.py, 12-06)
- datascan.py: content-based .rdata/.data compare (46 s). Canonical 156: .rdata exact 3401 + unverified-reloc 3681, reloc-differ 594, bytes-differ 25, conflicting 84; .data exact 94 + 180, reloc-differ 43, bytes-differ 15. Most differ rows are extent/vote false positives.
- Real class: __FILE__ strings. Original has 13 relative (`.\glg3dcpp\VAR.cpp`, `.\Workspace.cpp`) and 7 absolute header paths (`d:\Roblox\Releases\2008.06.17\Client\Rendering\g3d\include\G3D/Table.h`, `d:\roblox\releases\2008.06.17\client\rendering\ogresdk\include\OgreAny.h`); ours has 10 `C:\Users\...\RoConstruct\...` paths (also a local path leak). Fix = build-environment: compile those units with cwd = project dir and relative source args, headers reached via a `d:\Roblox\Releases\2008.06.17\...` tree (subst/junction), case as the original.
