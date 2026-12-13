// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// hand-written 00561850 std::list<RBX::ContentRequest>::clear(): the original expands an implicit ~ContentRequest inline (vector dtor, then ContentId), so this unit declares ContentRequest without the header's out-of-line destructor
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

template void std::list<RBX::ContentRequest,std::allocator<RBX::ContentRequest> >::clear(void);
