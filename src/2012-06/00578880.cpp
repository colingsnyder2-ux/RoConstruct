// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct L { short a, b; };
struct Sub { void h(L* l); };
struct R { int x; Sub sub; };
struct Q;
void g1(Q* q, L* l);
int g2();
void __cdecl f(R* r, Q* q)
{
    L l;
    l.a = 0;
    l.b = 0;
    g1(q, &l);
    r->x = g2();
    r->sub.h(&l);
}
