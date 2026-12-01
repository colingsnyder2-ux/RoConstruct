// 0041c3e0: explicit instantiation of the class the body at 0041c3e0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "reflection/reflection.h"
#include "reflection/Metadata.h"

template class RBX::Reflection::BoundFuncDesc<class DHTMLWindow,void __cdecl(void),0>;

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

// INFERRED: boost::shared_ptr<T> ctor(T* p): sp_counted_base_impl<T*, checked_deleter<T>> with use=1, weak=1, ptr at +0xc.
extern "C" void* fn_006a0920(unsigned size); // operator new, cdecl (only 1 arg is actually used)

struct CountedBase {
    int use;
    int weak;
    void* ptr;
    virtual ~CountedBase() {}
    virtual void dispose() {}
    virtual void destroy() {}
};

struct SharedPtrHolder {
    CountedBase* pn;
};

extern "C" SharedPtrHolder* __fastcall fn_0041ae30(SharedPtrHolder* self, int unusedEdx, void* p)
{
    self->pn = 0;
    CountedBase* c = (CountedBase*)fn_006a0920(0x10);
    if (c) {
        c->use = 1;
        c->weak = 1;
        c->ptr = p;
    }
    self->pn = c;
    return self;
}

extern "C" char g_0080ee30[];   // INFERRED: unnamed global at 0x0080ee30 in the original

// Thiscall helper with 0 stack args, modelled as __fastcall with only the object pointer (ecx).
extern "C" void __fastcall fn_00497740(void* self);
// StringConverter<CoordinateFrame>::convertToValue analog: 1 pushed arg, caller pops.
extern "C" bool __cdecl fn_0060a2f0(const void* a1);
extern "C" void* __cdecl fn_006a0920(unsigned int a1);
// The caller pops all pushes ("add esp, 0xc" covers the 0x30 push plus these two), so this is cdecl.
extern "C" void __cdecl fn_00419010(void* a1, const void* a2);

// INFERRED: shared-pointer-like dword at stack offset 8 of the by-value argument block,
// destroyed by the callee (fn_00497740 on [esp+0x20]).
struct Local_0041c8f0_Shared {
    unsigned int object;
    ~Local_0041c8f0_Shared() { fn_00497740(this); }
};

// INFERRED: object layout from the stores at [esi], [esi+8].
struct Local_0041c8f0_Self {
    const void* manager;
    unsigned int reserved;
    void* storage;
};

// INFERRED: the 13 stack dwords form one contiguous by-value argument block;
// only the dword at offset 8 has a destructor.
extern "C" Local_0041c8f0_Self* __fastcall fn_0041c8f0(Local_0041c8f0_Self* self, int unusedEdx,
                                                     unsigned int a1, unsigned int a2,
                                                     Local_0041c8f0_Shared a3,
                                                     unsigned int a4, unsigned int a5,
                                                     unsigned int a6, unsigned int a7,
                                                     unsigned int a8, unsigned int a9,
                                                     unsigned int a10, unsigned int a11,
                                                     unsigned int a12, unsigned int a13)
{
    self->manager = 0;
    if (!fn_0060a2f0(&a1)) {
        void* p = fn_006a0920(48);
        fn_00419010(p, &a1);
        self->storage = p;
        self->manager = reinterpret_cast<const void*>(((int)&g_0080ee30));
    } else {
        self->manager = 0;
    }
    return self;
}

#include <new>

// INFERRED: the code is a boost::function-style copy. A vtable pointer sits at +0
// and its manager(in, out, op) is called with op 0 (clone) on the functor buffer at +8.
struct FnVTable {
    void (__cdecl *manager)(const void* in, void* out, int op);
};

struct FnBase {
    const FnVTable* vtable;
    int pad;
    char buffer[16];

    FnBase() : vtable(0) {}
    ~FnBase() {}  // INFERRED: nontrivial destructor, which explains the SEH frame in the original
    FnBase(const FnBase& o) : vtable(0)
    {
        if (o.vtable) {
            vtable = o.vtable;
            o.vtable->manager(&o.buffer[0], &buffer[0], 0);
        }
    }
};

// INFERRED: class with a vptr, one unknown field at +4, and the function holder at +8.
struct Fn42b010Obj {
    int unknown4;
    FnBase fn;

    explicit Fn42b010Obj(const FnBase* f) : fn(*f) {}
    virtual ~Fn42b010Obj() {}
};

extern "C" Fn42b010Obj* __fastcall fn_0042b010(Fn42b010Obj* self, int unusedEdx, const FnBase* f)
{
    return new (self) Fn42b010Obj(f);
}

// INFERRED: cdecl with 4 stack args; ecx at the call is leftover arg3, not a real this.
extern "C" int __fastcall fn_0046a010(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, float a6);

extern "C" int fn_0046a100(int a1, int a2, int a3, int a4)
{
    return fn_0046a010((void*)a3, 0, a1, a2, a3, a4, 6, 0.0f);
}

// INFERRED: no headers describe the objects involved, so the interfaces are
// declared as minimal COM-style vtables. The calls are made through the
// vtable slots seen in the disassembly.

namespace ATL {
    void __stdcall AtlThrowImpl(long hr);
}

// INFERRED: the two data addresses (0x81f038, 0x850114) look like GUIDs/IIDs.
struct FakeGuid { unsigned long d1; unsigned short d2, d3; unsigned char d4[8]; };
extern "C" const FakeGuid g_data_0081f038;
extern "C" const FakeGuid g_data_00850114;

// INFERRED: interface held at this+0x174, slot 3 is a QueryService-like call.
struct IFirst {
    virtual long __stdcall s0() = 0;
    virtual long __stdcall s1() = 0;
    virtual long __stdcall s2() = 0;
    virtual long __stdcall Query(const FakeGuid* id, void** out, int extra) = 0;
};

struct SetupBlock {
    unsigned long cb;
    unsigned long a;
    unsigned long b;
    unsigned long c;
    unsigned long flags;
};

// INFERRED: interface stored at this+0x17c; slot 11 takes an id, slot 6 takes (int, struct*).
struct ISecond {
    virtual long __stdcall s0() = 0;
    virtual long __stdcall s1() = 0;
    virtual long __stdcall s2() = 0;
    virtual long __stdcall s3() = 0;
    virtual long __stdcall s4() = 0;
    virtual long __stdcall s5() = 0;
    virtual long __stdcall Configure(int flag, SetupBlock* blk) = 0;
    virtual long __stdcall s7() = 0;
    virtual long __stdcall s8() = 0;
    virtual long __stdcall s9() = 0;
    virtual long __stdcall s10() = 0;
    virtual long __stdcall SetId(const FakeGuid* id) = 0;
};

extern "C" void __fastcall fn_004675e0(void* self, int unusedEdx)
{
    char* base = (char*)self;
    IFirst* first = *(IFirst**)(base + 0x174);
    ISecond** slot = (ISecond**)(base + 0x17c);

    long hr = first->Query(&g_data_0081f038, (void**)slot, 0);
    if (hr < 0)
        ATL::AtlThrowImpl(hr);

    hr = (*slot)->SetId(&g_data_00850114);
    if (hr < 0)
        ATL::AtlThrowImpl(hr);

    ISecond* second = *slot;
    SetupBlock blk;
    blk.cb = 0x14;
    blk.a = 0x10;
    blk.b = 0;
    blk.c = 0;
    blk.flags = 0x800;
    hr = second->Configure(1, &blk);
    if (hr < 0)
        ATL::AtlThrowImpl(hr);
}
