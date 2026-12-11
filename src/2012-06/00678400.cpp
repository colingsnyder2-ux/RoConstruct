// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
struct Temp { int a, b, c; std::string s1; int d, e; std::string s2; Temp(); };
int f() { return Temp().b; }
