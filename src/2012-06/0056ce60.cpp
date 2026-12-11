// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct S { void g(int); };
S *f(S *p, int n)
{
    p->g(n);
    p->g(n + 2);
    return p;
}
