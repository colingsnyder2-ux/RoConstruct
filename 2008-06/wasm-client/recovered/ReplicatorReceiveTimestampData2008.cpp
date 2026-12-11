// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_onrecv /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// The two Replicator::OnReceive 004b8c20 helpers declared by _scratch_onrecv/Network/Replicator2008.h:
//  * 004abc00 OnReceive_ID_TIMESTAMP (thiscall (Packet*), ret 4), read from the target: BitStream(data, length, false)
//    004a5120, IgnoreBits(8) 004a5470, >> unsigned timestamp 004a62d0, >> unsigned char id 004a6380; id != 0x50 ->
//    return 1 (RR_CONTINUE_PROCESSING); else Profiling::Mark(*profilePhysicsIn (+0x2d2c), false) 005c3f80 and
//    physicsReceiver (+0x2b84) slot 2 receivePacket(stream, timestamp), return 0 (RR_STOP_PROCESSING_AND_DEALLOCATE).
//  * 004b8b60 receiveData (ID_DATA 0x4e): the body native-classes/ReplicatorOnReceiveTimestamp.cpp recovers under the
//    name OnReceive_ID_TIMESTAMP (Mark "Data In" +0x2d24, BitStream without copy, IgnoreBits(8), readItems 004b8970).
#define NATIVE_REPLICATOR_NO_STATS_ITEM
#include "Network/Replicator2008.h"
#include "Network/PhysicsReplication.h"
#include "util/Profiling.h"
#include "BitStream.h"
#include "RakPeerInterface.h"

namespace RBX
{
	namespace Network
	{
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned int& value);     // 004a62d0
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned char& value);    // 004a6380

		PluginReceiveResult Replicator::OnReceive_ID_TIMESTAMP(Packet* packet)
		{
			RakNet::BitStream stream(packet->data, packet->length, false);
			stream.IgnoreBits(8);
			unsigned int timeStamp;
			stream >> timeStamp;
			unsigned char id;
			stream >> id;
			if (id != 0x50)
				return RR_CONTINUE_PROCESSING;

			Profiling::Mark mark(*profilePhysicsIn, false);
			physicsReceiver->receivePacket(stream, timeStamp);
			return RR_STOP_PROCESSING_AND_DEALLOCATE;
		}

		void Replicator::receiveData(Packet* packet)
		{
			Profiling::Mark mark(*profileDataIn, false);
			RakNet::BitStream stream(packet->data, packet->length, false);
			stream.IgnoreBits(8);
			readItems(stream);
		}
	}
}
