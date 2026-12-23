// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// 2008-06 native RBX::Network::Replicator::addReplicationContainer 004b5ed0 (inactive; INFERRED name/shape from the
#define NATIVE_REPLICATOR_NO_STATS_ITEM
#include "Network/Replicator2008.h"
#include "v8datamodel/ModelInstance.h"
#include <boost/bind.hpp>

namespace RBX
{
	namespace Network
	{
		void Replicator::addReplicationContainer(Instance* container, bool flag)
		{
			if (container)
			{
				replicationContainers.push_back(container);
				addReplicationData(shared_from(container), flag);
				container->visitDescendents(boost::bind(&Replicator::onDescendentAdded, this, _1));
			}
		}
	}
}
