// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <new>
extern char data1[];
void fn1(); void fn2();
struct VT { const void* a; void (*f2)(); void (*f1)(); VT() { a = data1; f1 = fn1; f2 = fn2; } ~VT(); };
struct C {
    const VT* vt; int v;
    C(const int* p);
};
C::C(const int* p)
{
    vt = 0;
    new (&v) int(*p);
    static VT s;
    vt = &s;
}
