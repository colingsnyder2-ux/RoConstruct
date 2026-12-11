// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct R { char pad[0x148]; int k; };
struct Sub { virtual void v0(); virtual R* v1(); };
struct O { char pad[0x150]; Sub sub; };
struct S { int a, b, c; O* owner; };
struct S2 { char pad[0xc]; O* o; bool f(); };
bool S2::f() { return o->sub.v1()->k == 2; }
