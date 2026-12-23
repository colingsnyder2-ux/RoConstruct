// =============================================================================
// ScriptContextCall.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/ScriptContextCall.cpp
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

#include "script/Script.h"
#include "script/ScriptContext.h"
#include "script/ThreadRef.h"
#include "LuaBridge2008/LuaArguments2008.h"
#include "boost/bind.hpp"
#include "lua/lua.hpp"

using namespace RBX;

namespace RBX
{
	void sub_005ad6d0(std::auto_ptr<std::vector<Reflection::Value> >& values, lua_State* L, unsigned int count);
}

static size_t pushArguments(const Reflection::ValueCollection& arguments, lua_State* thread)
{
	size_t result = 0;
	for (Reflection::ValueCollection::const_iterator it = arguments.begin(), end = arguments.end(); it != end; ++it)
		result += Lua::LuaArguments2008::push(*it, thread);

	return result;
}

std::auto_ptr<Reflection::ValueCollection> ScriptContext::call(const Lua::FunctionRef& function, const Reflection::ValueCollection& arguments)
{
	std::auto_ptr<Reflection::ValueCollection> result;
	call(
		function,
		boost::bind(&pushArguments, boost::cref(arguments), _1),
		boost::bind(&sub_005ad6d0, boost::ref(result), _1, _2)
	);
	return result;
}
