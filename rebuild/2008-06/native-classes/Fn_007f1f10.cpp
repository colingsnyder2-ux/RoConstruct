// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
// 007f1f10 NetworkSettings prop_Test3 dynamic initializer (+ atexit 007fbdd0) as its own unit (hand-written; body from NetworkSettings.cpp)
// roc-sym: ??__Eprop_Test3@RBX@@YAXXZ
#include "Network/NetworkSettings.h"
namespace RBX
{
	static Reflection::BoundProp<bool, 1> prop_Test3("Test3", "Diagnostics", &NetworkSettings::test3, Reflection::PropertyDescriptor::STANDARD);
}
