#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "v8tree/Instance.h"
#include "util/Handle.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class std::_Tree<std::_Tmap_traits<RBX::Instance *,RBX::InstanceHandle,std::less<RBX::Instance *>,std::allocator<std::pair<RBX::Instance * const,RBX::InstanceHandle> >,0> >;
