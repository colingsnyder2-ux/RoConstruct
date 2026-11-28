#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "lua/LuaBridge.h"
#include "OgreRbxEntityImports/OgreVector3.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::Lua::Bridge<G3D::Vector3,1>;
