// from server: 81% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct S { char d[24]; S(const S&); ~S(); };
struct C { void init(int a, S s, int b); C* f(int a, S s, int b); };
C* C::f(int a, S s, int b) { init(a, s, b); return this; }
