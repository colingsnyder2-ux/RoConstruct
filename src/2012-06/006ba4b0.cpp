// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct String { int pad; union { char buf[16]; char* ptr; }; unsigned size, cap; const char* c_str() const { return 16 <= cap ? ptr : buf; } };
__declspec(dllimport) int __stdcall imp(const char* s, int x); void __stdcall g(int h);
struct C { char p[0x20]; String s; void f(bool ok, int x); };
void C::f(bool ok, int x) { const char* cs = s.c_str(); if (!ok) g(imp(cs, x)); }
