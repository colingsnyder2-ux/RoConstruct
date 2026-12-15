// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: sub_006f6650 (placeholder name for 006f6650 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"

extern "C" void* __cdecl sym();

void* __fastcall sub_006f6650(void* self, void* /*edx*/, void* a)
{
    void* p = sym();
    ((void* (__thiscall*)(void*, void*, void*))(*(void***)p)[0xe0 / 4])(p, self, a);
    return p;
}
