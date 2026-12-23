// =============================================================================
// CAHPAUlua_State_ScriptContext.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/CAHPAUlua_State_ScriptContext.cpp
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

#include "script/ScriptContext.h"
#include "lua/LuaBridge.h"
#include "script/LuaAtomicClasses.h"
#include "LuaBridge2008/LuaBridge2008.h"
#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "util/StandardOut.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/GlobalSettings.h"
#include "security/SecurityContext.h"
#include "G3D/System.h"
#include "G3D/format.h"
#include "lua.h"
#include "lualib.h"
#include "script/Script.h"
#include "boost/bind.hpp"
#include <algorithm>

using namespace RBX;

int ScriptContext::print(lua_State* L)
{
	std::string msg;
	int top = lua_gettop(L);

	lua_getglobal(L, "tostring");

	for (int i = 1; i <= top; i++)
	{
		if (i > 1)
			msg += ' ';

		lua_pushvalue(L, -1);
		lua_pushvalue(L, i);
		lua_call(L, 1, 1);

		const char* str = lua_tostring(L, -1);

		if (!str)
			throw std::runtime_error("'tostring' must return a string to 'print'");

		msg += str;

		if (i > 1)
			fputs("\t", stdout);

		lua_pop(L, 1);
	}

	StandardOut::singleton()->print(MESSAGE_OUTPUT, msg.c_str());

	return 0;
}
