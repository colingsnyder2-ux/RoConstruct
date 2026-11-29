// =============================================================================
// name__LuaBridge2008Enum.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/name__LuaBridge2008Enum.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "G3D/format.h"
#include <string.h>

using namespace RBX;
using namespace RBX::Lua;
using namespace RBX::Reflection;

namespace RBX { namespace Lua {
template<> const char* Bridge<AllEnumDescriptorsPtr, false>::className = "Enums";
template<> const char* Bridge<EnumDescriptorPtr, false>::className = "Enum";
template<> const char* Bridge<EnumDescriptorItemPtr, false>::className = "EnumItem";
}}

template<>
void Bridge<AllEnumDescriptorsPtr, false>::on_newindex(AllEnumDescriptorsPtr& object, const char* name, lua_State* L)
{
    throw std::runtime_error(G3D::format("Enums cannot be modified"));
}

template<>
void Bridge<EnumDescriptorPtr, false>::on_newindex(EnumDescriptorPtr& object, const char* name, lua_State* L)
{
    throw std::runtime_error(G3D::format("Enum cannot be modified"));
}

template<>
int Bridge<EnumDescriptorItemPtr, false>::on_index(const EnumDescriptorItemPtr& object, const char* name, lua_State* L)
{
    if (strcmp(name, "Name") == 0)
    {
        lua_pushstring(L, object->name.c_str());
        return 1;
    }

    if (strcmp(name, "Value") == 0)
    {
        lua_pushnumber(L, object->value);
        return 1;
    }

    throw std::runtime_error(G3D::format("%s is not a valid member", name));
}

template<>
void Bridge<EnumDescriptorItemPtr, false>::on_newindex(EnumDescriptorItemPtr& object, const char* name, lua_State* L)
{
    throw std::runtime_error(G3D::format("EnumItem cannot be modified"));
}

template<>
int Bridge<EnumDescriptorPtr, false>::on_index(const EnumDescriptorPtr& object, const char* name, lua_State* L)
{
    if (const EnumDescriptor::Item* item = object->lookup(name))
    {
        EnumItem::push(L, item);
        return 1;
    }

    throw std::runtime_error(G3D::format("%s is not a valid EnumItem", name));
}

static AllEnumDescriptors allEnumDescriptors;

void Enums::declareAllEnums(lua_State* L)
{
    lua_pushstring(L, "Enum");
    push(L, &allEnumDescriptors);
    lua_settable(L, LUA_GLOBALSINDEX);
}

namespace RBX { namespace Lua {
template int Bridge<AllEnumDescriptorsPtr, false>::on_newindex(lua_State*);
template int Bridge<EnumDescriptorPtr, false>::on_newindex(lua_State*);
template int Bridge<EnumDescriptorItemPtr, false>::on_newindex(lua_State*);
}}

#ifdef NATIVE_LUABRIDGE_PENDING
template<>
int Bridge<AllEnumDescriptorsPtr, false>::on_index(const AllEnumDescriptorsPtr& object, const char* name, lua_State* L)
{
    if (const EnumDescriptor* desc = EnumDescriptor::lookupDescriptor(Name::lookup(name)))
    {
        Enum::push(L, desc);
        return 1;
    }

    throw std::runtime_error(G3D::format("%s is not a valid EnumItem", name));
}
#endif
