// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <new>
struct String { __declspec(dllimport) String(const String&); __declspec(dllimport) ~String(); char d[28]; };
void __cdecl f(const String& v, String* p) { void* w = p; new (w) String(v); }
