// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /I{headers}/boost-function-pod-vtable
// 0063bb70 (hand-written) public: __thiscall boost::function0<void,class std::allocator<class boost::function_base> >::function0<void,class std::allocator<class boost::function_base> ><class boost::_bi::bind_t<void,void (__cdecl*)(class boost::weak_ptr<class RBX::Instance>),class boost::_bi::list1<class boost::_bi::value<class boost::shared_ptr<class RBX::Instance> > > > >(class boost::_bi::bind_t<void,void (__cdecl*)(class boost::weak_ptr<class RBX::Instance>),class boost::_bi::list1<class boost::_bi::value<class boost::shared_ptr<class RBX::Instance> > > >,int) as its own unit (template mode, extract_fn.py; includes from DebrisService.cpp), no afx prelude. // PARKED: ctor bytes exact but 6 inlined-helper COMDATs (addressof/assign_functor/assign_to/stored_vtable) fail thr5
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/TimerService.h"
#include "util/standardout.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include "util/boost.hpp"
using namespace RBX;
#include "util/Object.h"
#include "util/Name.h"
#include "script/Script.h"

typedef boost::_bi::bind_t<void,void (*)(boost::weak_ptr<RBX::Instance>),boost::_bi::list1<boost::_bi::value<boost::shared_ptr<RBX::Instance> > > > FnBind;
template boost::function0<void, std::allocator<boost::function_base> >::function0(FnBind, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<FnBind>::value)>::value), int>::type);
