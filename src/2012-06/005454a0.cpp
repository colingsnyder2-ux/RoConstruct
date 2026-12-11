// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
extern "C" long __cdecl _InterlockedIncrement(volatile long*);
#pragma intrinsic(_InterlockedIncrement)
struct Rc1 { void* vt; volatile long n; };
struct Rc2 { void* vt; int pad; volatile long n; };
struct P1 { void* px; Rc1* pn;  P1(const P1& o) : px(o.px), pn(o.pn) { if (pn) _InterlockedIncrement(&pn->n); } };
struct P2 { void* px; Rc2* pn; ~P2(); P2(const P2& o) : px(o.px), pn(o.pn) { if (pn) _InterlockedIncrement(&pn->n); } };
struct T {
    P1 a; P2 b; std::string s;
    T(const T& o);
};
T::T(const T& o) : a(o.a), b(o.b), s(o.s) {}

