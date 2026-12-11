// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Obj { Obj(int a); char d[0x30]; };
struct H { Obj* p; int n; H(int a); };
H::H(int a) { n = 0; p = new Obj(a); }

