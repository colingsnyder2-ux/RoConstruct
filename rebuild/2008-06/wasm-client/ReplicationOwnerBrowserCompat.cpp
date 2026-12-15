// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_repl /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
#undef _RELEASEASSERT
// NOT BYTE-EXACT: 2005 of 2006 bytes (target frame 0xa0 / this 0xa4; the target keeps the zero constant in ebx and the class
// descriptor in ebp, the index local shares the std::string temp slot at +0x50). ~12 variants measured, none closer.
// 2008-06 native RBX::Network::Replicator::readInstanceNew 004b7250 (inactive; INFERRED name). Shape after the mined
// server-100% analog src/2008-06/004b7250.cpp and the donor Replicator reader family: read the id (004a70b0) and the
// class index (classNames bits +0x2bec), look the instance up by guid (0049ba80) or create it, register the guid,
// addReplicationData 004b52b0, read the "removeOnClose" bit, readProperties 004b6f00, replicates (slot 16), then for a
// non-service the parent property or, for a service / illegal instance, just the parent id; resolvePendingBindings
// 004a9250 and the stats counters (+0x2b88 item +0x174 / +0x178).
#include "Network/Replicator2008.h"
#include "Network/ClientProxy2008.h"
#include "Network/Player.h"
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
		bool Server::ClientProxy::browserBindRemotePlayer(const boost::shared_ptr<Player>& player)
		{
			if (!player || (remotePlayer && remotePlayer != player)) return false;
			remotePlayer = player;
			return true;
		}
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
			bool alreadyExists = GuidItem<Instance>::sub_0049ba80(id, existing);
			if (alreadyExists)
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
			// BROWSER DEVIATION: reject a client attempting to reintroduce an
			// existing Player before readProperties can mutate that Player.
			if (alreadyExists && dynamic_cast<Server::ClientProxy*>(this) && dynamic_cast<Player*>(instance.get()))
				throw std::runtime_error("Cannot rebind an existing player");

			ReplicationData& data = addReplicationData(instance, false);
			stream >> data.removeOnClose;
			readProperties(stream, instance.get());

			bool blocked = !replicates(instance.get());
			// BROWSER DEVIATION: the web join flow creates the Player without the
			// legacy RequestCharacter packet. Bind only a newly created Player to
			// its originating proxy; a client cannot claim an existing player or
			// introduce another Player on the same connection.
			if (Server::ClientProxy* client = dynamic_cast<Server::ClientProxy*>(this))
			{
				if (Player* player = dynamic_cast<Player*>(instance.get()))
				{
					if (alreadyExists || !data.removeOnClose ||
					    !client->browserBindRemotePlayer(shared_from(player))) blocked = true;
				}
			}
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
