// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
#include <exception>
bool check(void* o, int n);
struct P {
    void** get();
    void g(int a);
    void f(int a);
};
void P::f(int a)
{
    if (!check(*get(), 4))
        throw std::exception();
    g(a);
}
