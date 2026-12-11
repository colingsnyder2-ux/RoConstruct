// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
struct Guard {
    void* cs;
    Guard(void* c) : cs(c) { EnterCriticalSection(cs); }
    ~Guard() { LeaveCriticalSection(cs); }
};
struct A { int x; };
struct Local { int d[3]; };
struct M1 { void f(Local* out, A* a); };
struct M2 { void g(A* a); };
struct U {
    int pad;
    char cs[0xb4];
    M1 m1;
    char pad2[0x22c - 0xb8 - 1];
    M2 m2;
    void f(A a);
};
void U::f(A a)
{
    Guard g(cs);
    Local l;
    m1.f(&l, &a);
    m2.g(&a);
}
