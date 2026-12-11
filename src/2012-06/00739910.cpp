// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct T { void fn(int a); }; struct C { char pad[0x88]; T* t; char p[5]; bool b; void f(int a); }; void C::f(int a) { if (b) t->fn(a); }
