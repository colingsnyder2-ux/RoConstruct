// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: symbol name matches the existing unresolved reference ?getMechanismFromPrimitive_005e50c0@RBX@@YAPAVSimJob@1@PBVPrimitive@1@@Z
#include "v8world/Primitive2008.h"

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
