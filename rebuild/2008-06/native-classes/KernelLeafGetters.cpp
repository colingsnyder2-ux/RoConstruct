// native-flags: /I{headers}/variants/reg /I{headers}/variants/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /U_RELEASEASSERT
// 2008-06 native RBX::Kernel leaf getters numLeafBodies 005faa30 and totalKineticEnergy 00575040. Same header setup as
// KernelStep.cpp; declarations come from the scratch copy _scratch_reg/v8kernel/Kernel2008.h.
// INFERRED: 005faa30 reads kernelData +0x10 = leafBodies.num (leafBodies +0xc), the 'numLeafBodies' stat; Kernel2008.h's
// numPoints (same address) is that same body. bodyKineticEnergy is NOT folded with totalKineticEnergy (different bodies).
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
	int Kernel::numLeafBodies() const
	{
		return kernelData->leafBodies.size();
	}

	// 00575040: 'energyTotal' stat.
	float Kernel::totalKineticEnergy() const
	{
		return connectorSpringEnergy() + bodyKineticEnergy();
	}
}
