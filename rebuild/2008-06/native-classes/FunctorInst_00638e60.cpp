// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/boost-function-pod-vtable
// 00638e60: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<void> (signal path: caller 00639c60) over the byte-identical [('ctor', 'functionN', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"
#include "G3D/Vector3.h"
typedef RBX::Reflection::SignalDescImpl<1,void (G3D::Vector3)>::GenericSlotAdapter F;
// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF), see fix_c2770.py
#pragma auto_inline(off)
#pragma inline_depth(0)
void c2770_FunctorInst_00638e60_1(F g) { boost::function1<void, G3D::Vector3, std::allocator<void> > f(g); }
#pragma inline_depth()
#pragma auto_inline(on)
