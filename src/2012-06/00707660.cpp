// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <intrin.h>
struct Cnt { int pad; long use; };
struct SP { void* px; Cnt* pn; SP(const SP& o) : px(o.px), pn(o.pn) { if (pn) _InterlockedIncrement(&pn->use); } };
struct Pair { SP a; SP b; };
struct X { int p0, p1, p2; SP a; SP b; bool f, g; X(int a1, int a2, int a3, const Pair* p, bool f_); };
X::X(int a1, int a2, int a3, const Pair* p, bool f_) : p0(a1), p1(a2), p2(a3), a(p->a), b(p->b), f(f_), g(false) {}
