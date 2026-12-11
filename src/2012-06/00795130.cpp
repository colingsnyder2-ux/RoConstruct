// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct PadA { char p[0x1c]; };
struct Base { char q[0x11c]; };
struct V { int v; };
struct Der : PadA, Base, virtual V { void m(int); };
struct S { char pad[0x18]; void (Der::*pm)(int); void f(Base* p, int* v); };
void S::f(Base* p, int* v) { Der* d = static_cast<Der*>(p); (d->*pm)(*v); }

