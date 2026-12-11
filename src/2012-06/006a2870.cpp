// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MT
#include <intrin.h>
#pragma intrinsic(_InterlockedDecrement)
namespace RBX {
    extern bool assertsEnabled;
    extern bool (*assertHook)(const char* expr, const char* file, int line);
    void assertionFailed(bool fatal, const char* message);
}
#define RBXASSERT(expr) \
    if (RBX::assertsEnabled && !(expr)) { \
        if (!RBX::assertHook || !RBX::assertHook(#expr, "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\Base\\include\\rbx/intrusive_ptr_target.h", 163)) \
            RBX::assertionFailed(RBX::assertsEnabled, #expr " file: C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\Base\\include\\rbx/intrusive_ptr_target.h line: 163"); \
    }
struct Base0 { virtual void a(); virtual ~Base0(); };
struct Counted { long refs; };
struct D : Base0, Counted { };
void release(Counted* p)
{
    RBXASSERT(p->refs > 0);
    if (_InterlockedDecrement((volatile long*)&p->refs) == 0)
        delete static_cast<D*>(p);
}
