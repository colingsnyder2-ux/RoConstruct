// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "G3D/format.h"
#include "lua.h"

using namespace RBX;
using namespace RBX::Lua;
using namespace RBX::Reflection;

namespace RBX { namespace Lua {
		template<>
		int Bridge<EnumDescriptorItemPtr, false>::on_tostring(const EnumDescriptorItemPtr& object, lua_State* L)
		{
			std::string name = G3D::format("Enum.%s.%s", object->owner.name.c_str(), object->name.c_str());
			lua_pushstring(L, name.c_str());
			return 1;
		}

		template int Bridge<EnumDescriptorItemPtr, false>::on_tostring(lua_State*);
}}
