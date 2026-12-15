// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// RBX::Constants::kernelDt 00649310 (`fld [00845c68]; ret`, constant 2.1929825e-4 = 1/4560): the kernel step time, folded
// at compile time from the step-rate constants. INFERRED: the written form 1/4560 (the exe holds only the folded float).
#include "v8kernel/Constants.h"

namespace RBX
{
	const float Constants::kernelDt()
	{
		return 1.0f / 4560.0f;
	}
}
