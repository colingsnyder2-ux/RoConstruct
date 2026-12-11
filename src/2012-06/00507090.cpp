// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
#include <new>
void addref(char* x);
struct T {
    char* p;
    T(const T& o) : p(o.p) { if (p) addref(p + 5); }
};
void f(T* dst, const T* src)
{
    void* q = dst;
    ::new(q) T(*src);
}

