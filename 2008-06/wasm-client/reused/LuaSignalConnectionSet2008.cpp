// Recovered 2008 signal-connection setter from tools/rbxgs/Client/App/script/LuaSignalBridge.cpp.
#include "lua/LuaBridge.h"
#include "boost/signals/connection.hpp"
#include <stdexcept>

namespace RBX
{
	namespace Lua
	{
		template<> void Bridge<boost::signals::connection, true>::on_newindex(boost::signals::connection&, const char* name, lua_State*)
		{
			throw std::runtime_error(G3D::format("%s cannot be assigned to", name));
		}
	}
}
