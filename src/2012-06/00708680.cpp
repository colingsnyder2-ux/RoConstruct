// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct L { char d[0x20]; L(); ~L(); };
struct MB { void g(int, int, L&, int); void f(int a, int b, int c); };
void MB::f(int a, int b, int c) { L l; g(a, b, l, c); }
