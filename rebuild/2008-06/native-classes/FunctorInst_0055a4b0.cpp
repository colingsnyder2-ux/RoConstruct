// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/boost-function-pod-vtable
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
// STOPGAP: explicit instantiation of boost::function1<void, RBX::Reflection::PropertyDescriptor c ctor removed (VC9 C2770/C3190); see helper at end of unit.

// STOPGAP (not in the 2008 binary): implicit instantiation of the function ctor(s) above (VC9 C2770/C3190).
void Func_0055a4b0_instantiateCtors(const void* p0)
{
    boost::function1<void, RBX::Reflection::PropertyDescriptor const *, std::allocator<void> > a0(*static_cast<const F*>(p0));
}
