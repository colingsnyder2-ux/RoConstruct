// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "util/NativeContentProvider.h"

namespace RBX
{
	ContentRequest::ContentRequest(const ContentRequest& other)
		: id(other.id),
		callbacks(other.callbacks)
	{
	}

	ContentRequest::ContentRequest()
	{
	}

}
