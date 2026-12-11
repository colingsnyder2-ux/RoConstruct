// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct P4 { double a, b, c, d; };
struct Reg { void h(const char*, double*); };
struct X;
Reg* __stdcall g(X*);
void __stdcall f(X* x, P4* p) {
    Reg* r = g(x);
    r->h("IMMEDIATE_PRIORITY", &p->a);
    r->h("HIGH_PRIORITY", &p->b);
    r->h("MEDIUM_PRIORITY", &p->c);
    r->h("LOW_PRIORITY", &p->d);
}

