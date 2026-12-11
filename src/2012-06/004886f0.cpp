// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Pool { char cs[24]; void* head; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(Pool*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(Pool*);
Pool* getPool();
struct Obj { void* next; void destroy(); };
struct Ap { Obj* p; Obj* release() { Obj* t = p; p = 0; return t; } };
struct H { Obj* p; H& set(Ap a); };
H& H::set(Ap a) {
    Obj* np = a.release();
    Obj* old = p;
    if (np != old && old) {
        old->destroy();
        Pool* pl = getPool();
        EnterCriticalSection(pl);
        old->next = pl->head;
        pl->head = old;
        LeaveCriticalSection(pl);
    }
    p = np;
    return *this;
}

