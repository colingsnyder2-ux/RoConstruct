// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/boost-function-pod-vtable
// 0041c860: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('ctor', 'functionN', 'void')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "script/ThreadRef.h"
typedef boost::_bi::bind_t<void,boost::_mfi::mf1<void,DHTMLWindow,RBX::Lua::FunctionRef>,boost::_bi::list2<boost::_bi::value<boost::shared_ptr<DHTMLWindow> >,boost::_bi::value<RBX::Lua::FunctionRef> > > F;
// STOPGAP: explicit instantiation of boost::function0<void, std::allocator<boost::function_base>  ctor removed (VC9 C2770/C3190); see helper at end of unit.

// STOPGAP (not in the 2008 binary): implicit instantiation of the function ctor(s) above (VC9 C2770/C3190).
void Func_0041c860_instantiateCtors(const void* p0)
{
    boost::function0<void, std::allocator<boost::function_base> > a0(*static_cast<const F*>(p0));
}
