// =============================================================================
// Replicator__ReplicatorReadInstanceDelete.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Replicator__ReplicatorReadInstanceDelete.cpp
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

#undef _RELEASEASSERT // 004b6d10 builds its ConstProperty without RBXASSERT(isMemberOf) (as NetworkReplicator2008StatsItem.cpp)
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
