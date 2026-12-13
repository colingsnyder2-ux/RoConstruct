// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
// 00638380 RBX::Value<double,sDoubleValue>::Value hand-written unit (R3 manual, body from ValueDouble2008.cpp)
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
