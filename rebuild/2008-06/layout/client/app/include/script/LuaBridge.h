// LuaBridge.h
// Declares Lua object/instance bridge helpers and shared empty string.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "lua.h"
#include "lauxlib.h"
#include "lua/LuaBridge.h"
#include "script/LuaAtomicClasses.h"
#include "script/LuaInstanceBridge.h"

namespace RBX { namespace Lua {
// 0061c830 (atomic bridge unit, also called from the instance bridge 0061b255 / 0061b29c): lapi lua_tonumber 00611f60
// clamped into float range (+-inf -> float infinities via the MSVCP90 _Inf/_FInf imports, NaN passes, +-FLT_MAX clamp).
// The 2008 name is not in the image; the declaration is a codegen analog.
float tonumberClamped(lua_State* L, int index);
// 0061c790 / 0061c7b0 (atomic unit, called from the instance bridge and ScriptContext): lua_tostring returning "" (the
// pointer variable emptyString 0095b1cc) or throwing std::runtime_error("String expected") for a non-string.
// Names are codegen analogs.
extern const char* emptyString;
const char* tostringOrEmpty(lua_State* L, int index);
const char* tostringChecked(lua_State* L, int index);
}}
