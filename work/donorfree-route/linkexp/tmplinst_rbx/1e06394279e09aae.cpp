#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "lua/LuaBridge.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::Lua::Bridge<RBX::Lua::AllEnumDescriptors const *,1>;
