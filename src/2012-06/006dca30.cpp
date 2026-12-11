// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Mgr { void (__cdecl *mgr)(void*, void*, int); };
struct Fn1 { Mgr* vt; int x; char buf[0x20]; Fn1(int a); ~Fn1() { if (vt) { void* b = buf; void (__cdecl *fn)(void*, void*, int) = vt->mgr; if (fn) fn(b, b, 2); } } };
struct S { void g(Fn1*); void f(int a); };
void S::f(int a) { Fn1 fn(a); g(&fn); }

