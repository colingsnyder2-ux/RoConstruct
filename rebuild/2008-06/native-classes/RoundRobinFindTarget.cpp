// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/part-embedded /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native RBX::Network::RoundRobinPhysicsSender::findTargetPlayerCharacterMechanism 004ca040 (inactive; analog name
// after the donor Replicator::findTargetPlayerCharacterMechanism): Replicator slot 17 findTargetPlayer (friend access),
// the player's character (+0x170), its primary part (slot 0 of the PrimaryPart holder, virtual base +0x134), then
// Mechanism::getMechanismFromPrimitive 005e50c0 of the part's Primitive (+0x228). Declared in Network/PhysicsReplication.h
// (returns SimJob*); the registry row 005e50c0 is declared locally (cdecl, one argument).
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
	// SimJob analog in v8world/SimJob2008.h, not included here).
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
