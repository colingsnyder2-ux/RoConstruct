//
// Vendor code: boost::signal1<void, shared_ptr<RBX::Instance>, ...>::connect
// (instantiated in rbxgs v8datamodel/FlagStand.cpp).
//
// The body is boost's own template implementation:
//
//   if (!in_slot.is_active())
//     return signals::connection();
//   return impl->connect_slot(in_slot.get_slot_function(), any(),
//                             in_slot.get_data(), at);
//
// The function is emitted by explicitly instantiating that member
// rather than re-implementing it by hand.

#include <functional>
#include <boost/shared_ptr.hpp>
#include <boost/function.hpp>
#include <boost/signal.hpp>

namespace RBX { class Instance; }

// INFERRED: the template arguments are recovered from the mangled name
// ?connect@?$signal1@XV?$shared_ptr@VInstance@RBX@@@boost@@U?$last_value@X@2@HU?$less@H@std@@V?$function@$$A6AXV?$shared_ptr@VInstance@RBX@@@boost@@@ZV?$allocator@X@std@@@2@@boost@@
// i.e. R = void, T1 = shared_ptr<Instance>, Combiner = last_value<void>,
//      Group = int, GroupCompare = std::less<int>,
//      SlotFunction = boost::function<void(shared_ptr<Instance>)>.
template boost::signals::connection
boost::signal1<
    void,
    boost::shared_ptr<RBX::Instance>,
    boost::last_value<void>,
    int,
    std::less<int>,
    boost::function<void(boost::shared_ptr<RBX::Instance>)>
>::connect(const slot_type& in_slot, boost::signals::connect_position at);

// INFERRED: no native headers shown; minimal local declarations below.
namespace RBX {
class Instance;
extern const char* const sInstance;
namespace Reflection {
class DescribedBase;
class ClassDescriptor {
public:
    ClassDescriptor(ClassDescriptor& base, const char* name);
    virtual ~ClassDescriptor(); // exe ??1ClassDescriptor@Reflection@RBX@@UAE@XZ is virtual; INFERRED: atexit dtor stub at 0x7fba80
    char data[1];       // INFERRED: real size unknown
};
template <class T, const char* const* Name, class B>
struct Described {
    static ClassDescriptor& classDescriptor();
};
} // namespace Reflection
} // namespace RBX

// INFERRED: 0x40ad80 is the parent Described<> classDescriptor (base class descriptor)
extern "C" RBX::Reflection::ClassDescriptor& fn_0040ad80();

namespace RBX {
namespace Reflection {
template <>
ClassDescriptor& Described<Instance, &sInstance, DescribedBase>::classDescriptor()
{
    static ClassDescriptor descriptor(fn_0040ad80(), "ServiceProvider");
    return descriptor;
}
} // namespace Reflection
} // namespace RBX

#include <string>

extern "C" int __fastcall fn_004490c0(void* self, int unusedEdx, float a1);
extern "C" int __fastcall fn_00449060(void* self, int unusedEdx, float a1);
extern "C" int __fastcall fn_00448fd0(void* self, int unusedEdx, float a1);
extern "C" int __fastcall fn_00448f40(void* self, int unusedEdx, float a1);

// INFERRED: globals at fixed addresses
extern const char* g_defaultString;   // 0x9317fc
extern const float g_floatConst;      // 0x8163a4

// INFERRED: interface object with virtual at slot 3 (+0xc)
struct IDispatcher {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(void* obj, const std::string& s);
};
extern IDispatcher* g_dispatcher;     // 0x96d52c

extern "C" void __fastcall fn_004492d0(void* self, int unusedEdx, bool force)
{
    if (!force) {
        const std::string& cur = *reinterpret_cast<std::string*>(reinterpret_cast<char*>(self) + 0x158);
        if (!(cur != g_defaultString))
            return;
    }

    fn_004490c0(self, 0, g_floatConst);
    fn_00449060(self, 0, g_floatConst);
    fn_004490c0(self, 0, g_floatConst);
    fn_00448fd0(self, 0, g_floatConst);
    fn_00448f40(self, 0, g_floatConst);
    fn_00448fd0(self, 0, g_floatConst);

    std::string s(g_defaultString);
    void* sub = self ? reinterpret_cast<char*>(self) + 0x14 : 0;
    g_dispatcher->slot3(sub, s);
}

#include <stdlib.h>

// INFERRED: this is boost::shared_ptr<Script>::create-style code (Creatable<Instance>::create<Script>(arg)).
// It returns its hidden result pointer in eax.
extern "C" int __fastcall fn_0045f340(void* self, int unusedEdx, int a1);
// INFERRED: shared_ptr<Script>(Script*, Creatable<Instance>::Deleter) ctor; the Deleter is passed as one dword.
extern "C" void* __fastcall fn_0045c0f0(void* self, int unusedEdx, void* p, int deleter);

extern "C" void* fn_0045f730(void* result, int arg)
{
    // INFERRED: Deleter holds a bool flag, initially false
    int deleter = 0;
    void* mem = malloc(0x178);
    void* obj = 0;
    if (mem)
    {
        fn_0045f340(mem, 0, arg);
        obj = mem;
    }
    fn_0045c0f0(result, 0, obj, deleter);
    return result;
}

// INFERRED: Script ctor (0x5c9f70) is thiscall with one stack arg; shared_ptr<Script,Deleter> ctor (0x5c92e0) is thiscall (ptr, deleter).
extern "C" void __fastcall fn_005c9f70(void* self, int unusedEdx, void* arg);
extern "C" void __fastcall fn_005c92e0(void* self, int unusedEdx, void* ptr, int deleter);

// INFERRED: sret-style factory returning boost::shared_ptr<RBX::Script> via hidden first arg
extern "C" void* fn_005ca1c0(void* ret, void* arg)
{
    int deleter = 0;
    void* p = malloc(0x160);
    if (p)
        fn_005c9f70(p, 0, arg);
    fn_005c92e0(ret, 0, p, deleter);
    return ret;
}

#include <new>

// INFERRED: the layout below is reconstructed from the disassembly only.
// The source object starts with a pointer to a manager whose first dword is a
// cdecl function pointer. The clone op is guessed to be 0.
struct FnManager {
    void (__cdecl *manage)(void* in, void* out, int op);
};

struct FnSource {
    FnManager* mgr;   // +0
    int pad;          // +4
    char buf[1];      // +8 (inline functor storage)
};

// INFERRED: a boost::function-like copy constructor with a vtable at +0.
struct FnHolder {
    virtual ~FnHolder() {}
    int unused;          // +4 (left uninitialised)
    FnManager* mgr;      // +8
    int pad;             // +0xc
    char buf[16];        // +0x10

    explicit FnHolder(FnSource* src) {
        mgr = 0;
        if (src->mgr != 0) {
            mgr = src->mgr;
            src->mgr->manage(src->buf, buf, 0);
        }
    }
};

extern "C" FnHolder* __fastcall fn_004b1940(FnHolder* self, int unusedEdx, FnSource* src)
{
    return new (self) FnHolder(src);
}

#include <vector>

namespace RBX {
class Instance;
class Name;
}

// INFERRED: 0x4b3380 is the cached lookup of the Decal service in ServiceProvider
// (index from doGetClassIndex, slot filled via findServiceByClassName(Name::sDecal)).
extern "C" int fn_004ab470();                      // doGetClassIndex<Decal>
extern "C" const RBX::Name& fn_004ab0f0();         // Name::doDeclare<sDecal>
extern "C" void __fastcall fn_00572a90(void* self, int unusedEdx,
                                       boost::shared_ptr<RBX::Instance>* out,
                                       const RBX::Name& className); // findServiceByClassName

struct ServiceProviderLike {
    char pad[0x190];
    std::vector<boost::shared_ptr<RBX::Instance> > services; // INFERRED: at +0x190
};

extern "C" RBX::Instance* __fastcall fn_004b3380(ServiceProviderLike* self, int unusedEdx)
{
    unsigned index = (unsigned)fn_004ab470();
    if (index + 1 > self->services.size())
        self->services.resize(index + 1);
    else if (self->services[index])
        return self->services[index].get();

    boost::shared_ptr<RBX::Instance> found;
    fn_00572a90(self, 0, &found, fn_004ab0f0());
    RBX::Instance* raw = found.get();
    if (!raw)
        return 0;
    self->services[index] = found;
    return raw;
}
