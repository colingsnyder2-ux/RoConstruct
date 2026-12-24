// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#include "util/NativeContentProvider.h"
#include "humanoid/Humanoid2008.h"

namespace RBX
{
	Reflection::RefPropDescriptor<Humanoid, PartInstance>* forceRefPropDescriptorCtor()
	{
		return new Reflection::RefPropDescriptor<Humanoid, PartInstance>(
		    "Torso", "Data", &Humanoid::getTorso, &Humanoid::setTorso, Reflection::PropertyDescriptor::UI);
	}
}
