#include <stdlib.h>

// INFERRED: stand-in for RBX::Reflection::SignalDesc<RBX::RunService, void(float)>.
// Its constructor is a __thiscall member, so ecx = object and edx is never loaded.
struct SignalDescStub {
    // ??0?$SignalDesc@VRunService@RBX@@$$A6AXM@Z@Reflection@RBX@@QAE@PBD0@Z (0x0041bd20)
    void ctor(const char* name, const char* arg);
};

// INFERRED: global object at 0x96ce90
extern SignalDescStub g_0096ce90;

// INFERRED: compiler-generated atexit destructor stub for the global above
extern "C" void fn_007fa760();

extern "C" void fn_007eef20()
{
    g_0096ce90.ctor("DocumentComplete", "url");
    atexit(fn_007fa760);
}

// 00419fe0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('assign', 'functionN', 'void')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "AppLeaves2008/DHTMLWindow2008.h"

typedef boost::_bi::bind_t<void,boost::_mfi::mf0<void,DHTMLWindow>,boost::_bi::list1<boost::_bi::value<boost::shared_ptr<DHTMLWindow> > > > F;
template void boost::function0<void, std::allocator<boost::function_base> >::assign_to<F>(const F&);

// 0041c3e0: explicit instantiation of the class the body at 0041c3e0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/reflection.h"
#include "reflection/Metadata.h"

template class RBX::Reflection::BoundFuncDesc<class DHTMLWindow,void __cdecl(void),0>;
