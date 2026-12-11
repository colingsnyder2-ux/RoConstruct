// from server: 97% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct C24 { C24(const C24&); ~C24(); char d[24]; };
 struct S { int a; C24 c; S(int a_, C24 c_); };
S::S(int a_, C24 c_) : c(c_), a(a_) {}

