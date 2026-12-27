// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "LuaBridge2008/LuaArguments2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "script/ThreadRef.h"

namespace RBX
{
	namespace Lua
	{
		int LuaArguments2008::push(const Reflection::Value& value, lua_State* const L)
		{
			if (value.isVoid())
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
				BrickColorBridge::pushNewObject(L, value.cast<const BrickColor&>());
				return 1;
			}
			if (value.isType<ContentId>())
			{
				lua_pushstring(L, value.cast<const ContentId&>().toString().c_str());
				return 1;
			}
			if (value.isType<boost::shared_ptr<Instance> >())
			{
				ObjectBridge::push(L, value.cast<const boost::shared_ptr<Instance> &>());
				return 1;
			}
			if (value.isType<boost::shared_ptr<Reflection::DescribedBase> >())
			{
				ObjectBridge::push(L, value.cast<const boost::shared_ptr<Reflection::DescribedBase> &>());
				return 1;
			}
			if (value.isType<Reflection::ValueCollection>())
			{
				const Reflection::ValueCollection& v = value.cast<const Reflection::ValueCollection&>();
				return pushTable(v.begin(), v.end(), L);
			}
			if (value.isType<Reflection::Tuple>())
			{
				const Reflection::Tuple& tuple = value.cast<const Reflection::Tuple&>();
				int count = 0;
				for (Reflection::ValueCollection::const_iterator it = tuple.values.begin(), end = tuple.values.end(); it != end; ++it)
					count += push(*it, L);
				return count;
			}
			if (value.isType<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >())
			{
				boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > v =
				    value.cast<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >();
				if (!v)
				{
					lua_createtable(L, 0, 0);
					return 1;
				}
				lua_createtable(L, (int)v->size(), 0);
				int i = 0;
				for (std::vector<boost::shared_ptr<Instance> >::const_iterator it = v->begin(); it != v->end(); ++it)
				{
					ObjectBridge::push(L, *it);
					lua_rawseti(L, -2, ++i);
				}
				return 1;
			}
			return 0;
		}
	} // namespace Lua
}
