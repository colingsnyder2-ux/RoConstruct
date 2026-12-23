// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <algorithm>
#include <stdio.h>
#include <string>
#include "util/Guid.h"
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

extern const char pageFormat[];

namespace RBX
{
	// INFERRED: the scope prefix is name.substr(min(3, size), min(scopeLength, 32)); buffer size from the frame (char buf[64]).
	std::string Guid::Data::readableString(int scopeLength) const
	{
		char buf[64];
		if (scopeLength > 0)
		{
			std::string prefix = scope->name;
			prefix = prefix.substr(std::min<std::string::size_type>(3, prefix.size()), std::min(scopeLength, 32));
			sprintf(buf, "%s_%d", prefix.c_str(), index);
		}
		else
			sprintf(buf, pageFormat, index);
		return buf;
	}
}
#pragma comment(linker, "/alternatename:?pageFormat@@3QBDB=??_C@_02DPKJAMEF@?$CFd?$AA@")
