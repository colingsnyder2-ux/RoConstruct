// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct R { int a, b, c, d; };
struct S { char pad[0x198]; R v; R get() const; };
R S::get() const { return v; }
