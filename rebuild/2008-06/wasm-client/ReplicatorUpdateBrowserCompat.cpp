// Browser copy of native-classes/ReplicatorUpdate2008.cpp (Replicator::Update 004b1240, sendItems 004b0a80), one change:
// the data packet id byte. The native unit writes 0x4d, but the 2008 exe dispatches 0x4d to the dictionary receiver
// (004b8d6a -> 004b1710) and 0x4e to Replicator::receiveData 004b8b60 (jump table 004b90d4/004b90f8 in Replicator::OnReceive
// 004b8c20, read from clients/2008-06/Roblox.exe), and ReplicatorOnReceive2008.cpp follows the exe (ID_DATA = 0x4e). With 0x4d
// every item batch reached the dictionary reader. Remove this copy when the native unit writes 0x4e.
// Update also carries the physics half of 004b1240 (src/2008-06/004b1240.cpp, draft native-classes/ReplicatorUpdate_004b1240.cpp),
// which native-classes/ReplicatorUpdate2008.cpp omits: without it no peer ever sent or applied physics, so each peer simulated
// the characters from the replicated Humanoid walk properties alone and the server's copy drifted tens of studs from the client's
// (multiplayer bombs exploding away from the player). 2008-06 is server-authoritative: only Server::ClientProxy::onSentMarker
// 004a1570 sets sendPhysicsEnabled (+0x2cd0; no other writer in src/2008-06), so the server sends physics and the client only
// steps its receiver, which plays the server's samples of its own character too (interval 0, InterpolatingPhysicsReceiver 004c8150).
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source /U_RELEASEASSERT
// 2008-06 native RBX::Network::Replicator::Update (004b1240) and Replicator::sendItems (004b0a80).
#include "Network/Replicator2008.h"
#include "Network/NetworkSettings.h"
#include "RakPeerInterface.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "BitStream.h"
#include "util/standardout.h"
#include "Network/Players.h"
#include "Network/ClientProxy2008.h"
#include "G3D/System.h"
#include "util/Profiling.h"
#include "RakNetStatistics.h"
#include "GetTime.h"
#include <emscripten.h>

EM_JS(int, rbx_browser_replication_ready, (), {
	return Module.rbxInitialReplicationReady ? 1 : 0;
});

namespace RBX
{
	namespace Network
	{
		void Replicator::NewInstanceItem::write(RakNet::BitStream& bitStream)
		{
			if (replicator.pendingNewInstances.erase(instance.get()) == 0)
				return;

			Item::writeItemType(bitStream, Item::ItemTypeNew);
			replicator.serializeId(bitStream, instance.get());
			if (NetworkSettings::singleton().printInstances)
				// INFERRED: guid registered inside the argument list as in ChangePropertyItem::write 004b6d10 (0049bba0)
				StandardOut::singleton()->print(MESSAGE_INFO, "Replication: %s:%s >> %s",
					instance->getClassName().c_str(),
					instance->getGuid().readableString(4).c_str(),
					replicator.remotePlayerId.ToString(true));
			replicator.classNames.send(bitStream, &instance->getDescriptor());
			bool deleteOnDisconnect = replicator.remoteDeleteOnDisconnect(instance.get());
			bitStream << deleteOnDisconnect;
			replicator.writeProperties(instance.get(), bitStream);
			Reflection::ConstProperty parentProp(Instance::propParent, instance.get());
			replicator.serializeValue(parentProp, false, bitStream);
		}

		bool Replicator::sendItems()
		{
			if (!canSendItems())
				return false;

			const int maxBytes = 1000;
			RakNet::BitStream bitStream;
			bool sentAny = false;

			while (!pendingItems.empty())
			{
				if (bitStream.GetNumberOfBytesUsed() >= maxBytes)
					break;

				boost::shared_ptr<Item> item = pendingItems.front();
				if (item)
				{
					if (bitStream.GetNumberOfBitsUsed() == 0)
						bitStream << (unsigned char)0x4e; // ID_DATA: browser fix, see header comment
					item->write(bitStream);
					sentAny = true;
				}
				pendingItems.pop_front();
			}

			if (bitStream.GetNumberOfBitsUsed() > 0)
			{
				Item::writeItemType(bitStream, Item::ItemTypeEnd);
				peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, remotePlayerId, false);
			}

			return sentAny;
		}

		void Replicator::Update(RakPeerInterface* peer)
		{
			PluginInterface::Update(peer);
			if (!getParent())
				return;

			G3D::RealTime t = G3D::System::getLocalTime();
			float sendRate = NetworkSettings::singleton().sendRate;
			if (sendRate <= 0.0f) sendRate = 30.0f;
			if (1.0f / sendRate + lastSendTime >= t)
				return;

			// Browser: the 2008 network thread called Update far more often than the 30 Hz step that pumps RakNet here, so one
			// packet per call capped replication at ~30 packets/s instead of SendRate (90). Send the packets SendRate allows for
			// the time elapsed (at most 6 per call), so the place stream runs at the 2008 rate.
			int packets = (int)((t - lastSendTime) * sendRate);
			if (packets < 1 || lastSendTime <= 0) packets = 1;
			if (packets > 6) packets = 6;

			// 004b1240: physicsSender->step under Marks "Physics Out"/"Step"; the send budget is MaxSendBuffer minus the queued
			// MEDIUM+HIGH messages, nothing when bandwidthExceeded; sendPhysicsPacket(1) before the items and
			// sendPhysicsPacket(budget) after. sendPhysicsPacket 004ab9c0 (not declared in the native header) is inlined: Marks
			// "Physics Out"/"Write" (+0x2d30/+0x2d38), then physicsSender slot 2 sendPackets.
			// BROWSER DEVIATION: the 2008 Update runs the physics sender only while
			// sendPhysicsEnabled, which only Server::ClientProxy::onSentMarker ever sets -- so a
			// CLIENT never sent physics at all and its motion reached the server only through slow
			// property replication (bursty, frozen mirrors). Run the client sender on every Update.
			// BROWSER DEVIATION: clients send their character, but a server must
			// wait until it has sent the initial replication marker before sending
			// physics for a world the recipient is still constructing.
			bool serverPeer = dynamic_cast<Server::ClientProxy*>(this) != NULL;
			bool ready = serverPeer || rbx_browser_replication_ready();
			bool sendPhysics = serverPeer ? sendPhysicsEnabled : ready;
			if (sendPhysics)
			{
				Profiling::Mark mark2(*profilePhysicsOut, false);
				Profiling::Mark mark3(*profileStep, false);
				physicsSender->step();
			}
			int budget = 0;
			if (RakNetStatistics* statistics = peer->GetStatistics(remotePlayerId))
				if (!statistics->bandwidthExceeded)
					budget = NetworkSettings::singleton().maxSendBuffer - (int)(statistics->messageSendBuffer[MEDIUM_PRIORITY] + statistics->messageSendBuffer[HIGH_PRIORITY]);
			if (sendPhysics && budget >= 1)
			{
				Profiling::Mark mark2(*profilePhysicsOut, false);
				Profiling::Mark mark3(*profileWrite, false);
				budget -= physicsSender->sendPackets(1);
			}
			// Browser: items keep the SendRate-paced loop above instead of the budget (see Update comment), as before.
			for (int i = 0; i < packets; ++i)
				if (!sendItems())
					break;
				else
					--budget;
			if (sendPhysics && budget >= 1)
			{
				Profiling::Mark mark2(*profilePhysicsOut, false);
				Profiling::Mark mark3(*profileWrite, false);
				physicsSender->sendPackets(budget);
			}
			lastSendTime = t;

			// BROWSER DEVIATION: the 2008 Update steps the receiver only while this peer is not
			// sending physics. On a server that meant the client's character samples (stored by
			// the interpolation receiver) were never applied once the marker round-tripped, so the
			// server copy drifted on its own simulation (walked on the ground while the client was
			// up the tower). Step on the server, and on clients after the initial
			// world marker. The client discards its own living character samples.
			if (ready)
			{
				Profiling::Mark mark4(*profilePhysicsIn, false);
				physicsReceiver->step(RakNet::GetTime());
			}
		}
	}
}
