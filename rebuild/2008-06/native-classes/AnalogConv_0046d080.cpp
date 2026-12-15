// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 0046d080 ?mapColor@LDraw2RobloxMapRoot@LDraw2Lua@RBX@@QAEHH@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "util/LDrawMapRoot.h"
extern "C" int __stdcall g(int);
int RBX::LDraw2Lua::LDraw2RobloxMapRoot::mapColor(int a)
{
    RBX::LDraw2Lua::LDraw2RobloxMapRoot *p = (RBX::LDraw2Lua::LDraw2RobloxMapRoot *)g(a);
    if (p)
        return *(int *)((char *)p + 8);
    return 1;
}
