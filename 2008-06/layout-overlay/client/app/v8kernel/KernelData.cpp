// native-flags: /I{headers}/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /U_RELEASEASSERT
// 2008-06 native RBX::KernelData destructor 005fa970 (inactive); layout and evidence in native-headers/v8kernel/KernelData2008.h:
// the five G3D::Array members are destroyed in reverse order (alignedFree 00507d20 on the data, then the triple zeroed).
// The destructor is out of line (called by ~Kernel 005faca0 before operator delete).
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include <G3D/Array.h>
#include "v8kernel/Connector2008.h"
#include "v8kernel/KernelData2008.h"

namespace RBX
{
	// 005fb5f0 (out of line; Kernel(IStage*) 005fb650 calls it after `new` 0x3c): the five arrays zeroed. The donor 0x30
	// inline ctor (V8kernelMiscA) left +0x30 connectors2ndPass uninitialized: heap corruption in insertConnector2ndPass.
	KernelData::KernelData()
	{
	}

	KernelData::~KernelData()
	{
	}
}
