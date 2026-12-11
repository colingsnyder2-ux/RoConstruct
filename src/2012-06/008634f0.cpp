// from server: 91% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <intrin.h>
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
struct Ex { __declspec(dllimport) Ex(); char d[16]; };
extern char exType;
extern "C" __declspec(noreturn) void __stdcall throwException(void*, void*);
void* __cdecl getEvent();
struct Lock {
    volatile long* state; bool owns;
    void f();
};
void Lock::f()
{
    if (!owns) { Ex e; throwException(&e, &exType); }
    long old = _InterlockedExchangeAdd(state, (long)0x80000000);
    if (!(old & 0x40000000) && old > (long)0x80000000) {
        if (!_interlockedbittestandset(state, 30))
            SetEvent(getEvent());
    }
    owns = false;
}

