// INFERRED: this is the copy constructor of a boost::signals
// list<connection_slot_pair>, written as a __thiscall with one stack argument.

struct SlotList {
    void** head;       // 0x00: allocator/proxy block, points back to the list
    int    pad[4];     // 0x04..0x13
    int*   node;       // 0x14: sentinel node from _Buynode
    int    size;       // 0x18
};

// INFERRED: func_006a0920 is called with a single argument (push 4), so it is
// declared with one parameter instead of the eight in the prompt.
extern "C" void* fn_006a0920(int size);
extern "C" int* __fastcall fn_00570d40(void* self, int unusedEdx); // _Buynode
extern "C" int __fastcall fn_00571230(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern "C" int __fastcall fn_0056ab70(void* self, int unusedEdx);

extern "C" SlotList* __fastcall fn_005715a0(SlotList* self, int unusedEdx, SlotList* other)
{
    void** p = (void**)fn_006a0920(4);
    if (p)
        *p = self;
    self->head = p;
    try {
        int* n = fn_00570d40(self, 0);
        void** h = self->head;
        self->node = n;
        self->size = 0;
        int edx = *n;
        int* on = other->node;
        int ebx = *on;
        void** oh = other->head;
        fn_00571230(self, 0, (int)h, edx, (int)oh, ebx, (int)oh, (int)on, (int)other);
    } catch (...) {
        fn_0056ab70(self, 0);
        throw;
    }
    return self;
}

// INFERRED: the disassembly pushes four stack args and the caller cleans up
// (add esp,0x10) without loading ecx for the call, so fn_005a09d0 is declared
// __cdecl here rather than the __fastcall form suggested in the task.
extern "C" int __cdecl fn_005a09d0(int a1, int a2, int a3, int a4);

// INFERRED: unknown global at 0x94b7c8 (probably a vtable); the target stores its address.
extern "C" char g_0094b7c8[];

// INFERRED: this target's own name is unknown, so it uses the fn_<address> convention.
extern "C" void __cdecl fn_005a1220(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_005a09d0(a, b, c, *(int*)&zero);
        return;
    }
    *(int*)b = (int)g_0094b7c8;
}

// INFERRED: the caller pushes four stack args and pops 0x10 afterwards, so the callee is plain cdecl.
extern "C" void __cdecl fn_005a0a30(int a1, int a2, int a3, int a4);

// INFERRED: unknown global at 0x94b840 (likely a vtable); its address is stored into *b.
extern "C" char g_0094b840[];

extern "C" void __cdecl fn_005a1260(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_005a0a30(a, b, c, *(int*)&zero);
        return;
    }
    *(int*)b = (int)g_0094b840;
}

// INFERRED: the supplied __fastcall declaration for fn_005a0a90 does not fit the
// disassembly. The caller pushes 4 stack arguments and pops them itself
// (add esp, 0x10) without setting ecx, so this is declared as plain __cdecl.
extern "C" int __cdecl fn_005a0a90(int a1, int a2, int a3, int a4);

// INFERRED: the value stored at [b] is a vtable-like data address in the original exe.
extern "C" int g_0094b8c8[];

extern "C" void __cdecl fn_005a12a0(int a, int b, int c)
{
    if (c != 3)
    {
        // The low byte is zeroed and the upper bytes of the stack slot are
        // reused from c, then passed as the 4th argument.
        char zero = 0;
        fn_005a0a90(a, b, c, *(int*)&zero);
        return;
    }
    *(void**)b = (void*)g_0094b8c8;
}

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
