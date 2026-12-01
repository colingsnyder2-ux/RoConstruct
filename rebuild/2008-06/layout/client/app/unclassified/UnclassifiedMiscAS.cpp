struct Flag
{
    bool value;
};

// INFERRED: unknown global whose address is stored into *destination (vtable/type-info like object).
extern "C" char g_0094b940[];

// INFERRED: the call site pushes four stack args and the caller cleans up
// (add esp, 0x10 with no ecx setup), so this is declared __cdecl even though
// the suggested declaration says __thiscall/__fastcall.
extern "C" int __cdecl fn_005a0af0(const void* source, void* destination, int operation, Flag flag);

// INFERRED: the target is a functor-manager style routine (source, destination, operation).
extern "C" void __cdecl fn_005a12e0(const void* source, void* destination, int operation)
{
    if (operation != 3)
    {
        Flag flag = { false };
        fn_005a0af0(source, destination, operation, flag);
    }
    else
    {
        *static_cast<const void**>(destination) = g_0094b940;
    }
}

// INFERRED: the disassembly pushes four stack args and the caller pops them
// (add esp,0x10), with no ecx setup, so the callee is declared cdecl here,
// as in the verified analog, rather than as the fastcall helper form.
extern "C" void __cdecl fn_005a0400(int a1, int a2, int a3, int a4);

// INFERRED: the value stored at 0x94ba80 is the address of an unknown global
// (probably a vtable), so it is declared as an extern symbol.
extern "C" char g_0094ba80[];

extern "C" void __cdecl fn_005a1380(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_005a0400(a, b, c, *(int*)&zero);
        return;
    }
    *(int*)b = (int)g_0094ba80;
}

// INFERRED: fn_006a0920 is operator new(size_t); the disassembly pushes only the size.
// INFERRED: fn_0062a360 is the out-of-line holder(const ValueType&) constructor (thiscall).
// The constructor is declared as a real thiscall member and aliased to fn_0062a360 at link
// time so no edx dummy load is emitted (original only sets ecx).
#include <new>

extern "C" void* fn_006a0920(unsigned size);
extern "C" int __fastcall fn_0062a360(void* self, int unusedEdx, int a1);

struct FuncHolder
{
    // INFERRED: opaque layout; vptr at 0, boost::function (0x20 bytes) at 8, total 0x28
    char raw[0x28];

    static void* operator new(unsigned size) { return fn_006a0920(size); }
    static void operator delete(void* p) { ::operator delete(p); }

    FuncHolder(const void* value); // INFERRED: == fn_0062a360 (thiscall, 1 stack arg)
};

#pragma comment(linker, "/alternatename:??0FuncHolder@@QAE@PBX@Z=@fn_0062a360@12")

extern "C" FuncHolder* __fastcall fn_0062a3d0(FuncHolder* self, int unusedEdx)
{
    return new FuncHolder(self->raw + 8);
}

#include "boost/shared_ptr.hpp"
#include "boost/function.hpp"
#include "boost/signals.hpp"
#include <functional>

namespace RBX { class Instance; }

// Vendor code: boost::signal1<...>::connect(const slot_type&, connect_position)
// as instantiated in rbxgs v8datamodel/FlagStand.cpp. The body comes from the
// boost signals template (signal_template.hpp):
//
//   if (!in_slot.is_active())
//     return signals::connection();
//   any slot = in_slot.get_slot_function();
//   return impl->connect_slot(slot, stored_group(), in_slot.get_data(), at);
//
// INFERRED: emitting the exact template instantiation reproduces the vendor
// code (same statements and the same inlining).
template boost::signals::connection
boost::signal1<
    void,
    boost::shared_ptr<RBX::Instance>,
    boost::last_value<void>,
    int,
    std::less<int>,
    boost::function<void (boost::shared_ptr<RBX::Instance>)>
>::connect(
    const boost::slot< boost::function<void (boost::shared_ptr<RBX::Instance>)> >& in_slot,
    boost::signals::connect_position at);

// INFERRED: no headers were provided, so the types are declared locally.
// INFERRED: the destructor is declared out-of-line so the compiler registers it via atexit.

namespace boost { template<class T> class shared_ptr; }

namespace RBX {
class Instance;
namespace Reflection {
template<class C, class Sig>
class SignalDesc {
public:
    SignalDesc(const char* name, const char* arg);
    ~SignalDesc();
};
}

class Instance {
public:
    static Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> event_childAdded;
};

Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> Instance::event_childAdded("ChildAdded", "child");
}

#include <stdlib.h>

// INFERRED: stand-in for SignalDesc<RunService, void(float)> constructor (thiscall, 2 args)
struct DescDummy {
    void ctor(const char* name, const char* argName);
};

// INFERRED: global object at 0x973ca0
extern DescDummy g_00973ca0;

extern "C" void fn_007fcac0();

extern "C" void fn_007f2b70()
{
    g_00973ca0.ctor("DescendantRemoving", "descendant");
    atexit((int (__cdecl*)(void))0 == 0 ? (void(__cdecl*)(void))fn_007fcac0 : 0);
}
