// =============================================================================
// ReplicatorUpdate.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/ReplicatorUpdate.cpp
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
