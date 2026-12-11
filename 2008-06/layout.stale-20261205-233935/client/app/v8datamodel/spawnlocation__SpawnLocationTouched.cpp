// =============================================================================
// spawnlocation__SpawnLocationTouched.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/spawnlocation__SpawnLocationTouched.cpp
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

#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/SpawnerService.h"
#include "humanoid/Humanoid.h"
#include "Network/Players.h"
#include "Network/Player.h"
#include <boost/bind.hpp>

namespace RBX
{
	// directly (INFERRED: openrbx calls getTeamColor(), which the original unit inlines; it is out of line here),
	void SpawnLocation::onEvent_spawnerTouched(boost::shared_ptr<Instance> other)
	{
		if (!allowTeamChangeOnTouch)
			return;

		Instance* character = other->getParent();
		if (character && Humanoid::modelIsCharacter(character))
		{
			Network::Player* player = Network::Players::getPlayerFromCharacter(character);
			if (player)
			{
				player->setTeamColor(teamColor);
				player->setNeutral(neutral);
			}
		}
	}

	void SpawnLocation::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider == NULL)
		{
			spawnerTouched = PartInstance::event_Touched.connect(this, boost::bind(&SpawnLocation::onEvent_spawnerTouched, this, _1), 10);

			SpawnerService* spawnerService = newProvider ? newProvider->create<SpawnerService>() : NULL;
			spawnerService->RegisterSpawner(this);
		}

		if (newProvider == NULL)
		{
			spawnerTouched.disconnect();

			SpawnerService* spawnerService = oldProvider ? oldProvider->find<SpawnerService>() : NULL;
			spawnerService->UnregisterSpawner(this);
		}
	}
}
