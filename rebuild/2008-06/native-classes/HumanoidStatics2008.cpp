// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native RBX::Humanoid statics: modelIsCharacter 005d9a20 (null test, dynamic_cast<ModelInstance*>, tail-jump to
// ModelInstance::getHumanoid 005d8690) and getLocalHumanoidFromContext 005d9bb0 (findLocalCharacter 0049aca0 first).
#include "humanoid/Humanoid2008.h"
#include "util/Object.h"
#include "v8datamodel/ModelInstance.h"
#include "Network/Players.h"

namespace RBX
{
	Humanoid* Humanoid::modelIsCharacter(const Instance* testModel)
	{
		if (testModel)
			if (const ModelInstance* model = dynamic_cast<const ModelInstance*>(testModel))
				return model->findModifierOfType<Humanoid>();
		return NULL;
	}

	Humanoid* Humanoid::getLocalHumanoidFromContext(const Instance* context)
	{
		if (ModelInstance* character = Network::Players::findLocalCharacter(context))
			if (ModelInstance* model = dynamic_cast<ModelInstance*>(static_cast<Instance*>(character)))
				return model->findModifierOfType<Humanoid>();
		return NULL;
	}
}
