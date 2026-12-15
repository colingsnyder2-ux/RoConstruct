// STOPGAP: functional rewrite from disassembly, not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: 0043d7d0 = XTP property-grid item ctor (base 0043c020, vtables 00814ae4/00814a84/00814a7c, mode at +0x130 selects a CString at +0xac). SEH not reproduced.
#include <afx.h>
extern "C" {
extern char g_00814ae4[], g_00814a84[], g_00814a7c[], g_00814a74[], g_0080f0cc[], g_0080f0d0[];
void __fastcall fn_0043c020(void* self, int edx, void* a, void* b);
void* __fastcall fn_0043d7d0(char* self, int edx, void* a, void* b, int mode) {
    fn_0043c020(self, 0, a, b);
    *(int*)(self + 0x130) = mode;
    *(void**)self = g_00814ae4;
    *(void**)(self + 0x20) = g_00814a84;
    *(void**)(self + 0x10c) = g_00814a7c;
    *(float*)(self + 0x134) = 0.0f;
    *(float*)(self + 0x138) = 0.0f;
    *(float*)(self + 0x13c) = 0.0f;
    const char* s = mode == 0 ? g_0080f0cc : mode == 1 ? g_0080f0d0 : mode == 2 ? g_00814a74 : 0;
    if (s) *(CString*)(self + 0xac) = s;
    return self;
}
}
#pragma comment(linker, "/alternatename:_fn_0043d7d0=@fn_0043d7d0@12")
#pragma comment(linker, "/alternatename:_func_0043d7d0=@fn_0043d7d0@12")
#pragma comment(linker, "/alternatename:@func_0043d7d0@12=@fn_0043d7d0@12")
