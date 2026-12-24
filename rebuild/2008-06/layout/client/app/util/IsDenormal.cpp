// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: isNanInfOrDenormal (name for 005dd820 chosen from the function's behavior)
#include "util/Name.h"
#include "util/Math.h"

namespace RBX
{
	inline bool sub_isDenormal(float value)
	{
		unsigned int bits = *reinterpret_cast<unsigned int*>(&value);
		return (bits & 0x7f800000u) == 0 && (bits & 0x007fffffu) != 0;
	}

#pragma float_control(precise, off, push)

	int __cdecl isNanInfOrDenormal(float value)
	{
		if (Math::isNanInfDenorm(value) || sub_isDenormal(value))
			return 1;
		return 0;
	}

#pragma float_control(pop)

}
