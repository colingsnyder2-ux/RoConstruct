// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct String;
extern void (__thiscall *destroyString)(String*);
extern void (__thiscall *copyString)(String*, const String*);
struct String { int pad; union { char buf[16]; char* ptr; }; unsigned size, cap; String(const String& o) { copyString(this, &o); } ~String() { destroyString(this); } };
struct P { String s; int n; P(const String& s_, int n_) : s(s_), n(n_) {} };
struct C { void g(P p); C* f(String s, int n, int u); };
C* C::f(String s, int n, int u) { g(P(s, n)); return this; }
