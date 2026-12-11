// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct X;
X* getx();
struct R { bool check(X* x); };
struct Q { char pad[0xc]; R* r; };
struct Pre { char pad[0x1c]; };
struct P : Pre, Q { };
struct S { char pad[0x38]; P* p; P* f(); };
P* S::f()
{
    P* pp = p;
    if (pp) {
        Q* q = pp;
        if (q) { R* r = q->r; if (r->check(getx())) return static_cast<P*>(q); }
    }
    return 0;
}

