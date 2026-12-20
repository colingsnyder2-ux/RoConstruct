// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/boost-function-pod-vtable
// 0042a330: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "LogManager.h"
typedef boost::detail::tss_adapter<ThreadLogManager> F;
// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF), see fix_c2770.py
void c2770_FunctorInst_0042a330_1(F g) { boost::function1<void, void *, std::allocator<boost::function_base> > f(g); }
