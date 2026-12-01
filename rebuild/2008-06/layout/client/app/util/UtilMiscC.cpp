// INFERRED: sub_005b1720 (placeholder name for 005b1720 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/shared_ptr.hpp>
#include "util/Name.h"
#include "v8datamodel/FlagStand.h"

namespace RBX {

typedef boost::_bi::bind_t<
    void,
    boost::_mfi::mf1<void, FlagStand, boost::shared_ptr<Instance> >,
    boost::_bi::list2<boost::_bi::value<FlagStand*>, boost::arg<1> >
> FlagStandInstanceBinder;

void sub_005b1720(boost::detail::function::function_buffer& function_obj_ptr, boost::shared_ptr<Instance> a0)
{
    FlagStandInstanceBinder* f = reinterpret_cast<FlagStandInstanceBinder*>(&function_obj_ptr.data);
    (*f)(a0);
}

}

// INFERRED: sub_0048fff0 (placeholder name for 0048fff0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/DebrisService.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0048fff0()
{
	return Creatable<Instance>::create<DebrisService>();
}

}

// INFERRED: sub_00490260 (placeholder name for 00490260 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Teams.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00490260()
{
	return Creatable<Instance>::create<Teams>();
}

}

// INFERRED: sub_0049fa40 (placeholder name for 0049fa40 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <boost/any.hpp>
#include "AppLeaves2008/DHTMLWindowService2008.h"

namespace RBX
{
	struct SignalArgsReceiver
	{
		virtual ~SignalArgsReceiver();
		virtual void raise(const std::vector<boost::any>& arguments);
	};

	struct SignalArgsOwner
	{
		SignalArgsReceiver* receiver;
	};

	void __fastcall sub_0049fa40(SignalArgsOwner* self, int /*edx*/, std::string a, int b, std::string c)
	{
		std::vector<boost::any> arguments(3);
		arguments[0] = a;
		arguments[1] = b;
		arguments[2] = c;
		self->receiver->raise(arguments);
	}
}

// INFERRED: sub_00578160 (placeholder name for 00578160 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8tree/Instance.h"
#include "v8datamodel/BodyMovers.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00578160()
{
    return Creatable<Instance>::create<BodyGyro>();
}

}

// 005772b0 ??R?$bind_t@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@P6A?AV12@V12@@ZV?$list1@V?$value@V?$: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/weak_ptr.hpp>
#include "util/Object.h"

template class boost::_bi::bind_t<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > (__cdecl*)(std::basic_string<char,std::char_traits<char>,std::allocator<char> >),boost::_bi::list1<boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >;

// 005772e0 ??R?$bind_t@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@P6A?AV12@V12@@ZV?$list1@V?$value@V?$: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)

template class boost::_bi::bind_t<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > (__cdecl*)(std::basic_string<char,std::char_traits<char>,std::allocator<char> >),boost::_bi::list1<boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >;

// 00577630 ?invoke@?$void_function_obj_invoker0@V?$bind_t@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@P: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)

template class boost::detail::function::void_function_obj_invoker0<boost::_bi::bind_t<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > (__cdecl*)(std::basic_string<char,std::char_traits<char>,std::allocator<char> >),boost::_bi::list1<boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >,void>;

// 00579920 ??0?$BoundFuncDesc@VRunService@RBX@@$$A6AXXZ$0A@@Reflection@RBX@@QAE@P8RunService@2@AEXXZPBDW4Security@Functio: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include "reflection/reflection.h"
#include "util/RunStateOwner.h"
#include "reflection/function.h"

template class RBX::Reflection::BoundFuncDesc<RBX::RunService,void __cdecl(void),0>;

// 0041cda0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "reflection/Metadata.h"

namespace RBX {

template boost::shared_ptr<Reflection::Metadata::Functions> Creatable<Instance>::create<Reflection::Metadata::Functions>();

}
