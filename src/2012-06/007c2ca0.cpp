// from server: 92% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
extern bool gf; extern char gobj[];
struct B { void* get(); };
struct Z { char pad[0x84]; };
struct C : Z, virtual B { void* f(); };
void* C::f() { if (gf) return gobj; return B::get(); }
