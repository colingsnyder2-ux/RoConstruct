// =============================================================================
// ScriptMiscM.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/ScriptMiscM.cpp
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

#include "G3D/CoordinateFrame.h"
#include "util/Utilities.h"

namespace RBX {
template<> std::string StringConverter<G3D::CoordinateFrame>::convertToString(const G3D::CoordinateFrame& value) {
 std::string result = StringConverter<G3D::Vector3>::convertToString(value.translation);
 for (int r = 0; r < 3; ++r) {
  for (int c = 0; c < 3; ++c) {
   result += ", ";
   result += StringConverter<float>::convertToString(value.rotation[r][c]);
  }
 }
 return result;
}
}

// 005aabf0: explicit instantiation of the class the body at 005aabf0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "lua/LuaBridge.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "reflection/reflection.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"

template class RBX::Lua::Bridge<RBX::Lua::AllEnumDescriptorsPtr, true>;
template bool RBX::Lua::Bridge<RBX::Lua::AllEnumDescriptorsPtr, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
