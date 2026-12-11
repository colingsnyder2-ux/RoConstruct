// from server: 92% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
extern bool gf; struct M { int x; }; struct C { char p[0x10]; M m; int f(int a); }; int __stdcall g1(C* c, int a); int __stdcall g2(M* c, int a);
int C::f(int a) { if (gf) return g1(this, a); return g2(&m, a); }
