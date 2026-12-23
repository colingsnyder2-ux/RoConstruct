// =============================================================================
// LuaObjectBridgeToString.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/LuaObjectBridgeToString.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
