// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/repl
#undef _RELEASEASSERT
// NOT BYTE-EXACT: 2005 of 2006 bytes (target frame 0xa0 / this 0xa4; the target keeps the zero constant in ebx and the class
// descriptor in ebp, the index local shares the std::string temp slot at +0x50). ~12 variants measured, none closer.
// 2008-06 native RBX::Network::Replicator::readInstanceNew 004b7250 (inactive; INFERRED name). Shape after the mined
// class index (classNames bits +0x2bec), look the instance up by guid (0049ba80) or create it, register the guid,
// addReplicationData 004b52b0, read the "removeOnClose" bit, readProperties 004b6f00, replicates (slot 16), then for a
// non-service the parent property or, for a service / illegal instance, just the parent id; resolvePendingBindings
// 004a9250 and the stats counters (+0x2b88 item +0x174 / +0x178).
#include "Network/Replicator2008.h"
#include "Network/IdSerializer.h"
#include "Network/NetworkSettings.h"
#include "util/standardout.h"
#include "RakPeerInterface.h"
#include "v8datamodel/ModelInstance.h"
#include "reflection/property.h"
#include "BitStream.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "util/Guid.h"
#include <stdexcept>
#include <boost/bind.hpp>
#include "util/Profiling.h"
#include "v8tree/Instance.h"
#include "Network/Players.h"
#include "Network/Player.h"
#include <typeinfo>
#include "v8datamodel/PartInstance.h" // PartInstance::prop_Size (deserializeValue 004b6ab0)
#include "util/scopedassign.h"
#include "v8datamodel/Camera.h" // wantReplicate 004aaf90

namespace RBX
{
	namespace Network
	{
		// INFERRED: 004abaf0 (cdecl, 4 words: the guid and the last item type / name at +0x2d5c / +0x2d60).
		void reportNullBinding(Guid::Data id, int counter, const Name* lastName);

		void Replicator::readInstanceNew(RakNet::BitStream& stream)
		{
			unsigned int startBits = stream.GetReadOffset();
			Guid::Data id;
			deserializeId(stream, id);

			const Reflection::ClassDescriptor* descriptor;
			classNames.receive(stream, descriptor);

			if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Replication: %s:%s << %s", descriptor->name.c_str(),
				    id.readableString(4).c_str(), remotePlayerId.ToString(true));
			}

			boost::shared_ptr<Instance> instance;
			Instance* existing;
			if (GuidItem<Instance>::lookupByGuid(id, existing))
			{
				if (!existing)
					reportNullBinding(id, counter0, lastReceivedName);
				instance = shared_from(existing);
				if (instance->getDescriptor() != *descriptor)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Replication: Bad re-binding %s-%s << %s, %s-%s",
					    descriptor->name.c_str(), id.readableString(4).c_str(), remotePlayerId.ToString(true),
					    instance->getClassName().c_str(), id.readableString(4).c_str());
				}
			}
			else
			{
				instance = Instance::create(descriptor->name);
				if (!instance)
				{
					std::string message =
					    G3D::format("Replication: Can't create object of type %s", descriptor->name.c_str());
					StandardOut::singleton()->print(MESSAGE_ERROR, message.c_str());
					throw std::runtime_error(message);
				}
				instance->unregisterGuid();
				instance->guid.assign(id);
				instance->registerGuid();
				instance->onGuidChanged();
			}

			ReplicationData& data = addReplicationData(instance, false);
			stream >> data.removeOnClose;
			readProperties(stream, instance.get());

			bool blocked = !replicates(instance.get());
			if (blocked)
			{
				StandardOut::singleton()->print(MESSAGE_WARNING, "Replication illegal instance: %s:%s << %s",
				    descriptor->name.c_str(), id.readableString(4).c_str(), remotePlayerId.ToString(true));
			}

			if (dynamic_cast<Service*>(instance.get()))
			{
				Guid::Data parentId;
				deserializeId(stream, parentId);
			}
			else if (blocked)
			{
				Guid::Data parentId2;
				deserializeId(stream, parentId2);
			}
			else
			{
				boost::signals::connection c = Instance::event_propertyChanged.connect(
				    instance.get(), boost::bind(&Replicator::onPropertyChanged, this, instance, _1));
				data.connection1 = c;
				Reflection::Property property(Instance::propParent, instance.get());
				deserializeValue(stream, property);
			}

			if (!blocked)
				resolvePendingBindings(instance.get(), id);

			if (statsItem)
			{
				++statsItem->instanceCount;
				statsItem->instanceBits += stream.GetReadOffset() - startBits;
			}
			lastReceivedName = &descriptor->name;
		}
	}
}

#define NATIVE_REPLICATOR_NO_STATS_ITEM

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

#define NATIVE_REPLICATOR_NO_STATS_ITEM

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

#define NATIVE_REPLICATOR_NO_STATS_ITEM

namespace RBX
{
	namespace Network
	{
		Replicator::ReplicationData& Replicator::addReplicationData(
		    boost::shared_ptr<Instance> instance, bool listenChanges)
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

#undef _RELEASEASSERT // 004b6d10 builds its ConstProperty without RBXASSERT(isMemberOf) (as NetworkReplicator2008StatsItem.cpp)

namespace RBX
{
	namespace Network
	{
		inline bool Replicator::removeFromPendingNewInstances(const Instance* instance)
		{
			bool removed = pendingNewInstances.erase(instance) != 0;
			return removed;
		}

		void Replicator::readInstanceDelete(RakNet::BitStream& stream)
		{
			Instance* instance;
			Guid::Data id;
			if (deserializeInstanceRef(stream, instance, id))
			{
				boost::shared_ptr<Instance> hold = shared_from(instance);

				if (NetworkSettings::singleton().printInstances)
				{
					StandardOut::singleton()->print(MESSAGE_INFO, "Replication: ~%s:%d << %s",
					    instance ? instance->getClassName().c_str() : "NULL", id.readableString(4).c_str(),
					    remotePlayerId.ToString(true));
				}

				if (disconnectReplicationData(hold))
				{
					removeFromPendingNewInstances(instance);

					ScopedAssign<Instance*> assign(removingInstance, instance);
					instance->setParent(NULL);
				}
			}
			else if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Replication ~??? << %s", remotePlayerId.ToString(true));
			}

			resolvePendingBindings(NULL, id);
		}
	}
}
