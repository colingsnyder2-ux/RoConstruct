// =============================================================================
// ReplicatorRecovery_004b96b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/ReplicatorRecovery_004b96b0.cpp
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

#include "Network/Replicator2008.h"
#include "Network/ReplicatorMarker.h"
#include "util/Profiling.h"
#include "RakPeerInterface.h"
#include "Network/NetworkSettings.h"
#include "Network/PhysicsSenders2008.h"
#include <G3D/System.h>
#include "reflection/signal.h"

namespace RBX
{
	namespace Network
	{
		// event_Disconnection). INFERRED: file-local here because Network/Replicator2008.h (not this lease) does not
		Reflection::SignalDesc<Replicator, void(std::string, bool)> Replicator::event_Disconnection(
			"Disconnection",
			"peer",
			"lostConnection");

		Replicator::Replicator(SystemAddress remotePlayerId, RakPeerInterface* peer)
			: lastSendTime(G3D::System::time()),
			players(NULL),
			sendPhysicsEnabled(false),
			deserializeProperty(NULL),
			removingInstance(NULL),
			profileReplication(new Profiling::CodeProfiler("Replication")),
			profileDataListening(new Profiling::CodeProfiler("Data Listening")),
			profileDataIn(new Profiling::CodeProfiler("Data In")),
			profileDataOut(new Profiling::CodeProfiler("Data Out")),
			profilePhysicsIn(new Profiling::CodeProfiler("Physics In")),
			profilePhysicsOut(new Profiling::CodeProfiler("Physics Out")),
			profileStep(new Profiling::CodeProfiler("Step")),
			profileWrite(new Profiling::CodeProfiler("Write")),
			profileBitsReceived(new Profiling::CountProfiler("Bits Received")),
			profileBitsSent(new Profiling::CountProfiler("Bits Sent")),
			profileUnsplitMessagesSent(new Profiling::CountProfiler("Unsplit Messages Sent")),
			profileSplitMessagesSent(new Profiling::CountProfiler("Split Messages Sent")),
			receivedGlobals(false),
			disconnected(false),
			peer(peer),
			remotePlayerId(remotePlayerId),
			counter0(0),
			lastReceivedName(NULL)
		{
			switch (NetworkSettings::singleton().physicsSendMethod)
			{
				case NetworkSettings::ErrorComputation:
				physicsSender.reset(new PhysicsSender(this));
				break;
				case NetworkSettings::RoundRobin:
				physicsSender.reset(new RoundRobinPhysicsSender(this));
				break;
			}

			switch (NetworkSettings::singleton().physicsReceiveMethod)
			{
				case NetworkSettings::Direct:
				physicsReceiver.reset(new DirectPhysicsReceiver(this));
				break;
				case NetworkSettings::Interpolation:
				physicsReceiver.reset(new InterpolatingPhysicsReceiver(this));
				break;
			}

			if (peer)
				peer->AttachPlugin(this);

			Instance::setName(remotePlayerId.ToString(true));

			profileDataListening->parent = profileReplication.get();
			profileDataIn->parent = profileReplication.get();
			profileDataOut->parent = profileReplication.get();
			profilePhysicsIn->parent = profileReplication.get();
			profilePhysicsOut->parent = profileReplication.get();
			profileStep->parent = profilePhysicsOut.get();
			profileWrite->parent = profilePhysicsOut.get();
		}

		Replicator::~Replicator()
		{
			if (peer)
				peer->DetachPlugin(this);
		}
	}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class RBX::Reflection::BoundFuncDesc<RBX::Network::Replicator, void(void), 0>;
