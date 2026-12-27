// ListClear.cpp
// Declares the content request record and instantiates clearing a list of them.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <list>
#include <vector>
#include "util/ContentId.h"
#include "util/ContentRequest.h"

namespace RBX
{
	struct ContentRequest // INFERRED: 0x38 bytes, member layout as util/ContentProvider.h; destructor implicit
	{
		ContentId id;
		std::vector<RequestCallback> callbacks;

		bool operator==(const ContentId& other) const { return id.toString() == other.toString(); }

		ContentRequest(const ContentRequest&);
		ContentRequest();
	};
}

template void std::list<RBX::ContentRequest, std::allocator<RBX::ContentRequest> >::clear(void);
