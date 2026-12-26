// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/property.h"
#include "luafunction-threadref/script/ThreadRef.h"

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

// ---- Type.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CPropGrid.h"
#include "reflection/object.h"
#include <vector>

namespace RBX
{
	namespace Reflection
	{
		Value::Value() : _type(&Type::singleton<void>()) {}

		SignatureDescriptor::SignatureDescriptor() : resultType(&Type::singleton<void>()) {}
	}
}

// INFERRED: operator-new-like allocator, called with one dword (size 4).
// INFERRED: std::list<boost::signals::connection>::_Buynode, thiscall on the object.
extern "C" void* __fastcall fn_0041a800(void* self, int unusedEdx);

struct Node4
{
	void* owner;
};

struct Fn594ae0Obj
{
	Node4* node;    // +0x00
	int pad[4];     // INFERRED: untouched by this ctor
	void* listNode; // +0x14
	int field18;    // +0x18
};

struct Fn594ae0Holder
{
	Fn594ae0Obj* ctor();
};

extern "C" Fn594ae0Obj* __fastcall fn_00594ae0(Fn594ae0Obj* self, int unusedEdx)
{
	Node4* n = (Node4*)::operator new(4);
	if (n)
		n->owner = self;
	self->node = n;
	self->listNode = fn_0041a800(self, 0);
	self->field18 = 0;
	return self;
}

inline CPropGrid::Item::Item(const RBX::Reflection::PropertyDescriptor* descriptor, CPropGrid* owner) : grid(owner)
{
	addClass(&descriptor->owner);
}

template class std::_Vector_const_iterator<RBX::Reflection::ClassDescriptor const*,
    std::allocator<RBX::Reflection::ClassDescriptor const*> >;
template class std::_Vector_iterator<RBX::Reflection::ClassDescriptor const*,
    std::allocator<RBX::Reflection::ClassDescriptor const*> >;
template class std::vector<RBX::Reflection::ClassDescriptor const*,
    std::allocator<RBX::Reflection::ClassDescriptor const*> >;

template class boost::_bi::value<CPropGrid::Item*>;
template class boost::_mfi::mf1<void, CPropGrid::Item, RBX::Reflection::ClassDescriptor const*>;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Reflection::ClassDescriptor const*> >;

namespace boost
{
	void __cdecl call_once(void(__cdecl* func)(), long& flag);
}

namespace RBX
{
	namespace Reflection
	{
		class ClassDescriptor;
		class PropertyDescriptor;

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
