// =============================================================================
// Replicator__ReplicatorOnReceiveTimestamp.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Replicator__ReplicatorOnReceiveTimestamp.cpp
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

// 2008-06 native RBX::Network::Replicator::OnReceive_ID_TIMESTAMP 004b8b60 (inactive; INFERRED name after the donor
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
