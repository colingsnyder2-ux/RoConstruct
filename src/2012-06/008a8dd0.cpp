// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
extern char vt[];
void __cdecl del(void*);
struct V { char* first; char* last; char* end; ~V() { if (first) del(first); first = 0; last = 0; end = 0; } };
struct S { char pad[8]; V v; char* vp; void f(); };
void S::f() { vp = vt; v.~V(); }

