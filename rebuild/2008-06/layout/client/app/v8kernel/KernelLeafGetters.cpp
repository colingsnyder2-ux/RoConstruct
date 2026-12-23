// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: 005faa30 reads kernelData +0x10 = leafBodies.num (leafBodies +0xc), the 'numLeafBodies' stat; Kernel2008.h's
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

	float Kernel::totalKineticEnergy() const
	{
		return connectorSpringEnergy() + bodyKineticEnergy();
	}
}
