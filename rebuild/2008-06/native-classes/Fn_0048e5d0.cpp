// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /D_XTP_STATICLINK /D_XTPLIB_NOAUTOLINK /fp:fast /I{headers}-parent /fp:fast /I{headers}/variants/boost-function-pod-vtable-memptr
// 0048e5d0 (hand-written) public: __thiscall boost::function0<void,class std::allocator<class boost::function_base> >::function0<void,class std::allocator<class boost::function_base> ><class boost::_bi::bind_t<void,class boost::_mfi::mf0<void,class RBX::Network::Player>,class boost::_bi::list1<class boost::_bi::value<class boost::shared_ptr<class RBX::Network::Player> > > > >(class boost::_bi::bind_t<void,class boost::_mfi::mf0<void,class RBX::Network::Player>,class boost::_bi::list1<class boost::_bi::value<class boost::shared_ptr<class RBX::Network::Player> > > >,int) as its own unit (template mode, extract_fn.py; includes from NetworkPlayer.cpp), no afx prelude.
#include "Network/Player.h"
#include "Network/Players.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/TimerService.h"
#include "humanoid/Humanoid2008.h"
#include "v8tree/Service.h"
#include "security/SecurityContext.h"
#include "reflection/signal.h"
#include <G3D/System.h>
#include <G3D/Vector2.h>
using namespace RBX;
using namespace RBX::Network;

typedef boost::_bi::bind_t<void,boost::_mfi::mf0<void,RBX::Network::Player>,boost::_bi::list1<boost::_bi::value<boost::shared_ptr<RBX::Network::Player> > > > FnBind;
template boost::function0<void, std::allocator<boost::function_base> >::function0(FnBind, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<FnBind>::value)>::value), int>::type);
