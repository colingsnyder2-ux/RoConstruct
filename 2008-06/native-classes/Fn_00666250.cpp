// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 00666250 RBX::floatERA::pushAndGetAverage hand-written unit (R3 manual, body from AppUnit660_2008ERA.cpp)
#include "util/ExponentialRunningAverage.h"

namespace RBX
{
	float floatERA::pushAndGetAverage(float value)
	{
		avg = (value - avg) * weight + avg;
		return avg;
	}
}
