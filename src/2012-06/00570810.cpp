// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <new>
struct V4 { int a, b, c, d; };
void __cdecl f(const V4* s, V4* p) { new (p) V4(*s); }
