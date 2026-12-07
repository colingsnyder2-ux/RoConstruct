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

Registry relabels awaiting owner: 00664ac0 = read_string (not llex), 006279d0 = scanformat (not str_format).
