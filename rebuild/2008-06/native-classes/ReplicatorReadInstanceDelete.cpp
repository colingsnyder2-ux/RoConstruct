// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_repl /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native RBX::Network::Replicator::readInstanceDelete 004b0800 (inactive). Same body as the guarded one in
// NetworkReplicator2008Items.cpp; byte-exact with the donor ScopedAssign constructor body from
// native-headers/_scratch_repl/util/scopedassign.h (core util/scopedassign.h needs the same one-line change).
#undef _RELEASEASSERT // 004b6d10 builds its ConstProperty without RBXASSERT(isMemberOf) (as NetworkReplicator2008StatsItem.cpp)
// 2008-06 native RBX::Network::Replicator item/sender rows (inactive): Replicator::ItemSender::~ItemSender 004aba60,
// Replicator::MarkerItem::write 004ae9a0, Replicator::remoteDeleteOnDisconnect 004ab960, ChangePropertyItem::write
// 004b6d10 (near miss), getPlayer 004ae860, closeConnection 004aafd0, requestCharacter 004b49e0 and the +0x2c38 map
// members (implicit ReplicationData destructor 004ab8c0). Shapes after the donor
// tools/rbxgs Client/Network/Replicator.cpp; declarations in native-headers/Network/Replicator2008.h.
#include "Network/Replicator2008.h"
#include "Network/NetworkSettings.h"
#include "Network/Players.h"
#include "util/standardout.h"
#include "RakPeerInterface.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "v8datamodel/ModelInstance.h"
#include "BitStream.h"
#include "Network/Player.h"
#include <typeinfo>
#include "v8datamodel/PartInstance.h" // PartInstance::prop_Size (deserializeValue 004b6ab0)
#include "util/scopedassign.h"
#include "v8datamodel/Camera.h" // wantReplicate 004aaf90
#include <stdexcept>
#include <boost/bind.hpp> // disconnectReplicationData 004afd00 (visitChildren instance 004ae690)

namespace RBX
{
	namespace Network
	{
		inline bool Replicator::removeFromPendingNewInstances(const Instance* instance)
		{
			bool removed = pendingNewInstances.erase(instance) != 0;
			return removed;
		}

		void Replicator::readInstanceDelete(RakNet::BitStream& stream)
		{
			Instance* instance;
			Guid::Data id;
			if (deserializeInstanceRef(stream, instance, id))
			{
				boost::shared_ptr<Instance> hold = shared_from(instance);

				if (NetworkSettings::singleton().printInstances)
				{
					StandardOut::singleton()->print(MESSAGE_INFO, "Replication: ~%s:%d << %s",
						instance ? instance->getClassName().c_str() : "NULL",
						id.readableString(4).c_str(),
						remotePlayerId.ToString(true));
				}

				if (disconnectReplicationData(hold))
				{
					removeFromPendingNewInstances(instance);

					ScopedAssign<Instance*> assign(removingInstance, instance);
					instance->setParent(NULL);
				}
			}
			else if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Replication ~??? << %s", remotePlayerId.ToString(true));
			}

			resolvePendingBindings(NULL, id);
		}
	}
}
