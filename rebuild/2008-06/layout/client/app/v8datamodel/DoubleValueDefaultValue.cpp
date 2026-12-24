// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Value.h"
#include "util/Object.h"

namespace RBX
{
	extern char sDoubleValue[];
	template<>
	const double Value<double, sDoubleValue>::defaultValue = 0.0;
}
