// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) String { String(const String& o); ~String(); char d[28]; };
struct T3 { int a, b, c; };
struct Mem { void g(String s, T3 t); };
struct C { char pad[0x10]; Mem m; void f(String s, T3 t); };
void C::f(String s, T3 t) { m.g(s, t); }
