// Reflection_function.cpp
// Registers reflected function descriptors; the argument tuple's copy and destruction.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/reflection.h"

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

		Tuple::Tuple(const Tuple& other) : values(other.values) {}

		Tuple::~Tuple() {}
	}
}
