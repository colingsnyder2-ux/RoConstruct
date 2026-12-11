struct FakeBoundProp {
    void* vtable;       // 0x973d54
    char pad[0x14];
    void* heapMember;   // 0x973d6c
};

// INFERRED: layout of the static BoundProp<TextureId,1> object
extern FakeBoundProp g_00973d54;
// INFERRED: base vtable address 0x80b730
extern char g_0080b730[];

extern "C" void fn_007fc8e0(void)
{
    if (g_00973d54.heapMember)
        ::operator delete(g_00973d54.heapMember);
    g_00973d54.vtable = g_0080b730;
}

// 0055a4b0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<void> (signal path: caller 0055a780) over the byte-identical [('ctor', 'functionN', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"
#include "reflection/property.h"

typedef RBX::Reflection::SignalDescImpl<1,void (RBX::Reflection::PropertyDescriptor const *)>::GenericSlotAdapter F;
template boost::function1<void, RBX::Reflection::PropertyDescriptor const *, std::allocator<void> >::function1(F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);
