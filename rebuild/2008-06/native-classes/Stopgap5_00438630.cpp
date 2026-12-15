// STOPGAP: functional rewrite from disassembly, not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: 00438630 = XTP property-grid lookup-or-create by name (std::string at arg+4). Callee fn_006fa3b0 is
//   called with 1 arg then 2 args in the original; one 2-arg decl (second = 0) is used. ponytail: fix once callee arity is known.
#include <string>
extern "C" {
void* __fastcall fn_006fa3b0(void* self, int edx, const char* name, int flag);
int   __fastcall fn_00712460(void* self, int edx);
void* __fastcall fn_00716f60(void* self, int edx);
void  __fastcall fn_007117e0(void* self, int edx);
void* __fastcall fn_00438630(void* self, int edx, char* arg) {
    const char* s = ((std::string*)(arg + 4))->c_str();
    void* r = fn_006fa3b0(self, 0, s, 0);
    int found = fn_00712460(*(void**)((char*)r + 0xe4), 0);
    if (found) return (void*)found;
    void* it = fn_00716f60(fn_006fa3b0(self, 0, s, 0), 0);
    fn_007117e0(it, 0);
    return it;
}
}
#pragma comment(linker, "/alternatename:_fn_00438630=@fn_00438630@4")
#pragma comment(linker, "/alternatename:_func_00438630=@fn_00438630@4")
#pragma comment(linker, "/alternatename:@func_00438630@4=@fn_00438630@4")
