#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "util/Guid.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class std::_Tree<std::_Tmap_traits<RBX::Guid::Data,GuidList,std::less<RBX::Guid::Data>,std::allocator<std::pair<RBX::Guid::Data const ,GuidList> >,0> >::const_iterator;
