// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// CLSID_LuaFunction (CLuaFunction coclass id), 2008-06 exe VA 00816528 (data pushed as the REFCLSID of the
// reportWorkspaceSiteError call at 0042e391 in CLuaFunction::Call's catch funclet). Value read from the exe bytes
// (14 f7 d4 7f a6 8b d0 47 ab bf 0d 6f 11 63 52 1a); same table as CLSID_App at 00816508 (CAppGuids.cpp).
#include <guiddef.h>

extern const CLSID CLSID_LuaFunction = {0x7fd4f714, 0x8ba6, 0x47d0, {0xab, 0xbf, 0x0d, 0x6f, 0x11, 0x63, 0x52, 0x1a}};
