// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <intrin.h>
#pragma intrinsic(_InterlockedIncrement)
struct Cnt { int vt; volatile long use; };
struct SC {
    Cnt* p;
    SC(const SC& o) : p(o.p) { if (p) _InterlockedIncrement(&p->use); }
};
struct C {
    int a, b, c;
    SC sc;
    int d, e, f;
    C(const C& o);
};
C::C(const C& o) : a(o.a), b(o.b), c(o.c), sc(o.sc), d(o.d), e(o.e), f(o.f)
{
}
