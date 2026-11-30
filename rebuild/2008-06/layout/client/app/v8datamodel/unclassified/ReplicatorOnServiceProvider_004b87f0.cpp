// =============================================================================
// ReplicatorOnServiceProvider_004b87f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/unclassified/ReplicatorOnServiceProvider_004b87f0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the order/flag pairing and the name addReplicationContainer come from the disassembly only.
#define NATIVE_REPLICATOR_NO_STATS_ITEM // Workspace.h brings v8datamodel/Stats.h (redefines Stats::Item)
#include "Network/Replicator2008.h"
#include "Network/Players.h"
#include "v8tree/Service.h"
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/JointsService.h"
#include "v8datamodel/Teams.h"
#include "RakPeerInterface.h"
#include <algorithm>
#include <boost/bind.hpp>

namespace RBX
{
	namespace Network
	{
		void Replicator::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			std::for_each(containerConnections.begin(), containerConnections.end(), boost::bind(closeReplicationItem, _1));
			containerConnections.clear();
			pendingItems.clear();
			replicationContainers.clear();

			createStatsItems(ServiceProvider::find<Stats::StatsService>(newProvider));

			if (newProvider)
			{
				Instance* lighting = newProvider->create<Lighting>();
				addReplicationContainer(lighting, true);
				Instance* starterPack = newProvider->create<StarterPackService>();
				addReplicationContainer(starterPack, false);
				Instance* workspace = newProvider->create<Workspace>();
				addReplicationContainer(workspace, false);
				Instance* joints = newProvider->create<JointsService>();
				addReplicationContainer(joints, false);
				Players* newPlayers = newProvider->create<Players>();
				players = newPlayers;
				addReplicationContainer(newPlayers, false);
				Instance* teams = newProvider->create<Teams>();
				addReplicationContainer(teams, false);
			}
			else if (peer)
			{
				peer->DetachPlugin(this);
				peer = NULL;
			}
		}
	}
}
