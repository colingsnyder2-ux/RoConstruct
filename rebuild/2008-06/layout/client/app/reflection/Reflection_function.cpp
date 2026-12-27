// Reflection_function.cpp
// Registers reflected function descriptors and calls a bound method taking one number.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/object.h"

namespace RBX
{
	namespace Reflection
	{
		FunctionDescriptor::FunctionDescriptor(ClassDescriptor& classDescriptor, const char* name, Security security)
		    : MemberDescriptor(classDescriptor, name, "Function"),
		      security(security)
		{
			classDescriptor.FunctionContainer::declare(this);
		}
	}
}

#pragma float_control(precise, on, push)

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
#pragma float_control(pop)
