// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_REPLICATOR_NO_STATS_ITEM
#include "Network/Replicator2008.h"
#include "util/Profiling.h"
#include "BitStream.h"
#include "RakPeerInterface.h"

namespace RBX
{
	namespace Network
	{
		void Replicator::OnReceive_ID_TIMESTAMP(Packet* packet)
		{
			Profiling::Mark mark(*profileDataIn, false);
			RakNet::BitStream stream(packet->data, packet->length, false);
			stream.IgnoreBits(8);
			readItems(stream);
		}
	}
}
