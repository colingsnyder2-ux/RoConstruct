// =============================================================================
// ReplicatorTracking.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/ReplicatorTracking.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
