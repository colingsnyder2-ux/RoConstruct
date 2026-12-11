// STOPGAP: functional rewrite from disassembly, not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: 00440db0 = XTP property-grid item ctor (base 0043ea20, vtables 00815524/008154c4/008154bc, then fn_007119f0 with a CString literal at 00815620). SEH not reproduced.
#include <afx.h>
extern "C" {
extern char g_00815524[], g_008154c4[], g_008154bc[], g_00815620[];
void __fastcall fn_0043ea20(void* self, int edx, void* a, void* b);
void __fastcall fn_007119f0(void* self, int edx, CString s);
void* __fastcall fn_00440db0(char* self, int edx, void* a, void* b) {
    fn_0043ea20(self, 0, a, b);
    *(void**)self = g_00815524;
    *(void**)(self + 0x20) = g_008154c4;
    *(void**)(self + 0x10c) = g_008154bc;
    fn_007119f0(self, 0, CString(g_00815620));
    return self;
}
}
#pragma comment(linker, "/alternatename:_fn_00440db0=@fn_00440db0@8")
#pragma comment(linker, "/alternatename:_func_00440db0=@fn_00440db0@8")
#pragma comment(linker, "/alternatename:@func_00440db0@8=@fn_00440db0@8")
