#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "util/Guid.h"
#include "Network/IdSerializer.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class std::pair<RBX::Guid::Data const ,std::vector<WaitItem,std::allocator<WaitItem> > >;
