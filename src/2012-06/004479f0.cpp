// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct VT { void (__cdecl *m)(void*, void*, int); };
struct B { virtual ~B() {} };
struct Fn { const VT* vt; int pad; char buf[0x18]; ~Fn() { if (vt) { void (__cdecl *f)(void*, void*, int) = vt->m; if (f) f(buf, buf, 2); } } void assign(const B&); };
struct Tmp : B { int x; Tmp(int a) : x(a) {} };
void f(int a, Fn fn) { Tmp t(a); fn.assign(t); }
