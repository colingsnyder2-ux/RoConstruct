// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
