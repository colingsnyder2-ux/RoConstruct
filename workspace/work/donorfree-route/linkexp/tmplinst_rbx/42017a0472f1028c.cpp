#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "lua/LuaBridge.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::Lua::Bridge<boost::signals::connection,1>;
