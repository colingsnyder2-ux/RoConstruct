// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppUnit55CContentTemplates.impl.h"
#include "util/ContentProvider.h"

struct __declspec(novtable) Thunk_00561320
    : std::_Tree<class std::_Tmap_traits<class RBX::ContentId, struct RBX::ContentProvider::CachedContent,
          struct std::less<class RBX::ContentId>,
          class std::allocator<
              struct std::pair<class RBX::ContentId const, struct RBX::ContentProvider::CachedContent> >,
          0> >
{
	~Thunk_00561320();
};

Thunk_00561320::~Thunk_00561320() {}

namespace RBX
{
	bool operator!=(const ContentId& a, const ContentId& b)
	{
		return a.toString() != b.toString();
	}

	// INFERRED: no exe function exists for ContentId operator== (the neighbours < 0055bd50 and != 0055bd60 are the only out-of-line
	bool operator==(const ContentId& a, const ContentId& b)
	{
		return a.toString() == b.toString();
	}
}
