// 00427720: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('ctor', 'functionN', 'void')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "util/boost.hpp"

typedef boost::_bi::bind_t<RBX::worker_thread::work_result,RBX::worker_thread::work_result (*)(std::basic_string<char,std::char_traits<char>,std::allocator<char> >),boost::_bi::list1<boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > > F;
template boost::function0<RBX::worker_thread::work_result, std::allocator<boost::function_base> >::function0(F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);

// 005c4b20 (batch 32): the same function0<work_result>(F, int) constructor for Visit::setPing 005c4bb0's
// boost::bind(&Visit::ping, url, interval) (AppUnit5BC_2008Visit.cpp; registry decorated name, `ret 0x28` = 0x24-byte
// bind_t by value + int). Like 00427720, it keeps the original EH frame for the by-value std::string only as this
// plain explicit instantiation; it moves here from the throw() member specialization of BoostFunctionBindCtors2008.cpp.
typedef boost::_bi::bind_t<RBX::worker_thread::work_result,RBX::worker_thread::work_result (*)(std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int),boost::_bi::list2<boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,boost::_bi::value<int> > > PingF;
template boost::function0<RBX::worker_thread::work_result, std::allocator<boost::function_base> >::function0(PingF, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<PingF>::value)>::value), int>::type);

// 00452950 ?create@Creator@?$FactoryProduct@VVisit@RBX@@VInstance@2@$1?sVisit@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boost@@: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Visit.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Visit, RBX::Instance, RBX::sVisit>::Creator::create() const;

// 005c4f80: explicit instantiation of the class the body at 005c4f80 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Visit,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > __cdecl(void),0>;

namespace RBX {
namespace Profiling {
class Profiler;
class CodeProfiler;
}
}

// INFERRED: Bound function and argument occupy offsets 0 and 4.
struct BoundFunction {
    double (__cdecl *function)(const RBX::Profiling::Profiler*);
    RBX::Profiling::CodeProfiler* argument;
};

extern "C" double __cdecl fn_005a19e0(BoundFunction* f)
{
    return f->function(reinterpret_cast<const RBX::Profiling::Profiler*>(f->argument));
}
