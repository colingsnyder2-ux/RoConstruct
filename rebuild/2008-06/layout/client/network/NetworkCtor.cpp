// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/Players.h"
#include "v8datamodel/Workspace.h"
#include "security/SecurityContext.h"
#include "reflection/signal.h"
using namespace RBX;
using namespace RBX::Network;

typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, RBX::Network::Player>,
    boost::_bi::list1<boost::_bi::value<boost::shared_ptr<RBX::Network::Player> > > >
    FnBind;
template boost::function0<void, std::allocator<boost::function_base> >::function0(
    FnBind, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<FnBind>::value)>::value), int>::type);
