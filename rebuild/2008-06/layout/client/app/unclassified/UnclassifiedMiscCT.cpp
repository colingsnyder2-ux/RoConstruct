// INFERRED: fn_006a0920 is an allocator (operator new style); only the size is pushed.
extern "C" void* fn_006a0920(int size);
extern "C" void* __fastcall fn_004d7a10(void* self, int unusedEdx, int a1);

// INFERRED: the code does `new T(this + 8)`, where T is a 0x28-byte object, and returns null if allocation fails.
extern "C" void* __fastcall fn_004d7a80(char* self, int unusedEdx)
{
    void* mem = fn_006a0920(0x28);
    if (mem)
    {
        return fn_004d7a10(mem, 0, (int)(self + 8));
    }
    return 0;
}

#include <intrin.h>

// INFERRED: slot list layout from disassembly: {begin@+0, end@+0xc/+0x10 of data_t}; vector of 8-byte shared_ptr-like entries.
struct SpCount { void** vtbl; long use; long weak; };
struct SlotEntry { void* px; SpCount* pn; };
struct SlotData { SlotEntry* begin; int pad[2]; SlotEntry* cur; SlotEntry* end; };

extern "C" int __fastcall fn_004d7c00(void* self, int unusedEdx, int a1, int a2);
extern "C" void __fastcall fn_004e6300(void* self, int unusedEdx, int arg);
extern "C" void fn_004915b0(void* slot, SlotData** out);

extern "C" int __fastcall fn_004d7c00(void* self, int unusedEdx, int a1, int a2)
{
    // INFERRED: signal member at +0x108; null means no slots connected
    char* sig = (char*)self + 0x108;
    if (*(int*)sig != 0) {
        SlotData* d;
        fn_004915b0(sig, &d);
        for (SlotEntry* it = d->cur; it != d->end; ++it) {
            SlotEntry tmp = *it;
            if (tmp.pn)
                _InterlockedIncrement(&tmp.pn->use);
            fn_004e6300(&tmp, 0, a1);
            fn_004d7c00(it->px, 0, a1, a2);
        }
    }
    return 0;
}

struct SlotResult {
    int a0;
    int a4;
    int a8;
    char ac;
};

extern "C" void* __stdcall fn_005875e0(void* desc);
extern "C" int __fastcall fn_004d81c0(void* self, int unusedEdx, SlotResult* out, int* a2, int a3, int a4);

// INFERRED: arg1 is a hidden return struct, arg2 a signal desc pointer; ecx is unused.
extern "C" SlotResult* __fastcall fn_004d8390(void* self, int unusedEdx, SlotResult* out, void* desc, int a3, int a4)
{
    if (desc) {
        void* sig = fn_005875e0(desc);
        fn_004d81c0((char*)sig + 0x10, 0, out, &a4, a3, 0);
        return out;
    }
    out->a4 = 0;
    out->a8 = 0;
    out->ac = 0;
    return out;
}

//
// Vendor code: boost::signal1<void, boost::shared_ptr<RBX::Instance> >::connect(
//     const slot_type& in_slot, signals::connect_position at)
// Instantiated in rbxgs v8datamodel/FlagStand.cpp.
//
// Boost 1.34 signal_template.hpp body:
//   if (!in_slot.is_active()) {
//     return signals::connection();
//   }
//   return impl->connect_slot(in_slot.get_slot_function(), any(),
//                             in_slot.get_data(), at);
//
// connect_slot is reached through the out-of-line callee 0x56a900, and the
// get_data call goes to 0x4915b0. The boost::any construction from the
// boost::function goes to 0x556060. All three come from the boost headers
// via the template body, so no fn_ externs are needed here.

#include <boost/shared_ptr.hpp>
#include <boost/signal.hpp>
#include <boost/function.hpp>
#include <functional>

namespace RBX { class Instance; }

// INFERRED: the target is the explicit instantiation of the vendor template member.
// The template parameters come from the mangled name:
// signal1<void, shared_ptr<Instance>, last_value<void>, int, std::less<int>,
//         function<void (shared_ptr<Instance>)> >.
template boost::signals::connection
boost::signal1<
    void,
    boost::shared_ptr<RBX::Instance>,
    boost::last_value<void>,
    int,
    std::less<int>,
    boost::function<void (boost::shared_ptr<RBX::Instance>)>
>::connect(const slot_type& in_slot, boost::signals::connect_position at);

// 00443210 ?lookup@Reflection@Metadata@RBX@@QBEPAVClass@213@ABVClassDescriptor@13@_N@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "reflection/Metadata.h"

RBX::Reflection::Metadata::Class * RBX::Metadata::Reflection::lookup(RBX::Reflection::ClassDescriptor const & a, bool b) const
{
    if (classes)
        return classes->lookup(a, b);
    return 0;
}
