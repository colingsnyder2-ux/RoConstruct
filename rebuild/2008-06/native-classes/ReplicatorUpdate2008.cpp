// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source /U_RELEASEASSERT
// 2008-06 native RBX::Network::Replicator::Update (004b1240) and Replicator::sendItems (004b0a80).
#include "Network/Replicator2008.h"
#include "Network/NetworkSettings.h"
#include "RakPeerInterface.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "BitStream.h"
#include "util/standardout.h"
#include "Network/Players.h"
#include "G3D/System.h"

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
						bitStream << (unsigned char)0x4d; // ID_DATA (2008)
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

			sendItems();
			lastSendTime = t;
		}
	}
}
