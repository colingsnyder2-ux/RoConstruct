// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/boost-function-pod-vtable
// 00638f80: boost machinery instantiated for the functor whose typeid the binary names here
// INFERRED: std::allocator<void> (signal path: caller 00639dc0) over the byte-identical [('ctor', 'functionN', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"
#include "G3D/Color3.h"
typedef RBX::Reflection::SignalDescImpl<1, void(G3D::Color3)>::GenericSlotAdapter F;
// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF)
#pragma auto_inline(off)
#pragma inline_depth(0)

void c2770_FunctorInst_00638f80_1(F g)
{
	boost::function1<void, G3D::Color3, std::allocator<void> > f(g);
}

#pragma inline_depth()
#pragma auto_inline(on)
