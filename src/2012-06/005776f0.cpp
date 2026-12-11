// from server: 75% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct M { M(); ~M(); void init(int); char pad[8]; };
struct C { virtual void f(); bool b; int a; int x; M m; C(int a_, bool b_); };
C::C(int a_, bool b_) : b(b_), a(a_) { m.init(0); }
