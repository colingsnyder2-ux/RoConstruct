// INFERRED: PropDescriptor constructor (12-byte MFPs, auto_ptr<GetSet> return from getset);
// no real header is included to avoid inlining TypedPropertyDescriptor<T> ctor.
void __cdecl operator delete(void*) throw();
extern "C" char g_0083d654[];
extern "C" void* __cdecl fn_005c0860(void);

struct Local_005da7e0_Mfp {
    int a, b, c;
};

struct Local_005da7e0_Ref {
    int* _Ref;
    explicit Local_005da7e0_Ref(int* p) : _Ref(p) {}
};

struct Local_005da7e0_AutoPtr {
    int* _Myptr;
    explicit Local_005da7e0_AutoPtr(int* p = 0) throw() : _Myptr(p) {}
    Local_005da7e0_AutoPtr(Local_005da7e0_AutoPtr& r) throw() : _Myptr(r._Myptr) { r._Myptr = 0; }
    Local_005da7e0_AutoPtr(Local_005da7e0_Ref r) throw() : _Myptr(r._Ref) {}
    operator Local_005da7e0_Ref() throw() {
        int* p = _Myptr;
        _Myptr = 0;
        return Local_005da7e0_Ref(p);
    }
    ~Local_005da7e0_AutoPtr() {
        if (_Myptr != 0)
            delete _Myptr;
    }
};

// INFERRED: non-POD return prevents extern "C" in MSVC (C2526); C++ __cdecl matches hidden-ret ABI.
Local_005da7e0_AutoPtr __cdecl fn_005d8230(Local_005da7e0_Mfp getter, Local_005da7e0_Mfp setter);

struct Local_005da7e0_Base {
    void init(void* cd, const char* name, const char* category,
        Local_005da7e0_AutoPtr gs, int flags);
};

extern "C" void* __fastcall fn_005da7e0(
    Local_005da7e0_Base* self, int unusedEdx,
    const char* name, const char* category,
    Local_005da7e0_Mfp getter, Local_005da7e0_Mfp setter,
    int flags)
{
    self->init(fn_005c0860(), name, category, fn_005d8230(getter, setter), flags);
    *(void**)self = g_0083d654;
    return self;
}

// 005dbc70: boost::function1<void,bool,std::allocator<void> > constructor from
// SignalDescImpl<1,void(bool)>::GenericSlotAdapter (signal path, allocator<void>). Evidence: it stores the stored
// vtable 0083d7c4 = {manager 005da1e0 (functor_manager<GenericSlotAdapter<1,void(bool)>, allocator<void> >, typeid
// 00953e08 .?AVGenericSlotAdapter@?$SignalDescImpl@$00$$A6AX_N@Z), invoker 005dab40 -> adapter call 005da420 (one bool
// Value)}. Chain: connectGeneric 005dc920 (slot 1 of the SignalDesc<Humanoid/Lighting/BoolValue, void(bool)> vtables
// 0083d7a0 / 0083ddf0 / 00848b44) -> slot ctor 005dbdb0 -> function ctor 005dbd00 -> 005dbc70. The registry names of
// 005dc920 / 005dbdb0 / 005dbd00 spell SignalDescImpl<2,void(float,float)> (wrong; RTTI above says void(bool)).
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"

typedef RBX::Reflection::SignalDescImpl<1,void (bool)>::GenericSlotAdapter F;
template boost::slot<boost::function<void (bool), std::allocator<void> > >::slot(const F&);      // 005dbdb0 -> 005dbd00 -> 005dbc70
