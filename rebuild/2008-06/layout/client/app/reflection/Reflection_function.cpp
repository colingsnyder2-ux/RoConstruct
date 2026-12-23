// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/function.h"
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
