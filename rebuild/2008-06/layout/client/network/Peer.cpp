// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/ClientProxy2008.h"

namespace RBX
{
	namespace Network
	{
		bool Peer::askAddChild(const Instance* instance) const          // 0049ee20
		{
			return dynamic_cast<const Replicator*>(instance) != NULL;
		}

		bool Server::askAddChild(const Instance* instance) const        // 004a3640
		{
			return dynamic_cast<const ClientProxy*>(instance) != NULL;
		}
	}
}
