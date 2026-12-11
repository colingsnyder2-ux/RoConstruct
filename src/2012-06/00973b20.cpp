// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_SECURE_SCL=0
#include <string>
struct O { void g(); };
int h(const char *);
void f(O *o, std::string s)
{
    h(s.c_str());
    o->g();
}
