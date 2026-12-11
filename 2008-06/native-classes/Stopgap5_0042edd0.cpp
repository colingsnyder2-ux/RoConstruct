// STOPGAP: functional rewrite from disassembly, not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: 0042edd0 = stdcall(obj): format a name string via CString::Format(fmt@00810c38, std::string from fn_005a6bc0) and call obj->vtbl[3](text). SEH not reproduced.
#include <afx.h>
#include <string>
extern "C" {
extern void* g_0096ef44;
extern char g_00810c38[];
void __cdecl fn_005a6bc0(std::string* out, void* v);
void __stdcall fn_0042edd0(void* obj) {
    __declspec(align(4)) char buf[sizeof(std::string)];
    std::string* S = (std::string*)buf;
    fn_005a6bc0(S, g_0096ef44);
    CString C;
    C.Format(g_00810c38, S->c_str());
    ((void (__fastcall*)(void*, int, const char*))(*(void***)obj)[3])(obj, 0, C.GetString());
    S->~basic_string();
}
}
#pragma comment(linker, "/alternatename:_fn_0042edd0=_fn_0042edd0@4")
#pragma comment(linker, "/alternatename:_func_0042edd0=_fn_0042edd0@4")
