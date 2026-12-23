// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
