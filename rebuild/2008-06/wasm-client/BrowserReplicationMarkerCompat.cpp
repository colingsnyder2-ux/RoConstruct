// BROWSER DEVIATION: notify the browser when the initial ordered replication
// stream reaches its marker, so physics does not run on half-built assemblies.
#include "Network/Replicator2008.h"
#include "Network/ReplicatorMarker.h"
#include "Network/ClientProxy2008.h"
#include "Network/NetworkSettings.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "util/standardout.h"
#include "RakPeerInterface.h"
#include "BitStream.h"
#include <emscripten.h>
#include <stdexcept>

EM_JS(void, rbx_browser_initial_marker, (), {
	if (Module.rbxInitialReplicationReady) return;
	Module.rbxInitialReplicationReady = true;
	// The marker is handled inside the network pump. Defer script execution
	// until that pump has returned to JavaScript to avoid reentering the engine.
	queueMicrotask(() => {
		if (typeof Module.rbxOnInitialReplicationReady === 'function')
			Module.rbxOnInitialReplicationReady();
	});
});

namespace RBX { namespace Network {
static Reflection::SignalDesc<Marker, void(void)> browserMarkerReturned("Received");

void Replicator::readMarker(RakNet::BitStream& stream)
{
	long markerId;
	stream >> markerId;
	if (incomingMarkers.empty())
		throw std::runtime_error("Unexpected replication marker");
	if (NetworkSettings::singleton().printInstances)
		StandardOut::singleton()->print(MESSAGE_INFO, "Received marker %d from %s", (int)markerId, remotePlayerId.ToString());
	browserMarkerReturned.fire(incomingMarkers.front().get());
	incomingMarkers.pop();
	if (!dynamic_cast<Server::ClientProxy*>(this))
		rbx_browser_initial_marker();
}
} }
