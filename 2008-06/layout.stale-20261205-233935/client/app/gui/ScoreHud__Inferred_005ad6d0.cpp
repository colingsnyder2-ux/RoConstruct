// =============================================================================
// ScoreHud__Inferred_005ad6d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/gui/ScoreHud__Inferred_005ad6d0.cpp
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

// INFERRED: sub_005ad6d0 (placeholder name for 005ad6d0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <vector>
#include <memory>
#include "util/Name.h"
#include "LuaBridge2008/LuaArguments2008.h"

namespace RBX
{

void sub_005ad6d0(std::auto_ptr<std::vector<Reflection::Value> >& values, lua_State* L, unsigned int count)
{
    values.reset(new std::vector<Reflection::Value>(count));

    for (unsigned int i = 0; i < count; )
    {
        Reflection::Value& value = values->at(i);
        ++i;
        Lua::LuaArguments2008::get(L, i, value, true);
    }
}

}
