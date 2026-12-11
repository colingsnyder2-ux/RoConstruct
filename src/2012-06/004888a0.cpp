// from server: 68% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct W { int v; W(const W &o) : v(o.v) {} };
struct B { W *a; W *b; int c; };
void g(B, W *, W *);
void f(W a, W b, int c)
{
    B x; x.a = &a; x.b = &b; x.c = c;
    g(x, &a, &b);
}
