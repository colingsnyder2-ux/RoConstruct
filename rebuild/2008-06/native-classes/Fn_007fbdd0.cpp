// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
// 007fbdd0 NetworkSettings prop_Test3 atexit destructor, same unit as 007f1f10 (hand-written)
// roc-sym: ??__Fprop_Test3@RBX@@YAXXZ
#include "Network/NetworkSettings.h"
namespace RBX
{
	static Reflection::BoundProp<bool, 1> prop_Test3("Test3", "Diagnostics", &NetworkSettings::test3, Reflection::PropertyDescriptor::STANDARD);
}
