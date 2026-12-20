// native-flags: /I{headers}/variants/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /U_RELEASEASSERT
// Ownerless investigation ownerless:005e86a0, independent candidate 005faed0.
// The target's this pointer is KernelData, not Kernel: append receives this+0xc and the assigned index comes
// from this+0x10, exactly KernelData2008.h's leafBodies data/size. Body2008.h independently identifies +0x1c/+0x20
// as children data/size, +0x8 as numConnectors and +0x4 as leafBodyIndex. The callee is Array<Body*>::append 005fabc0.
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include <G3D/Array.h>
#include "v8kernel/Connector2008.h"
#include "v8kernel/Constants.h" // INFERRED: same include set as KernelStep.cpp (avoids a cl.exe ICE seen without it)
#include "util/Profiling.h"
#include "util/Math.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/KernelData2008.h"

namespace RBX
{
	// INFERRED: addLeafBodies is the analog name already attached to the binary-proved leafBodyIndex evidence.
	void KernelData::addLeafBodies(Body* body)
	{
		for (int i = 0; i < body->numChildren(); ++i)
		{
			Body* child = body->getChild(i);
			if (child->numConnectors > 0)
			{
				// INFERRED: the local-pointer/entry form ICEs VC9 (cl.exe internal compiler error); direct member call is equivalent.
				child->leafBodyIndex = leafBodies.size();
				leafBodies.fastAppend(child); // INFERRED: append() ICEs VC9 here; KernelStep.cpp uses fastAppend (005fabc0 is its out-of-line form)
			}
			addLeafBodies(child);
		}
	}
}
