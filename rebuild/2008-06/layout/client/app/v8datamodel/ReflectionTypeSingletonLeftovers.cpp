// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/type.h"
#include "reflection/property.h"
#include "luafunction-threadref/script/ThreadRef.h"
#include <G3D/CoordinateFrame.h>

namespace RBX
{
	namespace Reflection
	{
		template<>
		const Type& Type::singleton<const PropertyDescriptor*>()
		{
			static Type type("Property", typeid(const PropertyDescriptor*));
			return type;
		}

		template<>
		const Type& Type::singleton<Lua::FunctionRef>()
		{
			static Type type("Function", typeid(Lua::FunctionRef));
			return type;
		}

		template<>
		const Type& Type::singleton<void>()
		{
			static Type type("void", typeid(void));
			return type;
		}

		template<>
		const Type& Type::singleton<G3D::CoordinateFrame>()
		{
			static Type type("CoordinateFrame", typeid(G3D::CoordinateFrame));
			return type;
		}
	}
}
