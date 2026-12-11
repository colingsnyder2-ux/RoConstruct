// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct B { char pad[0xa4]; int v; };
struct A { char pad[0x170]; B* b; };
A* get(int);
int f(int x) { A* a = get(x); if (a) { B* b = a->b; if (b) return b->v; } return 0; }
