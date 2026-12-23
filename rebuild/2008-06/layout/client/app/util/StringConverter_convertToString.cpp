// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <limits>
#include <stdio.h>
#include "util/Utilities.h"

namespace RBX
{
	template<>
	std::string StringConverter<float>::convertToString(const float& value)
	{
		volatile int state = 0;
		char buffer[32];
		if (std::numeric_limits<float>::infinity() == value)
			return "INF";
		if (-std::numeric_limits<float>::infinity() == value)
			return "-INF";
		if (!(value < 0.0f || value >= 0.0f))
			return "NAN";
		_snprintf(buffer, 32, "%.9g", value);
		return buffer;
	}
}
