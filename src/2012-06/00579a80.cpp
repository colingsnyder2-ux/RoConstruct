// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct B { void set(int*); };
struct O { int a; B b; };
void g(int, int*);
int h();
void f(O* o, int x) { int v = 0xc2; g(x, &v); o->a = h(); o->b.set(&v); }

