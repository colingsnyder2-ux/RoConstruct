// 00443210 ?lookup@Reflection@Metadata@RBX@@QBEPAVClass@213@ABVClassDescriptor@13@_N@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "reflection/Metadata.h"

RBX::Reflection::Metadata::Class * RBX::Metadata::Reflection::lookup(RBX::Reflection::ClassDescriptor const & a, bool b) const
{
    if (classes)
        return classes->lookup(a, b);
    return 0;
}

// INFERRED: no class headers were available. Everything below is reconstructed from the disassembly alone.
// INFERRED: argument types, the fn_00636a10 signature and the base constructor arguments are guesses.
// INFERRED: the original has an auto_ptr temporary with unwind (SEH) state, which is not reproduced.
#include <new>

struct PropImpl {
    void* vtbl;     // vtable g_008482f8
    void* owner;    // +4
    int   a;        // +8
    int   pad;      // +0xc (left uninitialised in the original)
    int   b;        // +0x10
    int   c;        // +0x14
};

struct BoolPropertyDescriptor {
    void*     vtbl;       // vtable g_0080bc18
    char      base[0x14]; // set up by the base constructor
    PropImpl* impl;       // +0x18
};

// INFERRED: unknown globals are the two vtables
extern "C" char g_0080bc18[];
extern "C" char g_008482f8[];

extern "C" int  __stdcall fn_00636a10(int name, int category);
extern "C" void __fastcall fn_0040a290(BoolPropertyDescriptor* self, int unusedEdx,
                                       int classDesc, int zero, int autoPtrArg);
extern "C" int  fn_006a0920(int a1);

extern "C" BoolPropertyDescriptor* __fastcall fn_006373a0(BoolPropertyDescriptor* self, int unusedEdx,
                                                           int arg1, int arg2, int arg3,
                                                           int arg4, int arg5, int arg6)
{
    int desc = fn_00636a10(arg1, arg2);
    fn_0040a290(self, 0, desc, 0, arg6);
    self->vtbl = g_0080bc18;

    PropImpl* p = (PropImpl*)fn_006a0920(0x18);
    if (p) {
        p->vtbl  = g_008482f8;
        p->owner = self;
        p->a     = arg1;
        p->b     = arg2;
        p->c     = arg3;
    }

    PropImpl* old = self->impl;
    if (p != old && old)
        ::operator delete(old);
    self->impl = p;
    return self;
}

// INFERRED: all types are guesses, since no class headers were available. This does not model the
// auto_ptr temporaries or EH states of the original; it only reproduces the visible calls, stores and control flow.


extern "C" int fn_006a0920(int a1);                // operator new
// INFERRED: callee pops its two args (no add esp after the call), so stdcall.
extern "C" void* __stdcall fn_00636b50(const char* a, const char* b);
extern "C" void __fastcall fn_00563c60(void* self, int unusedEdx, void* classDesc,
                                       int autoPtrNull, int arg6); // TypedPropertyDescriptor<int> ctor

// INFERRED: vtable symbols, addresses unknown in the relinked exe.
extern "C" char g_00848bb4[];   // property descriptor vtable
extern "C" char g_0084830c[];   // accessor vtable

struct AccessorObj {
    void* vtbl;     // +0x00
    void* owner;    // +0x04
    int   a;        // +0x08
    int   pad;      // +0x0c (not written by this function)
    int   b;        // +0x10
    int   c;        // +0x14
};

struct PropDesc {
    void*        vtbl;      // +0x00
    char         base[0x14];
    AccessorObj* accessor;  // +0x18
};

extern "C" PropDesc* __fastcall fn_00637470(PropDesc* self, int unusedEdx,
                                            const char* name, const char* category,
                                            int arg3, int arg4, int arg5, int arg6)
{
    fn_00563c60(self, 0, fn_00636b50(name, category), 0, arg6);
    self->vtbl = (void*)g_00848bb4;

    AccessorObj* p = (AccessorObj*)fn_006a0920(0x18);
    AccessorObj* n;
    if (p) {
        p->vtbl = (void*)g_0084830c;
        p->owner = self;
        p->a = arg3;
        p->b = arg4;
        p->c = arg5;
        n = p;
    } else {
        n = 0;
    }

    AccessorObj* old = self->accessor;
    if (n != old) {
        if (old)
            ::operator delete(old);
    }
    self->accessor = n;
    return self;
}

// INFERRED: all type layouts below are reconstructed from the disassembly only.

struct ClassDescriptor;

// INFERRED: one-dword temporary with a destructor (it is registered for unwinding in the original).
struct PropAttr {
    int v;
    PropAttr() : v(0) {}
    ~PropAttr() {}
};

struct GetSetImpl {
    void* vtbl;     // +0x00
    void* owner;    // +0x04
    int   a;        // +0x08
    int   pad;      // +0x0c (not written by the original)
    int   b;        // +0x10
    int   c;        // +0x14
};

struct Vec3PropDesc {
    void*       vtbl;       // +0x00
    char        base[0x14]; // +0x04 .. +0x17, initialised by the base constructor
    GetSetImpl* impl;       // +0x18
};

// INFERRED: unknown globals (vtables) referenced by address in the original.
extern "C" char g_00845ce4[];   // vtable of the derived property descriptor
extern "C" char g_00848334[];   // vtable of the getter/setter impl

extern "C" ClassDescriptor* fn_00636dd0(void);
extern "C" Vec3PropDesc* __fastcall fn_0059a4b0(Vec3PropDesc* self, int unusedEdx,
                                                ClassDescriptor* cd, const char* name,
                                                const char* category, PropAttr attr, int arg6);
extern "C" int fn_006a0920(int a1);

extern "C" Vec3PropDesc* __fastcall fn_00637610(Vec3PropDesc* self, int unusedEdx,
                                                const char* name, const char* category,
                                                int getter, int setter, int arg5, int arg6)
{
    // INFERRED: argument roles (getter/setter/etc.) are guesses.
    fn_0059a4b0(self, 0, fn_00636dd0(), name, category, PropAttr(), arg6);
    self->vtbl = (void*)g_00845ce4;

    GetSetImpl* p = (GetSetImpl*)fn_006a0920(0x18);
    GetSetImpl* n;
    if (p) {
        p->vtbl  = (void*)g_00848334;
        p->owner = self;
        p->a     = getter;
        p->b     = setter;
        p->c     = arg5;
        n = p;
    } else {
        n = 0;
    }

    GetSetImpl* old = self->impl;
    if (n != old && old) {
        ::operator delete(old);
    }
    self->impl = n;
    return self;
}

// INFERRED: boost 1.3x signals source; operator() is the stock header template,
// instantiated as signal1<void,int,last_value<void>,int,less<int>,function<void(int)>>.
#include <boost/signal.hpp>
#include <boost/function.hpp>
#include <functional>

template boost::last_value<void>::unusable
boost::signal1<void, int, boost::last_value<void>, int, std::less<int>,
               boost::function<void(int)> >::operator()(int);

// 00638d40: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<void> (signal path: caller 00639b00) over the byte-identical [('ctor', 'functionN', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"

typedef RBX::Reflection::SignalDescImpl<1,void (int)>::GenericSlotAdapter F;
template boost::function1<void, int, std::allocator<void> >::function1(F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);
