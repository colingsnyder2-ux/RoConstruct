// Type.cpp
// Reflection type singletons, signature descriptors and global class and property registries.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/property.h"
#include "luafunction-threadref/script/ThreadRef.h"
#include "CPropGrid.h"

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

		Value::Value() : _type(&Type::singleton<void>()) {}

		SignatureDescriptor::SignatureDescriptor() : resultType(&Type::singleton<void>()) {}

		void SignatureDescriptor::addArgument(const Name& name, const Type& type, const Value& defaultValue)
		{
			Item item = {&name, &type, defaultValue};
			arguments.push_back(item);
		}
	}
}

inline CPropGrid::Item::Item(const RBX::Reflection::PropertyDescriptor* descriptor, CPropGrid* owner) : grid(owner)
{
	addClass(&descriptor->owner);
}

namespace boost
{
	void __cdecl call_once(void(__cdecl* func)(), long& flag);
}

namespace RBX
{
	namespace Reflection
	{
		long propertyRegistryOnce;     // 00971004
		static long classRegistryOnce; // 00974cb4

		static std::vector<ClassDescriptor*>& classStorage()
		{
			static std::vector<ClassDescriptor*> all;
			return all;
		}

		static void __cdecl initClassRegistry()
		{
			classStorage();
		}

		std::vector<ClassDescriptor*>& allClassDescriptors()
		{
			boost::call_once(&initClassRegistry, classRegistryOnce);
			return classStorage();
		}

		std::vector<PropertyDescriptor*>& allPropertyDescriptors()
		{
			static std::vector<PropertyDescriptor*> all;
			return all;
		}

		void initPropertyRegistry()
		{
			allPropertyDescriptors();
		}
}
}
