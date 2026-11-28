#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "v8tree/Instance.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class std::_Tree<std::_Tmap_traits<RBX::Instance *,RBX::Network::TrackedInstance,std::less<RBX::Instance *>,std::allocator<std::pair<RBX::Instance * const,RBX::Network::TrackedInstance> >,0> >::const_iterator;
