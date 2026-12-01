// 005772e0 ??R?$bind_t@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@P6A?AV12@V12@@ZV?$list1@V?$value@V?$: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "util/Object.h"

template class boost::_bi::bind_t<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > (__cdecl*)(std::basic_string<char,std::char_traits<char>,std::allocator<char> >),boost::_bi::list1<boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >;

// 00577630 ?invoke@?$void_function_obj_invoker0@V?$bind_t@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@P: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)

template class boost::detail::function::void_function_obj_invoker0<boost::_bi::bind_t<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > (__cdecl*)(std::basic_string<char,std::char_traits<char>,std::allocator<char> >),boost::_bi::list1<boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >,void>;

// 00579920 ??0?$BoundFuncDesc@VRunService@RBX@@$$A6AXXZ$0A@@Reflection@RBX@@QAE@P8RunService@2@AEXXZPBDW4Security@Functio: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include "reflection/reflection.h"
#include "util/RunStateOwner.h"
#include "reflection/function.h"

template class RBX::Reflection::BoundFuncDesc<RBX::RunService,void __cdecl(void),0>;

// INFERRED: sub_00440c70 (placeholder name for 00440c70 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/BodyMovers.h"
#include "v8tree/Instance.h"
#include "boost/shared_ptr.hpp"
#include "util/Name.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00440c70()
{
	return Creatable<Instance>::create<BodyPosition>();
}

}

// INFERRED: sub_004904d0 (placeholder name for 004904d0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Teams.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004904d0()
{
	return Creatable<Instance>::create<Teams>();
}

}

// INFERRED: sub_004b21c0 (placeholder name for 004b21c0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "script/Script.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004b21c0()
{
	return Creatable<Instance>::create<Script>();
}

}

// INFERRED: sub_004d8d10 (placeholder name for 004d8d10 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Sky.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004d8d10()
{
	return Creatable<Instance>::create<Sky>();
}

}

// INFERRED: sub_00578160 (placeholder name for 00578160 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00578160()
{
    return Creatable<Instance>::create<BodyGyro>();
}

}

// INFERRED: sub_00578210 (placeholder name for 00578210 from the identity tier; body byte-proved against the native headers by the placeholder lane)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00578210()
{
	return Creatable<Instance>::create<Script>();
}

}

// 00440a00 ?create@Creator@?$FactoryProduct@VSoundService@Soundscape@RBX@@VInstance@3@$1?sSoundService@23@3PADA@RBX@@UBE?AV?$shared: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "SoundChannel/SoundChannel.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Soundscape::SoundService, RBX::Instance, RBX::Soundscape::sSoundService>::Creator::create() const;
