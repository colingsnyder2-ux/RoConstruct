// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <intrin.h>
struct Cnt { virtual void v0(); virtual void v1(); virtual void dispose(); int pad; long use; void release() { if (_InterlockedDecrement(&use) == 0) dispose(); } };
struct SP2 { void* px; Cnt* pn; SP2(const SP2& o) : px(o.px), pn(o.pn) { if (pn) _InterlockedIncrement(&pn->use); } ~SP2() { if (pn) pn->release(); } };
struct Fn { char d[0x14]; Fn(const Fn& o); ~Fn(); };
struct X { SP2 s; Fn f; X(const X& o); };
X::X(const X& o) : s(o.s), f(o.f) {}
