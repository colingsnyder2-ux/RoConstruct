// STOPGAP: functional rewrite from disassembly, not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: 00412cf0 = factory: p = operator new(0xf0); run the MFC window-class base ctor (006a0e24, an mfc90 import thunk named
//   CMDIChildWnd::CMDIChildWnd in the registry) and set the vtable g_0080e684; returns p (0 if new failed).
//   0045fe10 = returns the address of the static at 0x81a39c (g_0081a39c).
#include <new>
extern "C" {
void __fastcall fn_006a0e24(void* self, int edx);
extern char g_0080e684[];
extern char g_0081a39c[];
void* __cdecl fn_00412cf0() {
    void* p = ::operator new(0xf0);
    if (!p) return 0;
    fn_006a0e24(p, 0);
    *(void**)p = g_0080e684;
    return p;
}
void* __cdecl fn_0045fe10() { return g_0081a39c; }
}
#pragma comment(linker, "/alternatename:@fn_006a0e24@8=??0CMDIChildWnd@@QAE@XZ")
#pragma comment(linker, "/alternatename:@fn_00412cf0@4=_fn_00412cf0")
#pragma comment(linker, "/alternatename:@fn_00412cf0@8=_fn_00412cf0")
#pragma comment(linker, "/alternatename:@fn_0045fe10@4=_fn_0045fe10")
#pragma comment(linker, "/alternatename:@fn_0045fe10@8=_fn_0045fe10")
