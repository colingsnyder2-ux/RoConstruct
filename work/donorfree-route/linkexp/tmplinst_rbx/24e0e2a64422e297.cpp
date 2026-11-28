#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "util/ContentProvider.h"
#include "SoundChannel/SoundChannel.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::ContentId,boost::shared_ptr<Sound>,std::less<RBX::ContentId>,std::allocator<std::pair<RBX::ContentId const ,boost::shared_ptr<Sound> > >,0> >::_Node>;
