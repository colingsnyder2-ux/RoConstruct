// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /U_RELEASEASSERT
// 00583570 ModelInstance::getCameraIgnorePrimitives: collectPrimitives 0060f340, then the character's
// ICharacterSubject (+0x14c of Humanoid, from Humanoid::modelIsCharacter 005d9a20) getIgnorePrims (vtable slot 7) adds its own.
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/ModelInstance.h"

namespace RBX
{
	void collectPrimitives(const Instance* object, std::vector<Primitive*>& output); // 0060f340

	void ModelInstance::getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives)
	{
		collectPrimitives(this, reinterpret_cast<std::vector<Primitive*>&>(primitives));
		if (Humanoid* humanoid = Humanoid::modelIsCharacter(this))
			static_cast<ICharacterSubject*>(humanoid)->getIgnorePrims(primitives);
	}
}
