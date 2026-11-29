// =============================================================================
// replicator__ReplicatorMarker.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/network/replicator__ReplicatorMarker.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "Network/ReplicatorMarker.h"

namespace RBX
{
	namespace Network
	{
		const char sMarker[] = "NetworkMarker"; // 008244f8 (classDescriptor 004b18d0)

		static Reflection::SignalDesc<Marker, void(void)> event_Received("Received");

		extern boost::shared_ptr<Marker> (*nativeReplicatorNewMarker)();
		boost::shared_ptr<Marker> (*nativeReplicatorNewMarker)() = &Marker::newMarker;
	}
}
