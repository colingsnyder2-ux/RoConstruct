// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Ex { __declspec(dllimport) Ex(); char d[12]; };
extern char exType;
bool __cdecl check(void* p, int k);
void** __cdecl getp();
void __cdecl crash(const char* s);
extern "C" __declspec(noreturn) void __stdcall throwException(void*, void*);
int __cdecl f()
{
    if (!check(*getp(), 3)) { Ex e; throwException(&e, &exType); }
    crash("User-generated crash");
    return 0;
}
