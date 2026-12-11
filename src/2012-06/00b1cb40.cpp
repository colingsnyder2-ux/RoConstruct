// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /MD
struct Base { char pad[0x3c]; Base(); ~Base(); };
struct Foo : Base { char *a,*b,*c,*d,*e,*f; ~Foo() { delete f; delete e; delete d; delete c; delete b; delete a; } };
static Foo g;

