// =============================================================================
// TwinInst_005a9c70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/TwinInst_005a9c70.cpp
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

#include "lua/LuaBridge.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "reflection/reflection.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"
template class RBX::Lua::Bridge<RBX::Lua::EnumDescriptorItemPtr, true>;
template bool RBX::Lua::Bridge<RBX::Lua::EnumDescriptorItemPtr, true>::getValue<RBX::Reflection::Value>(
	lua_State*,
	size_t,
	RBX::Reflection::Value&);

#include "reflection/function.h"
#include "script/LuaAtomicClasses.h"
#include "script/ThreadRef.h"
#include "v8tree/Instance.h"
#include "util/ContentProvider.h"
#include "lua.h"
namespace RBX
{
	namespace Lua
	{
		// INFERRED: unit-local declaration; layout and members copied from LuaBridge2008/LuaArguments2008.h (vtable
		class LuaArguments : public Reflection::FunctionDescriptor::Arguments
		{
		private:
			const int offset;
			lua_State* L;

		public:
			LuaArguments(lua_State* L, int offset)
				: offset(offset),
				  L(L)
			{
			}
			virtual size_t size() const;
			virtual void get(int index, Reflection::Value& value) const;

		public:
			static bool get(lua_State* L, int luaIndex, Reflection::Value& value, bool nested); // 005ad380
			static int push(const Reflection::Value& value, lua_State* const L);                // 005aba50

			template<typename T>
			static int pushTable(T first, T last, lua_State* const L)
			{
				lua_createtable(L, last - first, 0);

				int i = 0;
				for (; first != last; first++)
				{
					push(*first, L);
					lua_rawseti(L, -2, ++i);
				}

				return 1;
			}
		};
	}
}
template int RBX::Lua::LuaArguments::pushTable<std::vector<RBX::Reflection::Value>::const_iterator>(
	std::vector<RBX::Reflection::Value>::const_iterator, std::vector<RBX::Reflection::Value>::const_iterator, lua_State* const);
template int RBX::Lua::LuaArguments::pushTable<std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator>(
	std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator, std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator,
	lua_State* const);

namespace RBX
{
	namespace Lua
	{
		int LuaArguments::push(const Reflection::Value& value, lua_State* const L)
		{
			if (value.isType<void>())
				return 0;

			if (value.isType<int>())
			{
				lua_pushinteger(L, value.cast<int>());
				return 1;
			}

			if (value.isType<bool>())
			{
				lua_pushboolean(L, value.cast<bool>());
				return 1;
			}

			if (value.isType<float>())
			{
				lua_pushnumber(L, value.cast<float>());
				return 1;
			}

			if (value.isType<double>())
			{
				lua_pushnumber(L, value.cast<double>());
				return 1;
			}

			if (value.isType<FunctionRef>())
			{
				lua_pushfunction(L, value.cast<const FunctionRef&>());
				return 1;
			}

			if (value.isType<std::string>())
			{
				lua_pushstring(L, value.cast<const std::string&>().c_str());
				return 1;
			}

			if (value.isType<G3D::Vector3>())
			{
				Vector3Bridge::pushVector3(L, value.cast<const G3D::Vector3&>());
				return 1;
			}

			if (value.isType<G3D::CoordinateFrame>())
			{
				CoordinateFrameBridge::pushCoordinateFrame(L, value.cast<const G3D::CoordinateFrame&>());
				return 1;
			}

			if (value.isType<G3D::Color3>())
			{
				Color3Bridge::pushColor3(L, value.cast<const G3D::Color3&>());
				return 1;
			}

			if (value.isType<BrickColor>())
			{
				Bridge<BrickColor, true>::pushNewObject(L, value.cast<const BrickColor&>());
				return 1;
			}

			if (value.isType<ContentId>())
			{
				lua_pushstring(L, value.cast<const ContentId&>().c_str());
				return 1;
			}

			if (value.isType<boost::shared_ptr<Instance> >())
			{
				SharedPtrBridge<Reflection::DescribedBase>::push(L, value.cast<const boost::shared_ptr<Instance>&>());
				return 1;
			}

			if (value.isType<boost::shared_ptr<Reflection::DescribedBase> >())
			{
				SharedPtrBridge<Reflection::DescribedBase>::push(L, value.cast<const boost::shared_ptr<Reflection::DescribedBase>&>());
				return 1;
			}

			if (value.isType<Reflection::ValueCollection>())
			{
				const Reflection::ValueCollection& values = value.cast<const Reflection::ValueCollection&>();
				return pushTable(values.begin(), values.end(), L);
			}

			if (value.isType<Reflection::Tuple>())
			{
				const Reflection::Tuple& tuple = value.cast<const Reflection::Tuple&>();
				int count = 0;
				for (Reflection::ValueCollection::const_iterator iter = tuple.values.begin(), end = tuple.values.end(); iter != end; ++iter)
					count += push(*iter, L);
				return count;
			}

			if (value.isType<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >())
			{
				boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > instances =
					value.cast<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >();
				if (instances)
					return pushTable(instances->begin(), instances->end(), L);

				lua_newtable(L);
				return 1;
			}

			return 0;
		}
	}
}
