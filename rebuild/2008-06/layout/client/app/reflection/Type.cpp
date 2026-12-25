// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CPropGrid.h"
#include "reflection/object.h"
#include "reflection/type.h"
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

// ---- merged from ReflectedTupleCall.cpp ----
namespace RBX
{
	namespace Reflection
	{
		struct Tuple : std::vector<Value>
		{
		};
	}
}
struct __multiple_inheritance Object;

struct Descriptor
{
	char prefix[56];
	RBX::Reflection::Tuple (Object::*method)(double);
	void call(Object*, RBX::Reflection::Value&, RBX::Reflection::Value&) const;
};

void Descriptor::call(Object* o, RBX::Reflection::Value& result, RBX::Reflection::Value& arg) const
{
	result = (o->*method)(arg.convert<double>());
}

// ---- merged from MetadataClassNames.cpp ----
namespace RBX
{
	namespace Network
	{
		extern const char* const sPlayer = "Player";
	}

	namespace Metadata
	{
		extern const char* const sReflection = "Reflection";
	}

	namespace Reflection
	{
		namespace Metadata
		{
			extern const char* const sClass = "Class";
			extern const char* const sClasses = "Classes";
			extern const char* const sEvents = "Events";
			extern const char* const sFunctions = "Functions";
			extern const char* const sMember = "Member";
			extern const char* const sProperties = "Properties";
		}
	}
}

extern const char* const sAuthoringSettings = "AuthoringSettings";

// ---- merged from ReflectionRegistry.cpp ----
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
