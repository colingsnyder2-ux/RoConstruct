// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <new>
struct String { __declspec(dllimport) String(const String&); __declspec(dllimport) ~String(); char d[28]; };
struct V4 { int a, b, c, d; };
struct T { String s; V4 v; T(const T& o) : s(o.s) { v = o.v; } };
void __cdecl f(T* p, const T& v) { void* w = p; new (w) T(v); }
