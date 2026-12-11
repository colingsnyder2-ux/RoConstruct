// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
namespace RBX {
    extern bool assertsEnabled;
    extern bool (*assertHook)(const char* expr, const char* file, int line);
    extern bool assertsFatal;
    void assertionFailed(bool fatal, const char* message);
}
#define FILE "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\Base\\include\\rbx/atomic.h"
#define RBXASSERT(expr, line) \
    if (RBX::assertsEnabled && !(expr)) { \
        if (!RBX::assertHook || !RBX::assertHook(#expr, FILE, line)) \
            RBX::assertionFailed(RBX::assertsFatal, #expr " file: " FILE " line: " #line); \
    }
struct atom { volatile long v; atom() { RBXASSERT((((long)(&(this->v))) & 0x3) == 0, 81); } };
static atom g;

