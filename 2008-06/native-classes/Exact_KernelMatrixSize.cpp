// native-flags: /I{headers}/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Ownerless investigation ownerless:005faa90 (first candidate, smallest).
// Real owner recovered from the call chain: RBX::DataModel 00575d90 (the "physics stats" switch) does
//   mov ecx, ebx; call World::getKernel 005e9150   ; returns RBX::Kernel*
//   mov ecx, eax; call 005faa90 ; mov [esp+0x34], eax ; tail: stream the int into the UString
// and the value is streamed for the key at 0x82fea8 = "matrixSize" (the GuiBuilder::buildStatsHud2
// 'matrixSize' EquationDisplay, GuiHudBuilder2008.cpp:261). Same Kernel leaf family as numBodies
// 005faa20 (bodies num +0x4) and the 'matrixSize' block reads kernelData(+0x10):
//   mov eax,[ecx+0x10] / [eax+4]=bodies.num / [eax+0x28]=connectors.num (2008 layout: connectors
//   IndexArray at +0x24, its num at +0x28) / result = connectors.num + 6 * bodies.num.
// The mined 'S_func_006a7e30' label is the statement-order analog only; no struct from it is used.
// Method name is an INFERRED placeholder (identity tier); only the body is byte-proved.
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include <G3D/Array.h>
#include "v8kernel/Connector2008.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/KernelData2008.h"

namespace RBX
{
	// 005faa90
	int Kernel::matrixSize() const
	{
		return kernelData->connectors.size() + 6 * kernelData->bodies.size();
	}
}
