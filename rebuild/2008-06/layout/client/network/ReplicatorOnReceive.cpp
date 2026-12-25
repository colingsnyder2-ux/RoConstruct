// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_REPLICATOR_NO_STATS_ITEM // Workspace.h brings v8datamodel/Stats.h (redefines Stats::Item)
#include "Network/Replicator2008.h"
#include "Network/Players.h"
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/JointsService.h"
#include "v8datamodel/Teams.h"
#include "RakPeerInterface.h"
#include "MessageIdentifiers.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "Network/NetworkSettings.h"

namespace RBX
{
	namespace Network
	{
		enum
		{
			ID_SET_GLOBALS = 0x4b,
			ID_DATA = 0x4e,
			ID_DICTIONARIES = 0x4d,
			ID_REQUEST_MARKER = 0x4f
		};

		// 004abc00
		PluginReceiveResult Replicator::OnReceive_ID_TIMESTAMP(Packet* packet)
		{
			RakNet::BitStream bitStream(packet->data, packet->length, false);
			bitStream.IgnoreBits(8);
			int timeStamp;
			bitStream >> timeStamp;
			unsigned char id;
			bitStream >> id;
			if (id != 0x50) // physics packet
				return RR_CONTINUE_PROCESSING;
			Profiling::Mark mark(*profilePhysicsIn, false);
			physicsReceiver->receivePacket(bitStream, timeStamp);
			return RR_STOP_PROCESSING_AND_DEALLOCATE;
		}

		PluginReceiveResult Replicator::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			if (packet->systemAddress == remotePlayerId)
			{
				Profiling::Mark mark(*profileReplication, false);

				try
				{
					switch (packet->data[0])
					{
					case ID_TIMESTAMP:
						return OnReceive_ID_TIMESTAMP(packet);
					case ID_CONNECTION_REQUEST_ACCEPTED:
					case ID_NEW_INCOMING_CONNECTION: {
						RakNet::BitStream bitStream;
						bitStream << (unsigned char)ID_DICTIONARIES;
						classNames.send(bitStream);
						propNames.send(bitStream);
						peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, remotePlayerId, false);
					}
					break;
					case ID_DICTIONARIES: {
						RakNet::BitStream bitStream(packet->data, packet->length, false);
						bitStream.IgnoreBits(8);
						classNames.receiver.receive(bitStream);
						propNames.receiver.receive(bitStream);
					}
						return RR_STOP_PROCESSING_AND_DEALLOCATE;
					case ID_CONNECTION_LOST:
						StandardOut::singleton()->print(
						    MESSAGE_WARNING, "Lost connection to %s\n", packet->systemAddress.ToString());
						event_Disconnection.fire(this, packet->systemAddress.ToString(), true);
						disconnected = true;
						break;
					case ID_DISCONNECTION_NOTIFICATION:
						StandardOut::singleton()->print(
						    MESSAGE_INFO, "Disconnect from %s", packet->systemAddress.ToString());
						event_Disconnection.fire(this, packet->systemAddress.ToString(), false);
						disconnected = true;
						break;
					case ID_DATA:
						receiveData(packet);
						return RR_STOP_PROCESSING_AND_DEALLOCATE;
					case ID_REQUEST_MARKER: {
						RakNet::BitStream inBitstream(packet->data, packet->length, false);
						inBitstream.IgnoreBits(8);
						int id;
						inBitstream >> id;
						pendingItems.push_back(boost::shared_ptr<Item>(new MarkerItem(*this, id)));
					}
						return RR_STOP_PROCESSING_AND_DEALLOCATE;
					case ID_SET_GLOBALS: {
						RakNet::BitStream inBitstream(packet->data, packet->length, false);
						inBitstream.IgnoreBits(8);
						std::string scope;
						inBitstream >> scope;
						if (Name::lookup(scope) == Guid::getLocalScope())
							throw std::exception("Remote peer is running in the same process");
						std::vector<Instance*>::iterator end = replicationContainers.end();
						for (std::vector<Instance*>::iterator iter = replicationContainers.begin(); iter != end; ++iter)
						{
							Guid::Data id;
							deserializeId(inBitstream, id);
							(*iter)->setGuid(id); // INFERRED: Instance::setGuid, placeholder name from GuidItem.h
							resolvePendingBindings(*iter, id);
						}
						readProperties(inBitstream, replicationContainers[0]);
					}
						receivedGlobals = true;
						return RR_STOP_PROCESSING_AND_DEALLOCATE;
					}
				}
				catch (std::exception& e)
				{
					disconnected = true;
					const char* what = e.what();
					StandardOut::singleton()->print(MESSAGE_ERROR, "Replicator::OnReceive packet %d: %s",
					    packet->data[0], what ? what : "empty error string");
					return RR_STOP_PROCESSING_AND_DEALLOCATE;
				}
			}
			return RR_CONTINUE_PROCESSING;
		}

		void Replicator::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			std::for_each(
			    containerConnections.begin(), containerConnections.end(), boost::bind(closeReplicationItem, _1));
			containerConnections.clear();
			pendingItems.clear();
			replicationContainers.clear();

			createStatsItems(ServiceProvider::find<Stats::StatsService>(newProvider));

			if (newProvider)
			{
				Instance* lighting = newProvider->create<Lighting>();
				addReplicationContainer(lighting, true);
				Instance* starterPack = newProvider->create<StarterPackService>();
				addReplicationContainer(starterPack, false);
				Instance* workspace = newProvider->create<Workspace>();
				addReplicationContainer(workspace, false);
				Instance* joints = newProvider->create<JointsService>();
				addReplicationContainer(joints, false);
				Players* newPlayers = newProvider->create<Players>();
				players = newPlayers;
				addReplicationContainer(newPlayers, false);
				Instance* teams = newProvider->create<Teams>();
				addReplicationContainer(teams, false);
			}
			else if (peer)
			{
				peer->DetachPlugin(this);
				peer = NULL;
			}
		}
	}
}

#undef _RELEASEASSERT // the release binary has no RBXASSERT(descriptor->isMemberOf) code here
#define NATIVE_REPLICATOR_NO_STATS_ITEM

namespace RBX
{
	namespace Network
	{
		void Replicator::onPropertyChanged(
		    boost::shared_ptr<Instance> instance, const Reflection::PropertyDescriptor* descriptor)
		{
			Profiling::Mark mark(*profileReplication, false);
			Profiling::Mark mark2(*profileDataListening, false);

			if (instance.get() == removingInstance)
				return;

			{
				bool isDeserializeProperty = false;

				// INFERRED: Property::operator== is inline in the 2008 build (descriptor, then instance compare); the native
				// property.h declares it out of line, so the two compares are spelled here.
				if (deserializeProperty)
				{
					Reflection::DescribedBase* object = instance.get();
					if (descriptor == &deserializeProperty->getDescriptor() &&
					    object == deserializeProperty->getInstance())
						isDeserializeProperty = true;
				}

				if (!isDeserializeProperty && !isSerializePending(instance.get()))
				{
					if (descriptor == &Instance::propParent)
					{
						onParentChanged(instance);
					}
					else if (descriptor->canStreamWrite())
					{
						Player* targetPlayer = findTargetPlayer();

						if (targetPlayer && targetPlayer->getCharacter() &&
						    instance->isDescendentOf(targetPlayer->getCharacter()))
							pendingItems.push_front(
							    boost::shared_ptr<Item>(new ChangePropertyItem(*this, instance, *descriptor)));
						else
							pendingItems.push_back(
							    boost::shared_ptr<Item>(new ChangePropertyItem(*this, instance, *descriptor)));
					}
				}
			}
		}

		void Replicator::NewInstanceItem::write(RakNet::BitStream& bitStream)
		{
			if (replicator.pendingNewInstances.erase(instance.get()) == 0)
				return;

			Item::writeItemType(bitStream, Item::ItemTypeNew);
			replicator.serializeId(bitStream, instance.get());
			if (NetworkSettings::singleton().printInstances)
				// INFERRED: guid registered inside the argument list as in ChangePropertyItem::write 004b6d10 (0049bba0)
				StandardOut::singleton()->print(MESSAGE_INFO, "Replication: %s:%s >> %s",
				    instance->getClassName().c_str(), instance->getGuid().readableString(4).c_str(),
				    replicator.remotePlayerId.ToString(true));
			replicator.classNames.send(bitStream, &instance->getDescriptor());
			bool deleteOnDisconnect = replicator.remoteDeleteOnDisconnect(instance.get());
			bitStream << deleteOnDisconnect;
			replicator.writeProperties(instance.get(), bitStream);
			Reflection::ConstProperty parentProp(Instance::propParent, instance.get());
			replicator.serializeValue(parentProp, false, bitStream);
		}

		bool Replicator::sendItems()
		{
			if (!canSendItems())
				return false;

			const int maxBytes = 1000;
			RakNet::BitStream bitStream;
			bool sentAny = false;

			while (!pendingItems.empty())
			{
				if (bitStream.GetNumberOfBytesUsed() >= maxBytes)
					break;

				boost::shared_ptr<Item> item = pendingItems.front();
				if (item)
				{
					if (bitStream.GetNumberOfBitsUsed() == 0)
						bitStream << (unsigned char)0x4d; // ID_DATA (2008)
					item->write(bitStream);
					sentAny = true;
				}
				pendingItems.pop_front();
			}

			if (bitStream.GetNumberOfBitsUsed() > 0)
			{
				Item::writeItemType(bitStream, Item::ItemTypeEnd);
				peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, remotePlayerId, false);
			}

			return sentAny;
		}

		void Replicator::Update(RakPeerInterface* peer)
		{
			PluginInterface::Update(peer);
			if (!getParent())
				return;

			G3D::RealTime t = G3D::System::getLocalTime();
			float sendRate = NetworkSettings::singleton().sendRate;
			if (sendRate <= 0.0f)
				sendRate = 30.0f;
			if (1.0f / sendRate + lastSendTime >= t)
				return;

			sendItems();
			lastSendTime = t;
		}
	}
}
