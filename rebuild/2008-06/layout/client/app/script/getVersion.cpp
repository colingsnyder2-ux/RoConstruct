// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "script/ScriptContext.h"
#include "Network/API.h"

namespace RBX
{
	int getVersion(lua_State* L)
	{
		lua_pushstring(L, Network::API::version.c_str());
		return 1;
	}
}
