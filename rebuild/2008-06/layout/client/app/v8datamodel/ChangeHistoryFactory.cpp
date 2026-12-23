// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/ChangeHistoryService.h"

namespace RBX { extern char sChangeHistoryService[]; }
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

namespace RBX
{
	template<> Reflection::ClassDescriptor& Reflection::Described<ChangeHistoryService, sChangeHistoryService,
		FactoryProduct<ChangeHistoryService, Instance, sChangeHistoryService> >::classDescriptor() {
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), RBX::sChangeHistoryService);
		return descriptor;
	}
	// The DescribedCreatable(Arg0Type) template body is defined inline in reflection/reflection.h.
	template DescribedCreatable<ChangeHistoryService,Instance,sChangeHistoryService>::DescribedCreatable(const char*);
}
