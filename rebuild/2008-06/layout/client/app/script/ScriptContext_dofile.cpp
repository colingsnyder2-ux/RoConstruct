// =============================================================================
// Fn_005adf80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/ScriptContext_dofile.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/NativeContentProvider.h"
#include "script/ScriptContext.h"
#include "lauxlib.h"
#include "script/ScriptEvent.h"
#include "util/RunStateOwner.h"
#include "util/StandardOut.h"

namespace RBX
{
	namespace Lua
	{
		const char* safe_lua_tostring(lua_State* thread, int index)
		{
			const char* value = lua_tolstring(thread, index, 0);
			if (!value) {
				std::string message("String expected");
				throw std::runtime_error(message);
			}
			return value;
		}
	}

	inline ScriptContext& ScriptContext::getContext(lua_State* thread)
	{
		lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_SCRIPTCONTEXT);
		lua_gettable(thread, LUA_GLOBALSINDEX);
		ScriptContext* context = static_cast<ScriptContext*>(lua_touserdata(thread, -1));
		lua_pop(thread, 1);
		return *context;
	}

	int ScriptContext::dofile(lua_State* thread)
	{
		Security::Context::current().requirePermission(Security::Administrator, "dofile");
		const char* path = luaL_optstring(thread, 1, 0);
		int top = lua_gettop(thread);
		ContentId id(path);
		const std::string& file = ServiceProvider::create<ContentProvider>(&getContext(thread))->getFile(id);
		if (luaL_loadfile(thread, file.c_str()) != 0) lua_error(thread);
		lua_call(thread, 0, LUA_MULTRET);
		return lua_gettop(thread) - top;
	}
}
