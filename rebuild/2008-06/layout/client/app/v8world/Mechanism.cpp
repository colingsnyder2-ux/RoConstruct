// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "Mechanism.h"
#include "v8world/Primitive.h"
#include "v8world/Assembly.h"

namespace RBX
{
	Mechanism* Mechanism::getMechanismFromPrimitive(const Primitive* primitive)
	{
		Assembly* assembly;
		if (primitive && (assembly = primitive->getAssembly()))
			return assembly->getMechanism();
		return NULL;
	}

	bool MechanismTracker::tracking()
	{
		if (this->mechanism)
		{
			RBXASSERT(this->containedBy(this->mechanism));
			return true;
		}
		return false;
	}
}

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
