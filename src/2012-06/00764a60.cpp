// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct VT { void (__cdecl *m)(void*, void*, int); };
struct Fn { const VT* vt; int pad; char buf[0x18]; Fn() : vt(0) {} ~Fn() { if (vt) { void (__cdecl *f)(void*, void*, int) = vt->m; if (f) f(buf, buf, 2); } } };
struct Obj { virtual void v0(int, Fn*); };
struct S { char pad[0x2c]; Obj* o; void f(int a); };
void S::f(int a) { Obj* ob = o; Fn fn; ob->v0(a, &fn); }

