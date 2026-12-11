// from server: 78% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
namespace RBX {
    extern bool assertsEnabled;
    extern bool (*assertHook)(const char* expr, const char* file, int line);
    extern bool assertsFatal;
    void assertionFailed(bool fatal, const char* message);
}
#define FILE "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\Network\\Item.cpp"
#define RBXASSERT(expr, line) \
    if (RBX::assertsEnabled && !(expr)) { \
        if (!RBX::assertHook || !RBX::assertHook(#expr, FILE, line)) \
            RBX::assertionFailed(RBX::assertsFatal, #expr " file: " FILE " line: " #line); \
    }
struct S { int a, b, c; void* m; bool f(int v); };
bool S::f(int v) { void* inCode = m; RBXASSERT(inCode == 0, 52); m = (void*)v; return true; }

