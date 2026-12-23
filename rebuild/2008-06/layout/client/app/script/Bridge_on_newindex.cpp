// =============================================================================
// Bridge_on_newindex.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/Bridge_on_newindex.cpp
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

//    layout objects (client_app_unclassified_scriptcontext_13 etc.) reference Bridge<T,true>. INFERRED: same bodies (exe-proven
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "script/ThreadRef.h"
#include "G3D/format.h"
#include <string.h>

using namespace RBX;
using namespace RBX::Lua;
using namespace RBX::Reflection;

namespace RBX { namespace Lua {

		// constant-initialized className statics (data in the exe's .data; see the header comment)
		template<> const char* Bridge<G3D::Color3, true>::className = "Color3";                 // 0095b1bc
		template<> const char* Bridge<G3D::Vector3, true>::className = "Vector3";               // 0095b1c0
		template<> const char* Bridge<RBX::BrickColor, true>::className = "BrickColor";         // 0095b1c4
		template<> const char* Bridge<G3D::CoordinateFrame, true>::className = "CFrame";        // 0095b1c8

		// INFERRED: the layout objects reference these three under the ,true decoration (exe: Bridge<EnumDescriptorPtr,false> 0095b1d4/d8,
		template<> const char* Bridge<AllEnumDescriptorsPtr, true>::className = "Enums";       // exe 0095b1d4 (as ,false)
		template<> const char* Bridge<EnumDescriptorPtr, true>::className = "Enum";            // exe 0095b1d8 (as ,false)
		template<> const char* Bridge<boost::shared_ptr<RBX::Instance>, true>::className = "Object"; // exe 0095af74 (DescribedBase)

#define CANNOT_ASSIGN(T) \
template<> void Bridge<T, true>::on_newindex(T& object, const char* name, lua_State* L) \
{ throw std::runtime_error(G3D::format("%s cannot be assigned to", name)); }

		CANNOT_ASSIGN(G3D::Vector3)
		CANNOT_ASSIGN(G3D::Color3)
		CANNOT_ASSIGN(G3D::CoordinateFrame)
		CANNOT_ASSIGN(BrickColor)
		CANNOT_ASSIGN(boost::signals::connection)
		CANNOT_ASSIGN(boost::shared_ptr<ThreadRef::Node>)

		// Enum bridges under the ,true decoration (INFERRED, see above); bodies as LuaBridge2008Enum.cpp.
		template<> void Bridge<AllEnumDescriptorsPtr, true>::on_newindex(AllEnumDescriptorsPtr& object, const char* name, lua_State* L)
		{ throw std::runtime_error(G3D::format("Enums cannot be modified")); }
		template<> void Bridge<EnumDescriptorPtr, true>::on_newindex(EnumDescriptorPtr& object, const char* name, lua_State* L)
		{ throw std::runtime_error(G3D::format("Enum cannot be modified")); }
		template<> void Bridge<EnumDescriptorItemPtr, true>::on_newindex(EnumDescriptorItemPtr& object, const char* name, lua_State* L)
		{ throw std::runtime_error(G3D::format("EnumItem cannot be modified")); }

		template<> int Bridge<EnumDescriptorItemPtr, true>::on_index(const EnumDescriptorItemPtr& object, const char* name, lua_State* L)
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

		template<> int Bridge<EnumDescriptorPtr, true>::on_index(const EnumDescriptorPtr& object, const char* name, lua_State* L)
		{
			if (const EnumDescriptor::Item* item = object->lookup(name))
			{
				EnumItem::push(L, item);
				return 1;
			}
			throw std::runtime_error(G3D::format("%s is not a valid EnumItem", name));
		}

}}
