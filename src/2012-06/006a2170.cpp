// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /D_SECURE_SCL=0
#include <string>
int g(void *, const char *, unsigned);
int f(void *a, const std::string &s)
{
    return g(a, s.c_str(), s.size());
}
