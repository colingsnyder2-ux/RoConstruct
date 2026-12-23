// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#include "util/NativeContentProvider.h"

namespace RBX
{
	ContentRequest::ContentRequest(const ContentRequest& other) : id(other.id), callbacks(other.callbacks) {}

	ContentRequest::ContentRequest() {}

}
