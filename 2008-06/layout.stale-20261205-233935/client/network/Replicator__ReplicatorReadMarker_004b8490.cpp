// =============================================================================
// Replicator__ReplicatorReadMarker_004b8490.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Replicator__ReplicatorReadMarker_004b8490.cpp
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

#undef _RELEASEASSERT // 004b8490 has no RBXASSERT(marker == incomingMarkers.front()) code in the release binary
// INFERRED identity (registry name ?readMarker@Replicator@...AAEXAAVBitStream@RakNet@@@Z, donor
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
