// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_repl /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// Real 2008-06 Replicator::addReplicationData (004b52b0) and Replicator::onDescendentAdded (004aff70)
// against Network/Replicator2008.h (replaces ZN_Replicator_004b52b0.obj and ZN_Replicator_004aff70.obj stand-ins).
#define NATIVE_REPLICATOR_NO_STATS_ITEM
#include "Network/Replicator2008.h"
#include "v8tree/Instance.h"
#include "util/Profiling.h"
#include <boost/bind.hpp>

namespace RBX
{
	namespace Network
	{
		Replicator::ReplicationData& Replicator::addReplicationData(boost::shared_ptr<Instance> instance, bool listenChanges)
		{
			std::pair<std::map<const Instance*, ReplicationData>::iterator, bool> result =
				containerConnections.insert(std::make_pair(instance.get(), ReplicationData()));
			ReplicationData& data = result.first->second;
			if (result.second)
			{
				data.instance = instance;
				data.removeOnClose = false;
				data.connection0 = Instance::event_childAdded.connect(
					instance.get(), boost::bind(&Replicator::onDescendentAdded, this, _1));
				if (listenChanges)
					data.connection1 = Instance::event_propertyChanged.connect(
						instance.get(), boost::bind(&Replicator::onPropertyChanged, this, instance, _1));
			}
			else
			{
				if (!listenChanges)
					data.connection1.disconnect();
				else if (!data.connection1.connected())
					data.connection1 = Instance::event_propertyChanged.connect(
						instance.get(), boost::bind(&Replicator::onPropertyChanged, this, instance, _1));
			}
			return data;
		}

		void Replicator::onDescendentAdded(boost::shared_ptr<Instance> instance)
		{
			if (!instance || !wantReplicate(instance.get()))
				return;
			if (containerConnections.find(instance.get()) == containerConnections.end())
			{
				addReplicationData(instance, true);
				pendingItems.push_back(boost::shared_ptr<Item>(new NewInstanceItem(*this, instance)));
				instance->visitChildren(boost::bind(&Replicator::onDescendentAdded, this, _1));
			}
		}
	}
}
