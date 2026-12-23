// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "lua/LuaBridge.h"
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "lua.h"
#include "lauxlib.h"

namespace RBX
{
	namespace Lua
	{
#ifdef LUA_OBJECT_BRIDGE_HEADER_DECLARES_ON_TOSTRING
		template<>
		int Bridge<boost::shared_ptr<Reflection::DescribedBase>, false>::on_tostring(const boost::shared_ptr<Reflection::DescribedBase>& object, lua_State* L)
		{
			if (Instance* instance = dynamic_cast<Instance*>(object.get()))
			{
				lua_pushstring(L, instance->getName().c_str());
				return 1;
			}
			lua_pushstring(L, object->getDescriptor().name.toString().c_str());
			return 1;
		}

#endif
	}
}
