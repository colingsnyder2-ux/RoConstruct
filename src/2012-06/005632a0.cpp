// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
#include <new>
struct P { std::string s; int x; P(const std::string& s_, int x_) : s(s_), x(x_) {} };
void construct(void* p, const P& v)
{
    new (p) P(v.s, v.x);
}