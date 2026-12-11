// =============================================================================
// TwinInst_005ac560.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/TwinInst_005ac560.cpp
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

#include <boost/shared_ptr.hpp>
#include "lua/LuaBridge.h"
#include "reflection/reflection.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"
#include <boost/any.hpp>
#include "reflection/Metadata.h"
template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>::getValue<RBX::Reflection::Value>(
    lua_State*,
    size_t,
    RBX::Reflection::Value&);
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>::getValue<boost::any>(
    lua_State*,
    size_t,
    boost::any&);
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>::getValue<boost::shared_ptr<RBX::Reflection::DescribedBase>>(
    lua_State*,
    size_t,
    boost::shared_ptr<RBX::Reflection::DescribedBase>&);
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>;
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>::getPtr<RBX::Reflection::Value>(
    lua_State*,
    size_t,
    RBX::Reflection::Value&);
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>::getPtr<boost::any>(lua_State*, size_t, boost::any&);
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>::getPtr<boost::shared_ptr<RBX::Reflection::DescribedBase>>(
    lua_State*,
    size_t,
    boost::shared_ptr<RBX::Reflection::DescribedBase>&);
