// 0042b950: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('ctor', 'functionN', 'void')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"

typedef boost::_bi::bind_t<void,boost::_mfi::mf0<void,CLuaHtmlView::Binder>,boost::_bi::list1<boost::_bi::value<boost::shared_ptr<CLuaHtmlView::Binder> > > > F;
// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF), see fix_c2770.py
#pragma auto_inline(off)
#pragma inline_depth(0)
void c2770_FunctorInst_0042b950_1(F g) { boost::function0<void, std::allocator<boost::function_base> > f(g); }
#pragma inline_depth()
#pragma auto_inline(on)

#include <new>

extern "C" int __fastcall fn_0041a820(void* self, int unusedEdx, int a1);

// INFERRED: holder<boost::function<void(shared_ptr<Instance>)>> is 0x28 bytes:
// vtable at +0, 'held' (the boost::function) at +8. Its copy constructor is fn_0041a820,
// a real __thiscall constructor that returns 'this'. It is declared but not defined here,
// so the compiler emits a thiscall (no edx setup) and uses the returned this in eax.
struct HolderFn {
    char data[0x28];
    HolderFn(const void* value);
};

// Alias the member-constructor symbol to the fixed-convention fn_ name.
#pragma comment(linker, "/alternatename:??0HolderFn@@QAE@PBX@Z=@fn_0041a820@12")

// INFERRED: the allocator call at 0x6a0920 is operator new(size_t).
// virtual placeholder* clone() const { return new holder(held); }
extern "C" void* __fastcall fn_0041a890(void* self, int unusedEdx)
{
    return new HolderFn((const char*)self + 8);
}

// 0041c3e0: explicit instantiation of the class the body at 0041c3e0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "reflection/reflection.h"
#include "reflection/Metadata.h"

template class RBX::Reflection::BoundFuncDesc<class DHTMLWindow,void __cdecl(void),0>;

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

// INFERRED: this is a boost::signals connect() wrapper that forwards to
// signal_base_impl::connect_slot(slot_any, name_any, shared_ptr<data_t>, at).
// Boost types are modelled as opaque structs because no headers were available.

struct SigConnection {          // returned through the hidden pointer (arg1)
    int pad0;
    int body;
    int count;
    char controlling;
};

struct SlotData {
    char pad[8];
    int  func;                  // +8: function being wrapped
};

struct SlotBase {               // boost::signals::detail::slot_base
    struct Data { char pad[0x1c]; } *dummy;
};

struct SlotObj {
    char* data;                 // shared_ptr<data_t>::px, checked at +0x1c
};

struct SpCountBase {
    virtual void dispose() = 0;
    virtual void destroy() = 0;
};

struct SharedPtrInt {
    int*         px;
    SpCountBase* pn;
};

struct AnyHolder {
    struct Placeholder { virtual ~Placeholder() {} } *content;
};

struct SignalImpl;

struct SignalOwner {
    SignalImpl* impl;
};

extern "C" void* __cdecl fn_006a0920(unsigned size);
extern "C" void  __fastcall fn_0042a800(void* sharedCount, int unusedEdx, int* p);
extern "C" void  __cdecl fn_0047d410(void* sp, void* a, void* b);
extern "C" void  __fastcall fn_0042b220(void* anyOut, int unusedEdx, void* func);
extern "C" void  __fastcall fn_004915b0(void* slot, int unusedEdx, void* retSharedPtr);
extern "C" void  __fastcall fn_0056a900(SignalImpl* self, int unusedEdx,
                                        SigConnection* result, void* slotAny,
                                        void* nameAny, void* dataPtr0, void* dataPtr1,
                                        int at);

extern "C" SigConnection* __fastcall fn_0042b400(SignalOwner* self, int unusedEdx,
                                                 SigConnection* result, int* group,
                                                 SlotObj* slot, int at)
{
    char* d = slot->data;
    if (d == 0 || *(int*)(d + 8) == 0) {
        result->body = 0;
        result->count = 0;
        result->controlling = 0;
        return result;
    }

    int* raw = (int*)fn_006a0920(4);
    if (raw) {
        *raw = *group;
    }

    SharedPtrInt nameSp;
    nameSp.px = raw;
    fn_0042a800(&nameSp.pn, 0, raw);
    fn_0047d410(&nameSp, raw, raw);

    AnyHolder slotAny;
    fn_0042b220(&slotAny, 0, (char*)slot + 8);

    struct { void* px; void* pn; } data;
    fn_004915b0(slot, 0, &data);

    fn_0056a900(self->impl, 0, result, &slotAny, &nameSp, data.px, data.pn, at);

    if (slotAny.content) {
        delete slotAny.content;
    }

    if (nameSp.pn) {
        nameSp.pn->dispose();
        nameSp.pn->destroy();
    }
    return result;
}

struct Flag
{
    bool value;
};

// INFERRED: unknown global whose address is stored into *destination (vtable/type-info like object).
extern "C" char g_0092e9b8[];

// INFERRED: the call site pushes four stack args and the caller cleans up
// (add esp, 0x10 with no ecx setup), so this is declared __cdecl even though
// the suggested declaration says __thiscall/__fastcall.
extern "C" int __cdecl fn_0042b550(const void* source, void* destination, int operation, Flag flag);

// INFERRED: the target is a functor-manager style routine (source, destination, operation).
extern "C" void __cdecl fn_0042b870(const void* source, void* destination, int operation)
{
    if (operation != 3)
    {
        Flag flag = { false };
        fn_0042b550(source, destination, operation, flag);
    }
    else
    {
        *static_cast<const void**>(destination) = g_0092e9b8;
    }
}
