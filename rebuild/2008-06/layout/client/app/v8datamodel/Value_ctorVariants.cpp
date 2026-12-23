// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Value.h"

namespace RBX
{
	extern char sDoubleValue[]; // 0095d9f0, defined by the ValueDouble2008 unit

	template<typename ValueType, const char* ClassName>
	Value<ValueType, ClassName>::Value()
		: value()
	{
		setName("Value");
	}

	template Value<double, sDoubleValue>::Value();
}
