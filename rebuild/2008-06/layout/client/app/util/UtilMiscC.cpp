// INFERRED: RBX::UserInputBase::sub_004674a0 (placeholder name for 004674a0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/UserInputBase.h"

bool RBX::UserInputBase::sub_004674a0()
{
    return keyDown(SDLK_w) ||
           keyDown(SDLK_s) ||
           keyDown(SDLK_a) ||
           keyDown(SDLK_d) ||
           keyDown(SDLK_UP) ||
           keyDown(SDLK_DOWN) ||
           keyDown(SDLK_LEFT) ||
           keyDown(SDLK_RIGHT);
}

namespace RBX {
bool UserInputBase::ctrlKeyDown() const
{
    return keyDown(SDLK_RCTRL) || keyDown(SDLK_LCTRL);
}
}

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
#include <boost/any.hpp>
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
