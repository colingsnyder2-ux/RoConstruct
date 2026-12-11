// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
namespace RBX {
    extern bool assertsEnabled;
    extern bool assertsFatal;
    extern bool (*assertHook)(const char* expr, const char* file, int line);
    void assertionFailed(bool fatal, const char* message);
}
#define RBXASSERT_F(expr, F, L, LS) \
    if (RBX::assertsEnabled && !(expr)) { \
        if (!RBX::assertHook || !RBX::assertHook(#expr, F, L)) \
            RBX::assertionFailed(RBX::assertsFatal, #expr " file: " F " line: " LS); \
    }
struct J { int type(); };
int J::type() { RBXASSERT_F(0, "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\include\\V8World/RigidJoint.h", 13, "13"); return 13; }

