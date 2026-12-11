// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /MD
struct Base { ~Base(); char pad[0x38]; };
struct Foo : Base { char* a; char* b; char* c; ~Foo() { delete c; delete b; delete a; } };
static Foo g;

