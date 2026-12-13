// STOPGAP: ModelInstance::getMass (00598cc0) body so the 007f4530 reflection initializer can bind; not exact.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "v8datamodel/ModelInstance.h"

namespace RBX {
// INFERRED: 00598cc0 is `mov eax,[ecx+2c8h]; fld [eax+8Ch]; ret` (reads a float through the pointer at this+0x2c8).
// The registering BoundFuncDesc mangled name says void(), so the stopgap keeps that signature and only performs the read.
void ModelInstance::getMass()
{
	volatile float mass = *(const float*)(*(const char* const*)((const char*)this + 0x2c8) + 0x8c);
	(void)mass;
}
}
