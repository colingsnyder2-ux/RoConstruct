// native-flags: /I{headers}/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /U_RELEASEASSERT
// 2008-06 native RBX::Kernel::insertConnector2ndPass 005fad50 / removeConnector2ndPass 005fad80 (thiscall `ret 4`): fastAppend /
// fastRemove on KernelData::connectors2ndPass (+0x30; Connector::getKernelIndex 005fa610 out of line). Same unit and flags as
// KernelStep.cpp (siblings insertConnector 005fb160 / removeConnector 005fb1f0).
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include <G3D/Array.h>
#include "v8kernel/Connector2008.h"
#include "v8kernel/Constants.h"
#include "util/Profiling.h"
#include "util/Math.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/KernelData2008.h"

namespace RBX
{
	void Kernel::insertConnector2ndPass(Connector* c)
	{
		kernelData->connectors2ndPass.fastAppend(c);
	}

	void Kernel::removeConnector2ndPass(Connector* c)
	{
		kernelData->connectors2ndPass.fastRemove(c);
	}
}
