// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD /Ob0
namespace RBX {
    extern bool assertsEnabled;
    extern bool assertsFatal;
    extern bool (*assertHook)(const char* expr, const char* file, int line);
    void assertionFailed(bool fatal, const char* message);
}
#define F "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\V8World\\Mechanism.cpp"
#define RBXASSERT(expr) \
    if (RBX::assertsEnabled && !(expr)) { \
        if (!RBX::assertHook || !RBX::assertHook(#expr, F, 37)) \
            RBX::assertionFailed(RBX::assertsFatal, #expr " file: " F " line: 37"); \
    }
struct P { char pad[0x18]; int n; };
bool isMovingAssemblyRoot(P* a);
bool f(P* a) { RBXASSERT(isMovingAssemblyRoot(a)); return a->n > 0; }
