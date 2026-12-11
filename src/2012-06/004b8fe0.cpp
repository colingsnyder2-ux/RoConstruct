// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
__declspec(dllimport) int __stdcall i1(void*); __declspec(dllimport) int __stdcall i2(void*);
struct C { int p; void* h1; void* h2; int q; int v; int f(int a); }; int C::f(int a) { v = a; i1(h1); return i2(h2); }
