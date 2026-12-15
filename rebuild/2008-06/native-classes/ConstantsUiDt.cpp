// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// RBX::Constants::uiDt 006492f0 (`fld [0082d634]; ret`, constant 0.033333335 = 1/30): the UI step time (30 Hz).
// INFERRED: the written form 1/30 (the exe holds only the folded float). Same shape as ConstantsKernelDt.cpp.
#include "v8kernel/Constants.h"

namespace RBX
{
	const float Constants::uiDt()
	{
		return 1.0f / 30.0f;
	}
}
