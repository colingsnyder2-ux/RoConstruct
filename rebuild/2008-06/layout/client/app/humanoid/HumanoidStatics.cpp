// =============================================================================
// Humanoid__HumanoidStatics2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/Humanoid__HumanoidStatics2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
