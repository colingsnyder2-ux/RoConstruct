// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Q { void g(int a); };
struct P { char pad[0xa4]; Q* q; };
struct O { char pad[0xe4]; P* p; };
struct S { char pad[0x198]; O* o; void f(int a); };
void S::f(int a)
{
    P* p = o->p;
    if (p) { Q* q = p->q; if (q) q->g(a); }
}
