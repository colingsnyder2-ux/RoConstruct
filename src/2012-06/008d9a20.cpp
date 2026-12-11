// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /D_SECURE_SCL=0
#include <vector>
namespace FLog { extern unsigned char Asserts; }
namespace RBX {
void FastLog(unsigned char level, const char* message);
extern bool (*assertionHook)(const char* expr, const char* file, int line);
#define RBXASSERT(expr, text) \
    if (FLog::Asserts != 0 && !(expr)) { \
        if (assertionHook == 0 || !assertionHook(#expr, "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\include\\Reflection/Event.h", __LINE__)) \
            FastLog(FLog::Asserts, text); \
    }
enum NormalId { NORM_X };
namespace Reflection {
struct Storage { char data[0x40]; };
template<class T> const T& any_cast(const Storage& s);
class Value {
public:
    const void* type;
    Storage value;
    template<class T> T get() const { return any_cast<T>(value); }
};
struct DescribedBase { int d; };
template<class Sig> struct Signal;
template<class A1, class A2, class A3> struct Signal<void(A1, A2, A3)> {
    void operator()(A1 a1, A2 a2, A3 a3);
};
struct Pad { virtual ~Pad(); char pad[0x18]; };
template<class Class, class Sig> class EventDesc;
template<class Class, class A1, class A2, class A3> class EventDesc<Class, void(A1, A2, A3)> {
public:
    char pad[0x28];
    Signal<void(A1, A2, A3)> Class::*sig;
    virtual void fire(DescribedBase* instance, const std::vector<Value>& args) const
    {
#line 304
        RBXASSERT(args.size() == 3, "args.size() == 3 file: C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\include\\Reflection/Event.h line: 304");
        Class* c = static_cast<Class*>(instance);
        (c->*sig)(args[0].get<A1>(), args[1].get<A2>(), args[2].get<A3>());
    }
};
}
class ArcHandles : public Reflection::Pad, public Reflection::DescribedBase {
public:
    int more;
};
template class Reflection::EventDesc<ArcHandles, void(NormalId, float, float)>;
}