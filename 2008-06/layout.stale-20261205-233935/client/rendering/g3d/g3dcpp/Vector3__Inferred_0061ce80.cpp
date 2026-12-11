// =============================================================================
// Vector3__Inferred_0061ce80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__Inferred_0061ce80.cpp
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

// INFERRED: sub_0061ce80 (placeholder name for 0061ce80 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <lua.h>
#include <algorithm>
#include "util/Name.h"
#include "LuaBridge2008/LuaBridge2008.h"

namespace RBX
{
	namespace Lua
	{
		int sub_0061ce80(lua_State* L)
		{
			float v[3];
			int nargs = std::min(3, lua_gettop(L));

			for (int i = 0; i < nargs; i++)
				v[i] = tonumberClamped(L, i + 1);

			for (int i = nargs; i < 3; i++)
				v[i] = 0;

			Vector3Bridge::pushVector3(L, G3D::Vector3(v));
			return 1;
		}
	}
}
