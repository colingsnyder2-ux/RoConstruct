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
#include "OgreRbxEntityImports/OgreVector3.h"
#include "v8datamodel/BodyMovers.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::Reflection::BoundProp<G3D::Vector3,1>::BoundPropGetSet<RBX::BodyVelocity>;
