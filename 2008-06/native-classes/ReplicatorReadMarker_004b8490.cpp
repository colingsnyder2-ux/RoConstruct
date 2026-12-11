// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
#undef _RELEASEASSERT // 004b8490 has no RBXASSERT(marker == incomingMarkers.front()) code in the release binary
// 2008-06 native RBX::Network::Replicator::readMarker 004b8490 (inactive; unit Network/Replicator.cpp).
// INFERRED identity (registry name ?readMarker@Replicator@...AAEXAAVBitStream@RakNet@@@Z, donor
// tools/rbxgs Client/Network/Replicator.cpp readMarker). Evidence: 280 bytes, ret 4, BitStream& read of a
// 4-byte id (004a61d0), printInstances (+0x131) -> "Received marker %d from %s" (008251c8), then
// incomingMarkers (+0x2cdc) front -> Marker::event_Returned (0x971690) fire, then pop_front 004ae2f0.
#include "Network/Replicator2008.h"
#include "Network/ReplicatorMarker.h"
#include "Network/NetworkSettings.h"
#include "util/standardout.h"
#include "RakPeerInterface.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "BitStream.h"

namespace RBX
{
	namespace Network
	{
		// INFERRED: Marker::event_Returned is a public static of Marker in the donor header; the native
		// ReplicatorMarker.h keeps it unit-local, so the signal is redeclared here (same descriptor, "Received").
		static Reflection::SignalDesc<Marker, void(void)> event_Returned("Received");

		void Replicator::readMarker(RakNet::BitStream& inBitstream)
		{
			long markerId;
			inBitstream >> markerId;

			if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Received marker %d from %s", (int)markerId, remotePlayerId.ToString());
			}

			event_Returned.fire(incomingMarkers.front().get());
			incomingMarkers.pop();
		}
	}
}
