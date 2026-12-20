// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/repl /I{headers}/variants/mark-outofline /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native RBX::Network::Replicator::OnReceive_ID_TIMESTAMP 004b8b60 (inactive; INFERRED name after the donor
// Replicator::OnReceive ID_TIMESTAMP branch): Profiling::Mark on "Data In" (+0x2d24), BitStream over the packet data
// (no copy), ignore the 8-bit message id, readItems 004b8970.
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
