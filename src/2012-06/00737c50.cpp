// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct V2 { float x, y; };
struct A { V2 *get(V2 *); };
struct T { };
typedef void (__thiscall *Fn)(T *, void *, V2 *);
struct S { char pad[0x28]; T *p; void f(void *o, A *a); };
void S::f(void *o, A *a){ T *q = p; Fn *tbl = (Fn *)(*(char **)q + 0xc); V2 t; V2 *r = a->get(&t); (*tbl)(q, o, r); }
