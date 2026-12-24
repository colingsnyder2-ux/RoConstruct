// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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

typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, RBX::Network::Player>,
    boost::_bi::list1<boost::_bi::value<boost::shared_ptr<RBX::Network::Player> > > >
    FnBind;
template boost::function0<void, std::allocator<boost::function_base> >::function0(
    FnBind, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<FnBind>::value)>::value), int>::type);
