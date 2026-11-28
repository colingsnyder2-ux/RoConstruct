#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "util/Name.h"
#include "v8datamodel/PartInstance.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,RBX::PartInstance::FormFactor,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,RBX::PartInstance::FormFactor> >,0> >::iterator;
