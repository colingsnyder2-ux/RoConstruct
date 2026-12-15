// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// Value<double, sDoubleValue>::defaultValue: the layout Value.cpp object references it (fld qword ptr [defaultValue] in the Value<double> constructor)
// but nothing defined it (abs-0 -> access violation on every NumberValue construction, e.g. the Insert dialog's per-class temp). Zero, like the int/bool/Vector3 defaults.
#include "v8datamodel/Value.h"
#include "util/Object.h"
namespace RBX
{
	extern char sDoubleValue[];
	template<> const double Value<double, sDoubleValue>::defaultValue = 0.0;
}
