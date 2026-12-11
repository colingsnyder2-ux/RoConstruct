// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct T16 { int a[4]; };
struct B { T16* conv(T16* out); };
typedef void (__thiscall *Fn)(void*, int, T16*);
struct S { char pad[0x28]; void** i; void f(int a, B* b); };
 void S::f(int a, B* b) { T16 t; void** p = i; Fn* slot = (Fn*)(*(char**)p + 0xc); (*slot)(p, a, b->conv(&t)); }
