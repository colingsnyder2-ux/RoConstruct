// =============================================================================
// ScriptMiscF.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/ScriptMiscF.cpp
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

// 005ab6c0: explicit instantiation of the class the body at 005ab6c0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <boost/shared_ptr.hpp>
#include "lua/LuaBridge.h"
#include "script/ThreadRef.h"
#include "reflection/reflection.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"

template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Lua::ThreadRef::Node>, true>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Lua::ThreadRef::Node>, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
// INFERRED: the exe only has Bridge<shared_ptr<Node>, true> (593be0 on_index, 005aaa30/005ab6c0 registerClass); instantiating SharedPtrBridge<Node> would add the non-existent Bridge<..., false> base members, so it is omitted.

// 005ab840: explicit instantiation of the class the body at 005ab840 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/signal.h"

template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::SignalInstance>, false>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::SignalInstance>, false>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::SignalInstance>;
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::SignalInstance>::getPtr<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
