// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) String { String(const String& o); ~String(); char d[28]; };
struct Mem { void g(String s, int a); };
struct C { char pad[0x10]; Mem m; void f(String s, int a); };
void C::f(String s, int a) { m.g(s, a); }
