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
struct Reg { bool isValue(int); };
struct P { char pad[0x20]; Reg* reg; void add(int, int); };
int typeId();
struct LuaArguments {
    P* p; int q;
    template<class V> bool isValueType() { return p->reg->isValue(typeId()); }
    template<class V> int push(int arg);
};
template<class V> int LuaArguments::push(int arg)
{ volatile int z = 0;
    RBXASSERT_F(isValueType<V>(), "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\include\\reflection/property.h", 255, "255");
    p->add(arg, q);
    return arg;
}
struct W {};
template int LuaArguments::push<W>(int);
