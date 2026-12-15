// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: RBX::Reflection::Value::sub_005641e0 (placeholder name for 005641e0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/type.h"

double RBX::Reflection::Value::sub_005641e0() const
{
	if (isType<double>())
		return boost::any_cast<double&>(const_cast<boost::any&>(value));

	Value temporary(*this);
	return temporary.convert<double>();
}
