// =============================================================================
// RobloxView.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/ios/sharedcode/RobloxView.cpp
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

#undef _RELEASEASSERT
// 2008-06 native RBX::Network::Replicator::readInstanceNew 004b7250 (inactive; INFERRED name). Shape after the mined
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
				StandardOut::singleton()->print(MESSAGE_INFO, "Replication: %s:%s << %s",
					descriptor->name.c_str(),
					id.readableString(4).c_str(),
					remotePlayerId.ToString(true));
			}

			boost::shared_ptr<Instance> instance;
			Instance* existing;
			if (GuidItem<Instance>::sub_0049ba80(id, existing))
			{
				if (!existing)
					reportNullBinding(id, counter0, lastReceivedName);
				instance = shared_from(existing);
				if (instance->getDescriptor() != *descriptor)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Replication: Bad re-binding %s-%s << %s, %s-%s",
						descriptor->name.c_str(),
						id.readableString(4).c_str(),
						remotePlayerId.ToString(true),
						instance->getClassName().c_str(),
						id.readableString(4).c_str());
				}
			}
			else
			{
				instance = Instance::create(descriptor->name);
				if (!instance)
				{
					std::string message = G3D::format("Replication: Can't create object of type %s", descriptor->name.c_str());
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
					descriptor->name.c_str(),
					id.readableString(4).c_str(),
					remotePlayerId.ToString(true));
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
				boost::signals::connection c = Instance::event_propertyChanged.connect(instance.get(), boost::bind(&Replicator::onPropertyChanged, this, instance, _1)); data.connection1 = c;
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
