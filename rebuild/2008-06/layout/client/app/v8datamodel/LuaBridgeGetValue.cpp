// =============================================================================
// LuaBridgeGetValue2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/LuaBridgeGetValue2008.cpp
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

#include "LuaBridge2008/LuaBridge2008.h"
#include "G3D/CoordinateFrame.h"
#include "v8datamodel/Value.h"

namespace RBX
{
namespace Lua
{

template<>
template<>
bool Bridge<G3D::CoordinateFrame, true>::getValue<Reflection::Value>(lua_State* L, size_t index, Reflection::Value& value)
{
	const G3D::CoordinateFrame* object = static_cast<const G3D::CoordinateFrame*>(lua_touserdata(L, static_cast<int>(index)));
	if (object)
	{
		if (lua_getmetatable(L, static_cast<int>(index)))
		{
			luaL_getmetatable(L, className);
			if (lua_rawequal(L, -1, -2))
			{
				lua_pop(L, 2);
				value = *object;
				return true;
			}
		}
		else
		{
			lua_pop(L, 1);
		}
	}

	return false;
}

}
}
