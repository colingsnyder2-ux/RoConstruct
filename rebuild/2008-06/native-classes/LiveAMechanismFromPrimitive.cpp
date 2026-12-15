// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 005e50c0 (v8world/Mechanism.cpp Mechanism::getMechanismFromPrimitive): `primitive ? (a = primitive->getAssembly()) ?
// a->+0x40 : 0 : 0`. The +0x40 getter is 005e6110 (Clump SimJob back-link, native-headers/v8world/AssemblyLayout.h).
// INFERRED: symbol name matches the existing unresolved reference ?getMechanismFromPrimitive_005e50c0@RBX@@YAPAVSimJob@1@PBVPrimitive@1@@Z
// (a free function returning SimJob*; the 2008 exe has no RTTI for a Mechanism class, see AssemblyLayout.h).
#include "v8world/Primitive.h"

namespace RBX
{
	class SimJob;
	class Assembly;
	SimJob* getMechanismFromPrimitive_005e50c0(const Primitive* primitive)
	{
		Assembly* assembly;
		if (primitive && (assembly = primitive->getAssembly()))
			return *(SimJob**)((char*)assembly + 0x40); // INFERRED: 005e6110 `mov eax, [ecx+0x40]`
		return 0;
	}
}
