// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
namespace RBX {
    extern bool assertsEnabled;
    extern bool (*assertHook)(const char* expr, const char* file, int line);
    void assertionFailed(bool fatal, const char* message);
}
#define RBXASSERT(expr) \
    if (RBX::assertsEnabled && !(expr)) { \
        if (!RBX::assertHook || !RBX::assertHook(#expr, "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\Network\\Item.cpp", 61)) \
            RBX::assertionFailed(RBX::assertsEnabled, #expr " file: C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\Network\\Item.cpp line: 61"); \
    }
struct Item {
    char pad[0xc];
    int inCode;
    bool f(int i);
};
bool Item::f(int i)
{
    RBXASSERT(inCode == i);
    inCode = 0;
    return true;
}
