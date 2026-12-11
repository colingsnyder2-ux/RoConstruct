#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"
#include "Network/IdSerializer.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const *,boost::shared_ptr<RBX::Network::SharedStringDictionary>,std::less<RBX::Reflection::PropertyDescriptor const *>,std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,boost::shared_ptr<RBX::Network::SharedStringDictionary> > >,0> >::_Node>;
