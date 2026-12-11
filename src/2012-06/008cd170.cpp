// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Q { int q; };
struct I { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(Q*, char*); };
extern I* g;
struct P { int p[7]; };
struct BodyMover : P, Q { void f(); };
void BodyMover::f()
{
    char flag = 1;
    g->v3(this, &flag);
}