// native-flags: /O2 /Ob0 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
// Out-of-line RefPropDescriptor<Humanoid, PartInstance> constructor instance 005da4e0 (called by the four reference-property
// initializers 007f6314/6374/63d4/6434: Torso, LeftLeg, RightLeg, WalkToPart). It is a member template, so no explicit
// instantiation emits it; /Ob0 plus a never-called function that constructs one keeps the out-of-line copy (same trick as
// HumanoidMaxHealthProp.cpp for 005da980). Includes copied from Humanoid2008Parts.cpp (donor Connector selection).
#include "util/NativeContentProvider.h"
#include "v8datamodel/PartInstance.h"
#include "humanoid/Humanoid2008.h"
#include "util/Object.h"

namespace RBX
{
	Reflection::RefPropDescriptor<Humanoid, PartInstance>* forceRefPropDescriptorCtor()
	{
		return new Reflection::RefPropDescriptor<Humanoid, PartInstance>("Torso", "Data", &Humanoid::getTorso, &Humanoid::setTorso,
		                                                                 Reflection::PropertyDescriptor::UI);
	}
}
