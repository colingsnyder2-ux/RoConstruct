// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct E { ~E(); char d[0x10]; };
struct V { E* p; int a, b; unsigned n; void f(); };
void V::f() { if (n > 0 && p) delete[] p; }
