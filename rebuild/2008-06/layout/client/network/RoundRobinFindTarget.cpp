// =============================================================================
// RoundRobinFindTarget.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/RoundRobinFindTarget.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#define NATIVE_PRIMITIVE_NATIVE_BODY
#define NATIVE_CLUMP_DECL
#define NATIVE_REPLICATOR_NO_STATS_ITEM
#include "Network/PhysicsReplication.h"
#include "Network/Replicator2008.h"
#include "Network/Player.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"

namespace RBX
{
	class Primitive;
	// INFERRED: 005e50c0 ?getMechanismFromPrimitive@Mechanism@RBX@@SAPAV12@PBVPrimitive@2@@Z (static; the 2008 Mechanism is the
	SimJob* getMechanismFromPrimitive_005e50c0(const Primitive* primitive);

	namespace Network
	{
		SimJob* RoundRobinPhysicsSender::findTargetPlayerCharacterMechanism()
		{
			Player* player = replicator->findTargetPlayer();
			if (player && player->getCharacter())
			{
				PartInstance* part = player->getCharacter()->getPrimaryPart();
				if (part)
					return getMechanismFromPrimitive_005e50c0(part->getPrimitive());
			}
			return NULL;
		}
	}
}
