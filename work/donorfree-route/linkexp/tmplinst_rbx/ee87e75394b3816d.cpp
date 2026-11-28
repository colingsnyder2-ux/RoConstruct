#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "util/Name.h"
#include "v8datamodel/Camera.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,RBX::Camera::CameraType,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,RBX::Camera::CameraType> >,0> >::iterator;
