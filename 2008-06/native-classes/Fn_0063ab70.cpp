// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
// 0063ab70 hand-written: RBX::Value<double, sDoubleValue>::onValueChanged (body from ValueDouble2008.cpp).
#include "v8datamodel/Value.h"

namespace RBX
{
	void Value<double, sDoubleValue>::onValueChanged(const Reflection::PropertyDescriptor&)
	{
		desc_ValueChanged.fire(this, value);
	}
}
