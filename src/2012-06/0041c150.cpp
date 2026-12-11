// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct M { void (__cdecl *mgr)(void*, void*, int); };
struct Fn { M* m; int pad; char buf[20]; int more; };
struct B { virtual ~B(); int x; int y; int z; bool c; B(void* p, bool b, int u, Fn f); };
B::B(void* p, bool b, int u, Fn f) { x=1; y=1; z=(int)p; c=false; if (b && f.m && f.m->mgr) f.m->mgr(f.buf, f.buf, 2); }
