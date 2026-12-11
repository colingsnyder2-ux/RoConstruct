// RefPropDescriptorRefIO.cpp models the handle it passes to XmlNameValuePair::setValue as a file-local
// Local_RefIO_Handle and binds its ctor with /alternatename to InstanceHandle::InstanceHandle(Instance*) 00594e00.
// clang has no /alternatename: this name bridge constructs the real InstanceHandle (same 8-byte layout) in place.
#include <new>
#include "util/Handle.h"

namespace RBX
{
	struct Local_RefIO_Handle { void* ptr; void* count; Local_RefIO_Handle(Instance*); };
	Local_RefIO_Handle::Local_RefIO_Handle(Instance* instance)
	{
		static_assert(sizeof(InstanceHandle) == sizeof(Local_RefIO_Handle), "handle layout");
		new (this) InstanceHandle(instance);
	}
}
