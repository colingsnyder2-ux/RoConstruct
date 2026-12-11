// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct P0 { char p[0x28]; }; struct B2 { int x; };
struct Q0 { char p[0x10]; }; struct E2 { int y; };
struct E : Q0, E2 {};
struct X;
struct V { virtual void v0(); virtual void v1(E2* a, X* b, B2* c); };
struct D : P0, B2 { void f(X* x, E* e, V* v); };
void D::f(X* x, E* e, V* v)
{
    v->v1(e, x, this);
}
