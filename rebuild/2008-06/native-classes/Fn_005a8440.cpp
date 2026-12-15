// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 005a8440 RBX::Guid::Data::readableString as its own unit (hand-written; no source existed; formats "%s_%d" 00834348 / "%d" 008135d0)
#include <algorithm>
#include <stdio.h>
#include <string>
#include "util/Guid.h"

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
			sprintf(buf, "%d", index);
		return buf;
	}
}
