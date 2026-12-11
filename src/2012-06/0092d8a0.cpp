// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct T12 { int a[3]; };
struct Out;
struct Z { int h(); };
struct K { Z* k(int a, T12* t); };
struct S { char pad[0x2c]; K k; void g(Out*, int); Out* f(Out* out, int a); };
Out* S::f(Out* out, int a) { T12 t; g(out, k.k(a, &t)->h()); return out; }

