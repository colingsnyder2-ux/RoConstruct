// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Ex { __declspec(dllimport) Ex(); char d[12]; };
extern char exType;
static int g;
bool __cdecl check(void* p, int k);
void** __cdecl getp();
extern "C" __declspec(noreturn) void __stdcall throwException(void*, void*);
struct HandlesBase {
    char pad[0x84]; int value;
    void notify(void* p);
    void set(int v);
};
void HandlesBase::set(int v)
{
    if (value != v) {
        if (!check(*getp(), 4)) { Ex e; throwException(&e, &exType); }
        value = v;
        notify(&g);
    }
}
