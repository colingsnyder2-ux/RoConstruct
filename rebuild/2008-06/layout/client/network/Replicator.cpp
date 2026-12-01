// =============================================================================
// Replicator.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Replicator.cpp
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

#undef _RELEASEASSERT // 004b6d10 builds its ConstProperty without RBXASSERT(isMemberOf) (as NetworkReplicator2008StatsItem.cpp)
#include "Network/Replicator2008.h"
#include "Network/NetworkSettings.h"
#include "Network/Players.h"
#include "util/standardout.h"
#include "RakPeerInterface.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "v8datamodel/ModelInstance.h"
#include "BitStream.h"
#include "Network/Player.h"
#include <typeinfo>
#include "v8datamodel/PartInstance.h" // PartInstance::prop_Size (deserializeValue 004b6ab0)
#include "util/scopedassign.h"
#include "v8datamodel/Camera.h" // wantReplicate 004aaf90
#include <stdexcept>
#include <boost/bind.hpp> // disconnectReplicationData 004afd00 (visitChildren instance 004ae690)

namespace RBX
{
	template<>
	inline Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::Iterator&
	Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::Iterator::operator++()
	{
		++iter;
		return *this;
	}

	namespace Network
	{
		Replicator::ItemSender::~ItemSender()
		{
			int bytesUsed = bitStream.GetNumberOfBytesUsed();
			if (bytesUsed > 0)
			{
				Item::writeItemType(bitStream, Item::ItemTypeEnd);
				peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, replicator.remotePlayerId, false);
			}
			bitStream.Reset(); // outside the if in the target (jle lands on the Reset call)
		}

		void Replicator::Item::writeItemType(RakNet::BitStream& stream, ItemType value)
		{
			if (value >= ItemTypeDelete && value <= ItemTypeChangeProperty)
			{
				stream.WriteBits((unsigned char*)&value, 2, true);
			}
			else
			{
				unsigned char zero = 0;
				stream.WriteBits(&zero, 2, true);
				stream.Write(value);
			}
		}

		void Replicator::MarkerItem::write(RakNet::BitStream& bitStream)
		{
			writeItemType(bitStream, ItemTypeMarker);
			bitStream << (int)id;

			if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(
					MESSAGE_INFO,
					"Replication: Sending marker %d to %s",
					id,
					replicator.remotePlayerId.ToString(true));
			}

			replicator.onSentMarker(id);
		}

		// INFERRED: the donor v8tree/Instance.h inline isDescendentOf body (if/else form); the native Instance.h declares
		static inline bool isDescendentOfInline(const Instance* self, const Instance* ancestor)
		{
			Instance* thisParent = self->getParent();
			if (ancestor == thisParent)
				return true;

			if (thisParent)
				return thisParent->isDescendentOf(ancestor);
			else
				return false;
		}

		bool Replicator::remoteDeleteOnDisconnect(const Instance* instance) const
		{
			if (isDescendentOfInline(instance, players))
				return true;

			if (instance == Players::findLocalCharacter(instance))
				return true;

			return false;
		}

		void Replicator::ChangePropertyItem::write(RakNet::BitStream& bitStream)
		{
			if (replicator.containerConnections.find(instance.get()) != replicator.containerConnections.end())
			{
				writeItemType(bitStream, ItemTypeChangeProperty);

				replicator.serializeId(bitStream, instance.get());
#ifdef REPLICATOR_HEADER_DECLARES_SEND_BY_POINTER
				replicator.propNames.send(bitStream, &desc);
#else
				replicator.propNames.send(bitStream, desc);
#endif

				if (NetworkSettings::singleton().printProperties)
				{
					// INFERRED: the target registers the guid (0049bba0) inside the argument list, right before
					StandardOut::singleton()->print(MESSAGE_INFO, "Replication: %s:%s.%s >> %s",
						instance->getClassName().c_str(),
						(const_cast<Instance*>(instance.get())->registerGuid(), instance->getGuid()).readableString(4).c_str(),
						desc.name.c_str(),
						replicator.remotePlayerId.ToString(true));
				}

				replicator.serializeValue(Reflection::ConstProperty(desc, instance.get()), true, bitStream);
			}
		}

		Replicator::NewInstanceItem::NewInstanceItem(Replicator& replicator, const boost::shared_ptr<Instance>& instance)
			: Item(replicator),
			  instance(instance)
		{
			replicator.pendingNewInstances.insert(instance.get());
		}

		Replicator::DeleteInstanceItem::DeleteInstanceItem(Replicator& replicator, const boost::shared_ptr<const Instance>& instance)
			: Item(replicator),
			  instance(instance)
		{
			replicator.pendingDeleteInstances.insert(instance.get());
		}

		// INFERRED: models the 2008 getGuid() that registers the guid before returning it (0049bba0 then the inline
		static inline const Guid& registeredGuidOf(const Instance* instance)
		{
			const_cast<Instance*>(instance)->registerGuid();
			return instance->getGuid();
		}

		void Replicator::DeleteInstanceItem::write(RakNet::BitStream& bitStream)
		{
			if (replicator.pendingDeleteInstances.erase(instance.get()))
			{
				if (!instance)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Replication: ~NULL >> %s", replicator.remotePlayerId.ToString(true));
					return;
				}

				try
				{
					writeItemType(bitStream, ItemTypeDelete);
					replicator.serializeId(bitStream, instance.get());

					if (NetworkSettings::singleton().printInstances)
					{
						// INFERRED: registerGuid (0049bba0) runs right before readableString, as in ChangePropertyItem::write.
						StandardOut::singleton()->print(MESSAGE_INFO, "Replication: ~%s:%s >> %s",
							instance->getClassName().c_str(),
							registeredGuidOf(instance.get()).readableString(4).c_str(),
							replicator.remotePlayerId.ToString(true));
					}
				}
				catch (std::runtime_error& e)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Replication: ~%s >> %s, %s",
						instance->getClassName().c_str(),
						replicator.remotePlayerId.ToString(true),
						e.what());
				}
			}
		}

		// INFERRED: donor Replicator.cpp inline helper (no standalone body in the client: onParentChanged 004b01e0
		inline bool Replicator::removeFromPendingNewInstances(const Instance* instance)
		{
			bool removed = pendingNewInstances.erase(instance) != 0;
			return removed;
		}

		bool Replicator::disconnectReplicationData(boost::shared_ptr<Instance> instance)
		{
			if (!instance)
				return false;

			std::map<const Instance*, ReplicationData>::iterator iter = containerConnections.find(instance.get());
			if (iter == containerConnections.end())
				return false;

			instance->visitChildren(boost::bind(&Replicator::disconnectReplicationData, this, _1));

			closeReplicationItem(*iter);   // inlined 004ab850 (one checked dereference after the visit)
			containerConnections.erase(iter);
			return true;
		}

		void Replicator::onParentChanged(boost::shared_ptr<Instance> instance)
		{
			if (containerConnections.find(instance->getParent()) != containerConnections.end())
			{
				pendingItems.push_back(boost::shared_ptr<Item>(new ChangePropertyItem(*this, instance, Instance::propParent)));
			}
			else
			{
				disconnectReplicationData(instance);

				if (!removeFromPendingNewInstances(instance.get()))
				{
					pendingItems.push_back(boost::shared_ptr<Item>(new DeleteInstanceItem(*this, instance)));
				}
			}
		}

		void Replicator::readProperties(RakNet::BitStream& stream, Instance* instance)
		{
			Reflection::PropertyIterator iter = instance->properties_begin();
			Reflection::PropertyIterator end = instance->properties_end();
			for (; iter != end; ++iter)
			{
				Reflection::Property property = *iter;
				const Reflection::PropertyDescriptor& descriptor = property.getDescriptor();
				if (descriptor.canStreamWrite() && &descriptor != &Instance::propParent)
				{
					if (typeid(bool) == descriptor.type.type)
					{
						bool value;
						stream >> value;
						if (property.getInstance())
							property.setValue<bool>(value);
						if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
							StandardOut::singleton()->print(
								MESSAGE_INFO,
								"   read %s %s, 1 bit",
								descriptor.type.name.c_str(),
								descriptor.name.c_str());
					}
					else
					{
						bool equalValues;
						stream >> equalValues;
						if (equalValues)
						{
							if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
								StandardOut::singleton()->print(
									MESSAGE_INFO,
									"   read %s %s, 1 bit (default)",
									descriptor.type.name.c_str(),
									descriptor.name.c_str());
						}
						else
						{
							int bits = stream.GetReadOffset();
							deserializeValue(stream, property);
							if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
								StandardOut::singleton()->print(
									MESSAGE_INFO,
									"   read %s %s, %d bits",
									descriptor.type.name.c_str(),
									descriptor.name.c_str(),
									stream.GetReadOffset() - bits + 1);
						}
					}
				}
			}
		}

		void Replicator::deserializeValue(RakNet::BitStream& stream, Reflection::Property& property)
		{
			ScopedAssign<const Reflection::Property*> assign(deserializeProperty, &property);

			if (property.getDescriptor().type == Reflection::Type::singleton<std::string>())
				getSharedDictionary(property.getDescriptor()).deserializeString(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<bool>())
			{
				bool value;
				stream >> value;
				if (property.getInstance())
					property.setValue<bool>(value);
			}
			else if (property.getDescriptor().type == Reflection::Type::singleton<int>())
			{
				int value;
				stream >> value;
				if (property.getInstance())
					property.setValue<int>(value);
			}
			else if (property.getDescriptor().type == Reflection::Type::singleton<float>())
				deserialize<float>(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<double>())
				deserialize<double>(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<BrickColor>())
				deserialize<BrickColor>(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Color3>())
				deserialize<G3D::Color3>(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Vector3>())
			{
				if (&property.getDescriptor() == &PartInstance::prop_Size)
				{
					G3D::Vector3 value;
					readBrickVector(stream, value);
					if (property.getInstance())
						property.setValue<G3D::Vector3>(value);
				}
				else
					deserialize<G3D::Vector3>(property, stream);
			}
			else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::CoordinateFrame>())
				deserialize<G3D::CoordinateFrame>(property, stream);
			else if (dynamic_cast<const Reflection::EnumPropertyDescriptor*>(&property.getDescriptor()))
				deserializeEnum(property, stream);
			else if (dynamic_cast<const Reflection::RefPropertyDescriptor*>(&property.getDescriptor()))
				deserializeRef(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<ContentId>())
				deserialize<std::string>(property, stream);
		}

		void Replicator::readChangedProperty(RakNet::BitStream& stream)
		{
			Instance* instance;
			Guid::Data id;
			deserializeInstanceRef(stream, instance, id);

			const Reflection::PropertyDescriptor* descriptor;
			propNames.receive(stream, descriptor);

			if (NetworkSettings::singleton().printProperties)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Replication: %s-%s.%s << %s",
					instance ? instance->getClassName().c_str() : "?",
					id.readableString(4).c_str(),
					descriptor->name.c_str(),
					remotePlayerId.ToString(true));
			}

			if (!replicates(instance))
			{
				StandardOut::singleton()->print(MESSAGE_WARNING, "Replication rejected property: %s-%s.%s << %s",
					instance ? instance->getClassName().c_str() : "?",
					id.readableString(4).c_str(),
					descriptor->name.c_str(),
					remotePlayerId.ToString(true));
				instance = NULL;
			}

			Reflection::Property property(*descriptor, instance);
			deserializeValue(stream, property);
			lastReceivedName = &descriptor->name;
		}

#ifdef NATIVE_REPLICATOR_DESERIALIZE_REF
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
						instance ? instance->getClassName().c_str() : "NULL",
						id.readableString(4).c_str(),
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
#endif

		boost::shared_ptr<Instance> Replicator::getPlayer()
		{
			return shared_from(findTargetPlayer());
		}

		bool Replicator::wantReplicate(const Instance* source) const
		{
			return dynamic_cast<const Camera*>(source) == NULL ? true : false;
		}

		void Replicator::closeConnection()
		{
			if (peer)
				peer->CloseConnection(remotePlayerId, true);
			setParent(NULL);
		}

		void Replicator::requestCharacter()
		{
			if (!peer)
				throw std::runtime_error("Attempting to send a Character request without a connection");

			Player* player = findTargetPlayer();
			if (!player)
				throw std::runtime_error("Attempting to send a Character request without a local Player");

			RakNet::BitStream bitStream;
			bitStream << (unsigned char)0x4c; // ID_REQUEST_CHARACTER

			serializeId(bitStream, player);

			if (NetworkSettings::singleton().printInstances)
			{
				// INFERRED: the target registers the guid (0049bba0) before copying it inline (+8 / +0xc).
				player->registerGuid();
				Guid::Data id;
				player->getGuid().extract(id);

				StandardOut::singleton()->print(MESSAGE_INFO, "Replicator: Requesting character for %s", id.readableString(4).c_str());
			}

			peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, remotePlayerId, false);
		}

#ifdef REPLICATOR_HEADER_DECLARES_SEND_BY_POINTER
		template<class Descriptor>
		void DescriptorDictionary<Descriptor>::send(RakNet::BitStream& bitStream, const Descriptor* descriptor)
		{
			int index = dictionary.find(descriptor)->second;
			bitStream.WriteBits((const unsigned char*)&index, bits, true);
		}
#else
		template<class Descriptor>
		void DescriptorDictionary<Descriptor>::send(RakNet::BitStream& bitStream, const Descriptor& descriptor)
		{
			int index = dictionary.find(&descriptor)->second;
			bitStream.WriteBits((const unsigned char*)&index, bits, true);
		}
#endif

		void Replicator::closeReplicationItem(const std::pair<const Instance* const, ReplicationData>& item)
		{
			item.second.connection0.disconnect();
			item.second.connection1.disconnect();
			if (item.second.removeOnClose)
				item.second.instance->setParent(NULL);
		}
	}
}

template class std::map<const RBX::Instance*, RBX::Network::Replicator::ReplicationData>;

namespace RBX
{
	template boost::shared_ptr<Network::Replicator>
	Creatable<Instance>::create<Network::Replicator, SystemAddress, RakPeerInterface*>(SystemAddress, RakPeerInterface*); // 0049f500
}

#undef _RELEASEASSERT // 004b8490 has no RBXASSERT(marker == incomingMarkers.front()) code in the release binary
// INFERRED identity (registry name ?readMarker@Replicator@...AAEXAAVBitStream@RakNet@@@Z, donor
#include "Network/ReplicatorMarker.h"

namespace RBX
{
	namespace Network
	{
		// INFERRED: Marker::event_Returned is a public static of Marker in the donor header; the native
		static Reflection::SignalDesc<Marker, void(void)> event_Returned("Received");

		void Replicator::readMarker(RakNet::BitStream& inBitstream)
		{
			long markerId;
			inBitstream >> markerId;

			if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Received marker %d from %s", (int)markerId, remotePlayerId.ToString());
			}

			event_Returned.fire(incomingMarkers.front().get());
			incomingMarkers.pop();
		}
	}
}

#include "AppUnit4AC/PeerHeartbeat.h"

void checkDisconnect(RBX::Instance* instance)
{
	RBX::Network::Replicator* repl = dynamic_cast<RBX::Network::Replicator*>(instance);

	if (repl && repl->disconnected)
	{
		repl->setParent(NULL);
	}
}

namespace RBX { namespace Network {
bool Replicator::canSendItems() { return receivedGlobals; }
Player* Replicator::findTargetPlayer() { return players ? players->getLocalPlayer() : 0; }
} }
