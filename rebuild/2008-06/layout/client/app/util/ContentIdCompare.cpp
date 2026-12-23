// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "util/ContentProvider.h"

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
