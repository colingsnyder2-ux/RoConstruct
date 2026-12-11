// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Mem { void f(float x); };
struct H { char pad[0x298]; Mem m; };
struct P0 { virtual void a(); };
struct P1 { virtual void b(); };
struct B : P0, P1 { B(H* h, int a); virtual ~B(); };
struct D : B { D(H* h, int a); virtual void a(); virtual void b(); };
D::D(H* h, int a) : B(h, a) { h->m.f(0.0f); }
