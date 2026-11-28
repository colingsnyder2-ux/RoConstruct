#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "humanoid/Humanoid.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::Reflection::BoundProp<float,1>::BoundPropGetSet<RBX::Humanoid>;
