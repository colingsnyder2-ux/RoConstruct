// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <istream>
struct S { char pad[0x28]; std::istream* p; bool own; void f(); };
void S::f() { if (p) { if (own) { delete p; p = 0; } } }
