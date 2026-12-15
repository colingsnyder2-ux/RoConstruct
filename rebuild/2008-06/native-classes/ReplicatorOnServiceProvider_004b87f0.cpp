// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native RBX::Network::Replicator::onServiceProvider 004b87f0 (inactive; unit Network/Replicator.cpp).
// Shape after donor tools/rbxgs Client/Network/Replicator.cpp onServiceProvider, reduced to what the 2008 binary does:
//   * for_each(containerConnections, closeReplicationItem 004ab850) 004ad9f0, map clear 004af0c0, pendingItems.clear
//     004ab890/42b390, replicationContainers.clear (vector erase 00445dc0); no Instance::onServiceProvider call.
//   * createStatsItems(find<StatsService>(newProvider)) 004b82d0 (find 00457b60, null-checked).
//   * newProvider != NULL: addReplicationContainer 004b5ed0 for create<Lighting> 004b3870 (flag true), then
//     create<StarterPackService> 004b3960, create<Workspace> 00490af0, create<JointsService> 004b3a50,
//     create<Players> 00412710 (also stored in players +0x2c70), create<Teams> 004b3b40 (flag false).
//   * newProvider == NULL: peer->DetachPlugin(this) (slot 0xec, PluginInterface at +0x2b74), peer = NULL.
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
