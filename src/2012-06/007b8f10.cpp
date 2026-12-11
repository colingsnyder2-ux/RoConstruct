// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
namespace RBX {
    extern bool assertsEnabled;
    extern bool (*assertHook)(const char* expr, const char* file, int line);
    extern bool assertsFatal;
    void assertionFailed(bool fatal, const char* message);
}

#define NULL 0
#define FILE "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\include\\V8World/IPipelined.h"
#define RBXASSERT(expr, line) \
    if (RBX::assertsEnabled && !(expr)) { \
        if (!RBX::assertHook || !RBX::assertHook(#expr, FILE, line)) \
            RBX::assertionFailed(RBX::assertsFatal, #expr " file: " FILE " line: " #line); \
    }
struct G { int pad; void* currentStage; void f(); };
void G::f() { RBXASSERT(currentStage == NULL, 25); currentStage = (void*)3; }

