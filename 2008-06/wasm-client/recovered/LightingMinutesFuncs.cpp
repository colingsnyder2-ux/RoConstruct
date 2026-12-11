// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 RBX::Lighting "GetMinutesAfterMidnight" / "SetMinutesAfterMidnight" (companion of native-classes/Lighting2008.cpp,
// which defines setMinutesAfterMidnight 005e26e0 but not the getter or the two function descriptors).
//   getMinutesAfterMidnight 005e0610: timeOfDay (+0x268 ticks) __alldiv 1000 (total_milliseconds), fild, fmul 1/60000.0
//     (0083dc60; the /fp:fast reciprocal of a division by 60000.0).
//   BoundFuncDesc<Lighting, double(), 0> 0097aa90, initializer 007f6ae0: ctor 005e1780 (getter 005e0610,
//     "GetMinutesAfterMidnight" 0083dfac, security 0 NeedTrustedCaller).
//   BoundFuncDesc<Lighting, void(double), 1> 0097a938, initializer 007f6b10: ctor 005e18c0 (setter 005e26e0,
//     "SetMinutesAfterMidnight" 0083dfc4, argument "minutes" 0083dfdc, security 0 NeedTrustedCaller).
#include "v8datamodel/Lighting2008.h"

namespace RBX
{
	double Lighting::getMinutesAfterMidnight()
	{
		return timeOfDay.total_milliseconds() / 60000.0;
	}

	static Reflection::BoundFuncDesc<Lighting, double(), 0> func_getMinutesAfterMidnight(
		&Lighting::getMinutesAfterMidnight, "GetMinutesAfterMidnight", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Lighting, void(double), 1> func_setMinutesAfterMidnight(
		&Lighting::setMinutesAfterMidnight, "SetMinutesAfterMidnight", "minutes", Reflection::FunctionDescriptor::NeedTrustedCaller);
}
