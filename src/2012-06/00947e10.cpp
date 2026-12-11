// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct A { char pad[0x1b0]; bool flag; bool chk(); };
struct S { bool g(int); int f(A* a, int x); };
int S::f(A* a, int x) { if (!a->flag && !a->chk() && g(x)) return 1; return 0; }

