// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct U { void upd(); };
struct C { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void set(float a); int p; int p2; U* a; U* b; void f(float x); };
void C::f(float x) { a->upd(); b->upd(); set(x); }
