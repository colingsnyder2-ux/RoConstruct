// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_repl /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native RBX::Network::Replicator::addReplicationContainer 004b5ed0 (inactive; INFERRED name/shape from the
// disassembly): a non-null container is appended to replicationContainers (+0x2c58), registered through
// addReplicationData 004b52b0 (shared_from(container), flag) and every descendent is visited with the bound
// onDescendentAdded 004aff70 (Instance::visitDescendents instance 004ae570).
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
