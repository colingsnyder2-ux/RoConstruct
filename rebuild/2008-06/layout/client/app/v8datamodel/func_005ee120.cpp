// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>   // 00557330 boost::call_once (Boostonce.cpp exact)
#include "reflection/type.h"
#include "reflection/reflection.h"
#include <boost/any.hpp>
#include "util/SurfaceType.h"
extern "C" char g_0083fd8c[];
extern "C" char g_00840034[];
extern "C" char g_0097b11c[];
// INFERRED: layout and helper roles taken from the byte-exact analog; types are guesses.

extern "C" void* fn_005ed5c0();
extern "C" void* fn_0059c7f0();

struct Local_005ee120;
extern "C" Local_005ee120* __fastcall fn_0056c650(Local_005ee120* self, int unusedEdx,
                                                   void* classDesc, void* type,
                                                   unsigned int a, unsigned int b,
                                                   unsigned int flags);

extern "C" void fn_005ed620();

struct Local_Binding_005ee120 {
    unsigned int vtable;
    unsigned int getter;
    unsigned int setter;
};

struct Local_005ee120 {
    unsigned int vtable;
    unsigned int data[5];
    void* descriptor;
    Local_Binding_005ee120* binding;
};

extern "C" Local_005ee120* __fastcall fn_005ee120(Local_005ee120* self, int unusedEdx,
                                                   unsigned int a, unsigned int b,
                                                   unsigned int getter, unsigned int setter,
                                                   unsigned int flags)
{
    boost::call_once(fn_005ed620, *reinterpret_cast<long*>(g_0097b11c));
    void* type = fn_005ed5c0();
    void* cls = fn_0059c7f0();
    fn_0056c650(self, 0, cls, type, a, b, flags);
    self->descriptor = type;
    self->vtable = (unsigned)g_00840034;
    Local_Binding_005ee120* bind =
        reinterpret_cast<Local_Binding_005ee120*>((int)::operator new(12));
    if (bind) {
        bind->vtable = (unsigned)g_0083fd8c;
        bind->getter = getter;
        bind->setter = setter;
    }
    self->binding = bind;
    return self;
}

// 005ef120 = Reflection::Value::operator=<RBX::SurfaceType>: Type::singleton<T>() (call_once 005ed620 / flag
// 0097b11c) followed by boost::any::operator=<T> storing holder<SurfaceType>'s vftable.

template boost::any& boost::any::operator=<RBX::SurfaceType>(const RBX::SurfaceType&);
template RBX::Reflection::Value& RBX::Reflection::Value::operator=<RBX::SurfaceType>(const RBX::SurfaceType&);
