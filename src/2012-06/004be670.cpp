// from server: 90% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct P { void* h(); }; struct C { char p[0xc]; P* q; int g(void* a); int f(); }; int C::f() { if (q) return g(q->h()); void* z = 0; return g(z); }
