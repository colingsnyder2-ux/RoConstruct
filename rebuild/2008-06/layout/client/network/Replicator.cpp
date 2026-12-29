#pragma float_control(precise, off, push)
#include "../../libraries/raknet30-2008/Source/BitStream.h"
#include "Network/PhysicsSenders.h"
#include "Network/NetworkSettings.h"
#include "util/Streaming.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "Network/Replicator.h"
#include "Network/Player.h"
#include "v8world/Assembly.h"
#include "v8datamodel/Backpack.h"
#include "v8tree/InstanceAncestry.h"
// Replicator.cpp
// Network Replicator: instance/property/event/physics replication, markers, and RakNet packet dispatch.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/scopedassign.h"
#include <boost/algorithm/string.hpp>
#include "Network/Players.h"
#include "MessageIdentifiers.h"
#include "Network/PacketIds.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/JointsService.h"
#include "v8datamodel/Teams.h"
#include "security/SecurityContext.h"
#include "Network/Peer.h"
#include "util/Log.h"
#include "GetTime.h"
#include "util/GuidItemRegistry.h"
#include "v8tree/ServiceFind.h"

namespace RBX
{
	namespace Network
	{
		extern const char sMarker[];

		class Marker : public DescribedNonCreatable<Marker, Reflection::DescribedBase, sMarker>, private boost::noncopyable
		{
		private:
			bool returned;                                                            // +0xc

			Marker()                                                                  // 004b9140
				: returned(false)
			{
			}

		public:
			static boost::shared_ptr<Marker> newMarker()                              // 004b9190
			{
				return boost::shared_ptr<Marker>(new Marker);
			}
		};
	}

	namespace Reflection
	{
		class ClassDescriptor;
		class PropertyDescriptor;
		std::vector<ClassDescriptor*>& allClassDescriptors();
		std::vector<PropertyDescriptor*>& allPropertyDescriptors();
		void initPropertyRegistry();
	}

	namespace Network
	{
		// Unit-local signal descriptor ("Received") for Marker.
		static Reflection::SignalDesc<Marker, void(void)> event_Returned("Received");

		// Reads a marker id and fires the oldest pending marker's returned event.
		void Replicator::readMarker(RakNet::BitStream& inBitstream)
		{
			long markerId;
			inBitstream >> markerId;

			if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(
				    MESSAGE_INFO, "Received marker %d from %s", static_cast<int>(markerId), remotePlayerId.ToString());
			}

			event_Returned.fire(incomingMarkers.front().get());
			incomingMarkers.pop();
		}
	}
}

// Replicators whose disconnected flag is set.
void checkDisconnect(RBX::Instance* instance)
{
	RBX::Network::Replicator* repl = dynamic_cast<RBX::Network::Replicator*>(instance);

	if (repl && repl->disconnected)
	{
		repl->setParent(NULL);
	}
}

namespace RBX
{
	namespace Network
	{
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Color3& value);
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::Color3& value);
		template <typename T>
		void serialize(const Reflection::ConstProperty&, RakNet::BitStream&);
		template <typename T>
		void deserialize(Reflection::Property&, RakNet::BitStream&);
		template <>
		void serialize<std::string>(const Reflection::ConstProperty&, RakNet::BitStream&);
		template <>
		void deserialize<std::string>(Reflection::Property&, RakNet::BitStream&);
		template <>
		void serialize<BrickColor>(const Reflection::ConstProperty&, RakNet::BitStream&);
		template <>
		void deserialize<BrickColor>(Reflection::Property&, RakNet::BitStream&);

		XmlElement* Replicator::write()
		{
			return NULL;
		}

		bool Replicator::replicates(const Instance*) const
		{
			return true;
		}

		void Replicator::onSentMarker(long) {}

		bool Replicator::canSendItems()
		{
			return receivedGlobals;
		}

		Player* Replicator::findTargetPlayer()
		{
			return players ? players->getLocalPlayer() : 0;
		}

		// Drains incoming packets for a limited time and checks children for disconnection.
		void Peer::onEvent(const RunService* source, Heartbeat event)
		{
			double tick = G3D::System::getTick() + event.step / 5.0;

			do
			{
				Packet* packet = rakPeer->Receive();
				if (!packet)
					break;
				rakPeer->DeallocatePacket(packet);
			} while (G3D::System::getTick() < tick);

			for_eachChild(&checkDisconnect);
		}

				// Reads typed replication items from a packet until the terminator.
		void Replicator::readItems(RakNet::BitStream& stream)
		{
			Security::Impersonator impersonate(Security::Replicator);

			bool done = false;
			do
			{
				int value = 0;
				stream.ReadBits((unsigned char*)&value, 2, true);
				if (value < 1 || value > 3)
					stream.ReadBits((unsigned char*)&value, 32, true);

				switch (value)
				{
					case 1:
						readInstanceDelete(stream);
						break;
					case 2:
						readInstanceNew(stream);
						break;
					case 3:
						readChangedProperty(stream);
						break;
					case 4:
						readMarker(stream);
						break;
					case 0:
						done = true;
						break;
				}
				counter0 = value;
			} while (!done);
		}
	}
}

// Reassigns an object's guid and re-registers it.
void RBX::GuidItem<RBX::Instance>::setGuid(const RBX::Guid::Data& data)
{
	this->~GuidItem();
	guid.assign(data);
	registerGuid();
	onGuidChanged();
}

namespace RBX
{
	namespace Network
	{
		bool Replicator::isSerializePending(const Instance* instance) const
		{
			return pendingNewInstances.find(instance) != pendingNewInstances.end();
		}

		// Moves the heartbeat listener and Network stats item to the new provider.
		void Peer::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			if (oldProvider)
			{
				if (Stats::StatsService* stats = oldProvider->find<Stats::StatsService>())
				{
					boost::shared_ptr<Instance> network =
					    shared_from_polymorphic_downcast<Instance>(stats->findFirstChildByName("Network"));
					if (network)
						network->setParent(NULL);
				}
			}

			Listener<RunService, Heartbeat>* listener = this;
			if (oldProvider)
			{
				if (RunService* runService = oldProvider->find<RunService>())
					runService->Notifier<RunService, Heartbeat>::removeListener(listener);
			}

			Listener<RunService, Heartbeat>* newListener = this;
			if (newProvider)
			{
				if (RunService* runService = newProvider->find<RunService>())
					runService->Notifier<RunService, Heartbeat>::addListener(newListener);

				if (Stats::StatsService* stats = newProvider->find<Stats::StatsService>())
				{
					boost::shared_ptr<Stats::Item> item = Creatable<Instance>::create<Stats::Item>();
					item->setName("Network");
					item->setParent(stats);
					item->createBoundChildItem(*profilePacketsThread);
				}
			}
		}

		// Applies the configured send rate limit and simulated ping to the peer.
		void Peer::updateNetworkSimulator()
		{
			rakPeer->ApplyNetworkSimulator(NetworkSettings::singleton().maxSendBPS,
			    NetworkSettings::singleton().minExtraPing, NetworkSettings::singleton().extraPingVariance);
		}

		Reflection::SignalDesc<Replicator, void(std::string, bool)> Replicator::event_Disconnection(
		    "Disconnection", "peer", "lostConnection");

		// Sets up the replicator for a remote peer, including the physics sender and statistics.
		Replicator::Replicator(SystemAddress remotePlayerId, RakPeerInterface* peer)
		    : lastSendTime(G3D::System::time()),
		      players(NULL),
		      sendPhysicsEnabled(false),
		      deserializeProperty(NULL),
		      removingInstance(NULL),
		      profileReplication(new Profiling::CodeProfiler("Replication")),
		      profileDataListening(new Profiling::CodeProfiler("Data Listening")),
		      profileDataIn(new Profiling::CodeProfiler("Data In")),
		      profileDataOut(new Profiling::CodeProfiler("Data Out")),
		      profilePhysicsIn(new Profiling::CodeProfiler("Physics In")),
		      profilePhysicsOut(new Profiling::CodeProfiler("Physics Out")),
		      profileStep(new Profiling::CodeProfiler("Step")),
		      profileWrite(new Profiling::CodeProfiler("Write")),
		      profileBitsReceived(new Profiling::CountProfiler("Bits Received")),
		      profileBitsSent(new Profiling::CountProfiler("Bits Sent")),
		      profileUnsplitMessagesSent(new Profiling::CountProfiler("Unsplit Messages Sent")),
		      profileSplitMessagesSent(new Profiling::CountProfiler("Split Messages Sent")),
		      receivedGlobals(false),
		      disconnected(false),
		      peer(peer),
		      remotePlayerId(remotePlayerId),
		      counter0(0),
		      lastReceivedName(NULL)
		{
			switch (NetworkSettings::singleton().physicsSendMethod)
			{
				case NetworkSettings::ErrorComputation:
					physicsSender.reset(new PhysicsSender(this));
					break;
				case NetworkSettings::RoundRobin:
					physicsSender.reset(new RoundRobinPhysicsSender(this));
					break;
			}

			switch (NetworkSettings::singleton().physicsReceiveMethod)
			{
				case NetworkSettings::Direct:
					physicsReceiver.reset(new DirectPhysicsReceiver(this));
					break;
				case NetworkSettings::Interpolation:
					physicsReceiver.reset(new InterpolatingPhysicsReceiver(this));
					break;
			}

			if (peer)
				peer->AttachPlugin(this);

			Instance::setName(remotePlayerId.ToString(true));

			profileDataListening->parent = profileReplication.get();
			profileDataIn->parent = profileReplication.get();
			profileDataOut->parent = profileReplication.get();
			profilePhysicsIn->parent = profileReplication.get();
			profilePhysicsOut->parent = profileReplication.get();
			profileStep->parent = profilePhysicsOut.get();
			profileWrite->parent = profilePhysicsOut.get();
		}

		Replicator::~Replicator()
		{
			if (peer)
				peer->DetachPlugin(this);
		}

		// Sends a marker the remote side echoes back and returns it for waiting on.
		boost::shared_ptr<Reflection::DescribedBase> Replicator::sendMarker()
		{
			boost::shared_ptr<Marker> marker = Marker::newMarker();

			long id = reinterpret_cast<long>(marker.get());

			RakNet::BitStream bitStream;
			bitStream << static_cast<unsigned char>(ID_REQUEST_MARKER);
			bitStream << static_cast<int>(id);

			if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(
				    MESSAGE_INFO, "Replicator: Requesting Marker %d of %s", static_cast<int>(id), remotePlayerId.ToString());
			}

			incomingMarkers.push(marker);
			peer->Send(&bitStream, HIGH_PRIORITY, RELIABLE, 0, remotePlayerId, false);

			return marker;
		}

		static Reflection::BoundFuncDesc<Replicator, boost::shared_ptr<Reflection::DescribedBase>(), 0> f_sendMarker(
		    &Replicator::sendMarker, "SendMarker", Reflection::FunctionDescriptor::AnyCaller);

		const char sPeer[] = "NetworkPeer";

		Peer::Peer() : profilePacketsThread(new Profiling::CodeProfiler("Packets Thread"))
		{
			rakPeer.reset(new ProfiledRakPeer(profilePacketsThread.get()));
			rakPeer->AttachPlugin(this);
		}

		Peer::~Peer()
		{
			rakPeer->DetachPlugin(this);
		}

		RakPeerInterface* Peer::peerInterface()
		{
			return rakPeer.get();
		}
	}
}

// Writes RakNet's packet log to a CSV file.
class FilePacketLogger : public PacketLogger
{
private:
	FILE* packetLogFile;

public:
	FilePacketLogger(RBX::Network::Peer*);
	virtual ~FilePacketLogger();
	virtual void OnAttach(RakPeerInterface* peer);
	virtual void WriteLog(const char*);
	virtual char* UserIDTOString(unsigned char id);
};

FilePacketLogger::~FilePacketLogger()
{
	if (packetLogFile)
		fclose(packetLogFile);
}

// Opens a numbered CSV packet log next to the normal log file.
FilePacketLogger::FilePacketLogger(RBX::Network::Peer* peer) : packetLogFile(NULL)
{
	char filename[256];

	std::string pathName = RBX::Log::current()->logFile;
	pathName.erase(pathName.rfind('\\') + 1);

	sprintf(filename, "PacketLog%i.csv", RakNet::GetTime());
	pathName += filename;

	packetLogFile = fopen(pathName.c_str(), "wt");

	if (packetLogFile)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "Logging packets to %s", pathName.c_str());
	}
	else
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, "Failed to create log file %s", pathName.c_str());
	}
}

namespace RBX
{
	namespace Network
	{
		// Attaches or detaches the packet logger on the peer.
		void Peer::logPackets(bool value)
		{
			if (!value)
			{
				if (logger)
				{
					rakPeer->DetachPlugin(logger.get());
					logger.reset();
				}
			}
			else
			{
				logger.reset(new FilePacketLogger(this));
				rakPeer->AttachPlugin(logger.get());
			}
		}

		bool Peer::askAddChild(const Instance* instance) const
		{
			return dynamic_cast<const Replicator*>(instance) != NULL;
		}

		static Reflection::BoundFuncDesc<Peer, void(bool), 1> f_logPackets(
		    &Peer::logPackets, "LogPackets", "value", Reflection::FunctionDescriptor::AnyCaller);
	}

	// reflection/member.h only declares this; defined here so that it is inlined.
	template <>
	inline Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::ConstIterator&
	Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::ConstIterator::operator++()
	{
		++iter;
		return *this;
	}

	namespace Network
	{
		const Instance* Replicator::getDefault(const Name& className)
		{
			Security::Impersonator impersonate(Security::Replicator);

			std::map<const Name*, boost::shared_ptr<Instance> >::iterator iter = defaultObjects.find(&className);

			if (iter == defaultObjects.end())
			{
				boost::shared_ptr<Instance> instance = AbstractFactoryProduct<Instance>::create(className);

				if (!instance)
				{
					StandardOut::singleton()->print(
					    MESSAGE_ERROR, "Replication: Can't create default object of type %s", className.c_str());
				}

				defaultObjects[&className] = instance;
				return instance.get();
			}
			else
			{
				return iter->second.get();
			}
		}

		SharedStringDictionary& Replicator::getSharedDictionary(const Reflection::PropertyDescriptor& descriptor)
		{
			std::map<const Reflection::PropertyDescriptor*, boost::shared_ptr<SharedStringDictionary> >::iterator iter =
			    strings.find(&descriptor);

			if (iter == strings.end())
			{
				boost::shared_ptr<SharedStringDictionary> result(new SharedStringDictionary);

				strings[&descriptor] = result;
				return *result;
			}
			else
			{
				return *iter->second;
			}
		}

		// Writes a property value to the bit stream according to its type.
		void Replicator::serializeValue(const Reflection::ConstProperty& property, bool, RakNet::BitStream& stream)
		{
			if (property.getDescriptor().type == Reflection::Type::singleton<std::string>())
				getSharedDictionary(property.getDescriptor()).serializeString(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<bool>())
				stream << property.getValue<bool>();
			else if (property.getDescriptor().type == Reflection::Type::singleton<int>())
				stream << property.getValue<int>();
			else if (property.getDescriptor().type == Reflection::Type::singleton<float>())
				stream << property.getValue<float>();
			else if (property.getDescriptor().type == Reflection::Type::singleton<double>())
				serialize<double>(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<BrickColor>())
				serialize<BrickColor>(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Color3>())
				serialize<G3D::Color3>(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Vector3>())
			{
				if (&property.getDescriptor() == &PartInstance::prop_Size)
					writeBrickVector(stream, property.getValue<G3D::Vector3>());
				else
					serialize<G3D::Vector3>(property, stream);
			}
			else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::CoordinateFrame>())
				serialize<G3D::CoordinateFrame>(property, stream);
			else if (dynamic_cast<const Reflection::EnumPropertyDescriptor*>(&property.getDescriptor()))
				serializeEnum(property, stream);
			else if (dynamic_cast<const Reflection::RefPropertyDescriptor*>(&property.getDescriptor()))
				serializeRef(property, stream);
			else if (property.getDescriptor().type == Reflection::Type::singleton<ContentId>())
				serialize<std::string>(property, stream);
		}

		// Logs a bool property that was written.
		static __forceinline void printWriteBool(const Reflection::PropertyDescriptor& descriptor)
		{
			StandardOut::singleton()->print(MESSAGE_INFO, "   write %s %s, 1 bit", descriptor.type.name.c_str(), descriptor.name.c_str());
		}

		// Logs a changed property and the number of bits it took.
		static __forceinline void printWriteBits(
		    const Reflection::PropertyDescriptor& descriptor, const RakNet::BitStream& stream, int startBits)
		{
			StandardOut::singleton()->print(MESSAGE_INFO, "   write %s %s, %d bits", descriptor.type.name.c_str(),
			    descriptor.name.c_str(), stream.GetNumberOfBitsUsed() - startBits);
		}

		// Writes an instance's replicated properties, compared against the class defaults.
		void Replicator::writeProperties(const Instance* instance, RakNet::BitStream& stream)
		{
			const Instance* defaultInstance = getDefault(instance->getClassName());

			Reflection::ConstPropertyIterator iter = instance->properties_begin();
			Reflection::ConstPropertyIterator end = instance->properties_end();
			for (; iter != end; ++iter)
			{
				const Reflection::PropertyDescriptor& descriptor = iter.getDescriptor();
				Reflection::ConstProperty property(descriptor, instance);
				if (descriptor.canStreamWrite() && &descriptor != &Instance::propParent)
				{
					const type_info& ti = descriptor.type.type;
					if (typeid(bool) == ti)
					{
						serializeValue(property, false, stream);
						if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
							printWriteBool(descriptor);
					}
					else if (defaultInstance && descriptor.equalValues(instance, defaultInstance))
					{
						stream << true;
						if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
							StandardOut::singleton()->print(MESSAGE_INFO, "   write %s %s, 1 bit (default)",
							    descriptor.type.name.c_str(), descriptor.name.c_str());
					}
					else
					{
						int bits = stream.GetNumberOfBitsUsed();
						stream << false;
						serializeValue(property, false, stream);
						if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
							printWriteBits(descriptor, stream, bits);
					}
				}
			}
		}

		// Refreshes ping, queue and bandwidth statistics.
		void Replicator::ReplicatorStatsItem::update()
		{
			if (replicator->peer)
			{
				ping->formatValue(replicator->peer->GetLastPing(replicator->remotePlayerId), "%d avg:%d best:%d",
				    replicator->peer->GetLastPing(replicator->remotePlayerId),
				    replicator->peer->GetAveragePing(replicator->remotePlayerId),
				    replicator->peer->GetLowestPing(replicator->remotePlayerId));

				waitingRefs->formatValue(replicator->waitItems.size());

				// The quotient is kept in double precision for both uses.
				double ratio = static_cast<float>(statistics->messagesTotalBitsResent) / statistics->totalBitsSent;
				packetLoss->formatValue(ratio, "%.1g%%", ratio * 100.0);

				instanceSize->formatMem(instanceCount != 0 ? instanceBits / (instanceCount * 8) : 0);
			}
		}

		// Builds the stats tree items for one network connection.
		Replicator::ReplicatorStatsItem::ReplicatorStatsItem(
		    const boost::shared_ptr<Replicator>& replicator, const RakNetStatistics* statistics)
		    : replicator(replicator), statistics(statistics), instanceCount(0), instanceBits(0)
		{
			ping = createChildItem("Ping");
			Item* bitsSent = createBoundChildItem(*replicator->profileBitsSent);
			bitsSent->createBoundChildItem<bool>("Bandwidth Exceeded", statistics->bandwidthExceeded);

			packetLoss = createChildItem("Packet Loss");
			createBoundChildItem(*replicator->profileBitsReceived);
			createBoundChildItem(*replicator->profileUnsplitMessagesSent);
			createBoundChildItem(*replicator->profileSplitMessagesSent);

			Item* rep = createBoundChildItem(*replicator->profileReplication);
			rep->createBoundChildItem(*replicator->profileDataListening);
			rep->createBoundChildItem(*replicator->profileDataOut);
			Item* physicsOut = rep->createBoundChildItem(*replicator->profilePhysicsOut);
			physicsOut->createBoundChildItem(*replicator->profileStep);
			physicsOut->createBoundChildItem(*replicator->profileWrite);
			rep->createBoundChildItem(*replicator->profileDataIn);
			rep->createBoundChildItem(*replicator->profilePhysicsIn);

			instanceSize = rep->createChildItem("Instance size (In)");
			waitingRefs = rep->createChildItem("Waiting Refs");
		}

		// Recreates the replicator's statistics items under the Network entry.
		void Replicator::createStatsItems(Stats::StatsService* stats)
		{
			if (statsItem)
			{
				statsItem->setParent(NULL);
				statsItem.reset();
			}

			if (stats)
			{
				boost::shared_ptr<Stats::Item> network =
				    shared_from_polymorphic_downcast<Stats::Item>(stats->findFirstChildByName("Network"));

				if (network)
				{
					statsItem = Creatable<Instance>::create<ReplicatorStatsItem>(
					    shared_from(this), peer->GetStatistics(remotePlayerId));
					statsItem->setName(getName());
					statsItem->setParent2(network);
				}
			}
		}
	}

	// reflection/member.h only declares this; readProperties inlines it.
	template <>
	inline Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::Iterator&
	Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::Iterator::operator++()
	{
		++iter;
		return *this;
	}

	namespace Network
	{
		// Terminates and sends a partly filled packet, then resets the stream.
		Replicator::ItemSender::~ItemSender()
		{
			int bytesUsed = bitStream.GetNumberOfBytesUsed();
			if (bytesUsed > 0)
			{
				Item::writeItemType(bitStream, Item::ItemTypeEnd);
				peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, replicator.remotePlayerId, false);
			}
			bitStream.Reset();
		}

		// Writes an item type in 2 bits, or as the 2-bit escape 0 followed by the full 32-bit value.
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

		// Writes a replication marker into the stream and records it as sent.
		void Replicator::MarkerItem::write(RakNet::BitStream& bitStream)
		{
			writeItemType(bitStream, ItemTypeMarker);
			bitStream << static_cast<int>(id);

			if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(
				    MESSAGE_INFO, "Replication: Sending marker %d to %s", id, replicator.remotePlayerId.ToString(true));
			}

			replicator.onSentMarker(id);
		}

		// True if the object should be removed when the peer disconnects.
		bool Replicator::remoteDeleteOnDisconnect(const Instance* instance) const
		{
			if (instance->isDescendentOf(players))
				return true;

			if (instance == Players::findLocalCharacter(instance))
				return true;

			return false;
		}

		// Sends a changed property value for a replicated object.
		void Replicator::ChangePropertyItem::write(RakNet::BitStream& bitStream)
		{
			if (replicator.containerConnections.find(instance.get()) != replicator.containerConnections.end())
			{
				writeItemType(bitStream, ItemTypeChangeProperty);

				replicator.serializeId(bitStream, instance.get());
				replicator.propNames.send(bitStream, &desc);

				if (NetworkSettings::singleton().printProperties)
				{
					// INFERRED: the 2008 getGuid() registers the guid before returning it.
					StandardOut::singleton()->print(MESSAGE_INFO, "Replication: %s:%s.%s >> %s",
					    instance->getClassName().c_str(), instance->getGuid().readableString(4).c_str(),
					    desc.name.c_str(), replicator.remotePlayerId.ToString(true));
				}

				replicator.serializeValue(Reflection::ConstProperty(desc, instance.get()), true, bitStream);
			}
		}

		Replicator::NewInstanceItem::NewInstanceItem(
		    Replicator& replicator, const boost::shared_ptr<Instance>& instance)
		    : Item(replicator), instance(instance)
		{
			replicator.pendingNewInstances.insert(instance.get());
		}

		Replicator::DeleteInstanceItem::DeleteInstanceItem(
		    Replicator& replicator, const boost::shared_ptr<const Instance>& instance)
		    : Item(replicator), instance(instance)
		{
			replicator.pendingDeleteInstances.insert(instance.get());
		}

		// Sends a delete notice for an object that was pending removal.
		void Replicator::DeleteInstanceItem::write(RakNet::BitStream& bitStream)
		{
			if (replicator.pendingDeleteInstances.erase(instance.get()))
			{
				if (!instance)
				{
					StandardOut::singleton()->print(
					    MESSAGE_ERROR, "Replication: ~NULL >> %s", replicator.remotePlayerId.ToString(true));
					return;
				}

				try
				{
					writeItemType(bitStream, ItemTypeDelete);
					replicator.serializeId(bitStream, instance.get());

					if (NetworkSettings::singleton().printInstances)
					{
						StandardOut::singleton()->print(MESSAGE_INFO, "Replication: ~%s:%s >> %s",
						    instance->getClassName().c_str(),
						    instance->getGuid().readableString(4).c_str(),
						    replicator.remotePlayerId.ToString(true));
					}
				}
				catch (std::runtime_error& e)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Replication: ~%s >> %s, %s",
					    instance->getClassName().c_str(), replicator.remotePlayerId.ToString(true), e.what());
				}
			}
		}

		inline bool Replicator::removeFromPendingNewInstances(const Instance* instance)
		{
			return pendingNewInstances.erase(instance) != 0;
		}

		// Stops listening to an instance and all its descendants.
		bool Replicator::disconnectReplicationData(boost::shared_ptr<Instance> instance)
		{
			if (!instance)
				return false;

			std::map<const Instance*, ReplicationData>::iterator iter = containerConnections.find(instance.get());
			if (iter == containerConnections.end())
				return false;

			instance->visitChildren(boost::bind(&Replicator::disconnectReplicationData, this, _1));

			closeReplicationItem(*iter);
			containerConnections.erase(iter);
			return true;
		}

		// Sends the new parent, or a delete if the object left the replicated tree.
		void Replicator::onParentChanged(boost::shared_ptr<Instance> instance)
		{
			if (containerConnections.find(instance->getParent()) != containerConnections.end())
			{
				pendingItems.push_back(
				    boost::shared_ptr<Item>(new ChangePropertyItem(*this, instance, Instance::propParent)));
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

		// Logs a bool property that was read.
		static __forceinline void printReadBool(const Reflection::PropertyDescriptor& descriptor)
		{
			StandardOut::singleton()->print(MESSAGE_INFO, "   read %s %s, 1 bit", descriptor.type.name.c_str(), descriptor.name.c_str());
		}

		// Reads every streamable property of a new instance from the stream.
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
					const type_info& ti = descriptor.type.type;
					if (typeid(bool) == ti)
					{
						bool value;
						stream >> value;
						if (property.getInstance())
							property.setValue<bool>(value);
						if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
							printReadBool(descriptor);
					}
					else
					{
						bool equalValues;
						stream >> equalValues;
						if (equalValues)
						{
							if (NetworkSettings::singleton().printInstances &&
							    NetworkSettings::singleton().printProperties)
								StandardOut::singleton()->print(MESSAGE_INFO, "   read %s %s, 1 bit (default)",
								    descriptor.type.name.c_str(), descriptor.name.c_str());
						}
						else
						{
							int bits = stream.GetReadOffset();
							deserializeValue(stream, property);
							if (NetworkSettings::singleton().printInstances &&
							    NetworkSettings::singleton().printProperties)
								StandardOut::singleton()->print(MESSAGE_INFO, "   read %s %s, %d bits",
								    descriptor.type.name.c_str(), descriptor.name.c_str(),
								    stream.GetReadOffset() - bits + 1);
						}
					}
				}
			}
		}

		// Reads one property value from the stream according to its type.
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

		// Reads a property change and applies it to the referenced object.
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
				    instance ? instance->getClassName().c_str() : "?", id.readableString(4).c_str(),
				    descriptor->name.c_str(), remotePlayerId.ToString(true));
			}

			if (!replicates(instance))
			{
				StandardOut::singleton()->print(MESSAGE_WARNING, "Replication rejected property: %s-%s.%s << %s",
				    instance ? instance->getClassName().c_str() : "?", id.readableString(4).c_str(),
				    descriptor->name.c_str(), remotePlayerId.ToString(true));
				instance = NULL;
			}

			Reflection::Property property(*descriptor, instance);
			deserializeValue(stream, property);
			lastReceivedName = &descriptor->name;
		}

		boost::shared_ptr<Instance> Replicator::getPlayer()
		{
			return shared_from(findTargetPlayer());
		}

		bool Replicator::wantReplicate(const Instance* source) const
		{
			return dynamic_cast<const Camera*>(source) == NULL ? true : false;
		}

		// Closes the peer connection and removes the replicator.
		void Replicator::closeConnection()
		{
			if (peer)
				peer->CloseConnection(remotePlayerId, true);
			setParent(NULL);
		}

		// Asks the server to spawn a character for the local player.
		void Replicator::requestCharacter()
		{
			if (!peer)
				throw std::runtime_error("Attempting to send a Character request without a connection");

			Player* player = findTargetPlayer();
			if (!player)
				throw std::runtime_error("Attempting to send a Character request without a local Player");

			RakNet::BitStream bitStream;
			bitStream << static_cast<unsigned char>(ID_REQUEST_CHARACTER);

			serializeId(bitStream, player);

			if (NetworkSettings::singleton().printInstances)
			{
				// INFERRED: getGuid registers the guid before it is copied.
				Guid::Data id;
				player->getGuid().extract(id);

				StandardOut::singleton()->print(
				    MESSAGE_INFO, "Replicator: Requesting character for %s", id.readableString(4).c_str());
			}

			peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, remotePlayerId, false);
		}

		template <class Descriptor>
		void DescriptorDictionary<Descriptor>::send(RakNet::BitStream& bitStream, const Descriptor* descriptor)
		{
			int index = dictionary.find(descriptor)->second;
			bitStream.WriteBits((const unsigned char*)&index, bits, true);
		}

		void Replicator::closeReplicationItem(const std::pair<const Instance* const, ReplicationData>& item)
		{
			item.second.connection0.disconnect();
			item.second.connection1.disconnect();
			if (item.second.removeOnClose)
				item.second.instance->setParent(NULL);
		}

		static Reflection::BoundFuncDesc<Replicator, void(), 0> f_requestCharacter(
		    &Replicator::requestCharacter, "RequestCharacter", Reflection::FunctionDescriptor::AnyCaller);
		static Reflection::BoundFuncDesc<Replicator, void(), 0> f_closeConnection(
		    &Replicator::closeConnection, "CloseConnection", Reflection::FunctionDescriptor::AnyCaller);
		static Reflection::BoundFuncDesc<Replicator, boost::shared_ptr<Instance>(), 0> f_getPlayer(
		    &Replicator::getPlayer, "GetPlayer", Reflection::FunctionDescriptor::AnyCaller);
	}
}

void FilePacketLogger::OnAttach(RakPeerInterface* peer)
{
	PacketLogger::OnAttach(peer);
	LogHeader();
}

// Appends a line to the packet log.
void FilePacketLogger::WriteLog(const char* str)
{
	if (packetLogFile)
	{
		fputs(str, packetLogFile);
		fputs("\n", packetLogFile);
	}
}

// Returns the name of a game packet id for logging.
char* FilePacketLogger::UserIDTOString(unsigned char id)
{
	switch (id)
	{
		case RBX::Network::ID_SET_GLOBALS:
			return "ID_SET_GLOBALS";
		case RBX::Network::ID_REQUEST_CHARACTER:
			return "ID_REQUEST_CHARACTER";
		case RBX::Network::ID_DATA:
			return "ID_DATA";
		case RBX::Network::ID_REQUEST_MARKER:
			return "ID_REQUEST_MARKER";
		case RBX::Network::ID_PHYSICS:
			return "ID_PHYSICS";
		case RBX::Network::ID_CHAT_ALL:
			return "ID_CHAT_ALL";
		case RBX::Network::ID_REPORT_ABUSE:
			return "ID_REPORT_ABUSE";
		default:
			return "Unknown";
	}
}

namespace RBX
{
	namespace Network
	{
		const char sMarker[] = "NetworkMarker";

		static Reflection::SignalDesc<Marker, void(void)> event_Received("Received");

		// Logs a reference to an unknown object, then crashes on purpose; built without optimisation so that the crash dump keeps
		// the id's parts.
#pragma optimize("", off)
		void reportNullBinding(Guid::Data id, int counter, const Name* lastName)
		{
			StandardOut::singleton()->print(
			    MESSAGE_INFO, "Replicator: Last item %d, Last name %s", counter, lastName ? lastName->c_str() : "NULL");
			StandardOut::singleton()->print(
			    MESSAGE_ERROR, "Replicator: Can't find object for %s:%d", id.scope->c_str(), id.index);

			int index = id.index;
			BOOL isLocal = id.scope == &Guid::getLocalScope();
			do
			{
				int* crash = NULL;
				*crash = crash[1];
			} while (false);
		}
#pragma optimize("", on)

		const char sReplicator[] = "NetworkReplicator";
	}

	class Workspace : public Instance
	{
	};

	namespace Network
	{
		// Handles timestamped packets, passing on everything but physics updates.
		PluginReceiveResult Replicator::OnReceive_ID_TIMESTAMP(Packet* packet)
		{
			RakNet::BitStream bitStream(packet->data, packet->length, false);
			bitStream.IgnoreBits(8);
			unsigned int timeStamp;
			bitStream >> timeStamp;
			unsigned char id;
			bitStream >> id;
			if (id != ID_PHYSICS)
				return RR_CONTINUE_PROCESSING;
			Profiling::Mark mark(*profilePhysicsIn, false);
			physicsReceiver->receivePacket(bitStream, timeStamp);
			return RR_STOP_PROCESSING_AND_DEALLOCATE;
		}

		// Handles incoming packets from this peer by message type.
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
						case ID_NEW_INCOMING_CONNECTION:
						{
							RakNet::BitStream bitStream;
							bitStream << static_cast<unsigned char>(ID_DICTIONARIES);
							classNames.send(bitStream);
							propNames.send(bitStream);
							peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, remotePlayerId, false);
						}
						break;
						case ID_DICTIONARIES:
						{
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
						case ID_REQUEST_MARKER:
						{
							RakNet::BitStream inBitstream(packet->data, packet->length, false);
							inBitstream.IgnoreBits(8);
							long id;
							inBitstream >> id;
							pendingItems.push_back(boost::shared_ptr<Item>(new MarkerItem(*this, id)));
						}
							return RR_STOP_PROCESSING_AND_DEALLOCATE;
						case ID_SET_GLOBALS:
						{
							RakNet::BitStream inBitstream(packet->data, packet->length, false);
							inBitstream.IgnoreBits(8);
							std::string scope;
							inBitstream >> scope;
							if (Name::lookup(scope) == Guid::getLocalScope())
								throw std::exception("Remote peer is running in the same process");
							std::vector<Instance*>::iterator end = replicationContainers.end();
							for (std::vector<Instance*>::iterator iter = replicationContainers.begin(); iter != end;
							    ++iter)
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

		// Drops all replication state and hooks up containers in the new game.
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

		// Queues a property change to send, unless it came from the network itself.
		void Replicator::onPropertyChanged(
		    boost::shared_ptr<Instance> instance, const Reflection::PropertyDescriptor* descriptor)
		{
			Profiling::Mark mark(*profileReplication, false);
			Profiling::Mark mark2(*profileDataListening, false);

			if (instance.get() == removingInstance)
				return;

			// INFERRED: Property::operator== is inline in the 2008 build (descriptor, then instance compare); the native
			// property.h declares it out of line, so the two compares are spelled here.
			if (deserializeProperty)
			{
				Reflection::DescribedBase* object = instance.get();
				if (descriptor == &deserializeProperty->getDescriptor() &&
				    object == deserializeProperty->getInstance())
					return;
			}

			if (isSerializePending(instance.get()))
				return;

			if (descriptor == &Instance::propParent)
			{
				onParentChanged(instance);
				return;
			}

			if (!descriptor->canStreamWrite())
				return;

			Player* targetPlayer = findTargetPlayer();

			if (targetPlayer && targetPlayer->getCharacter() &&
			    instance->isDescendentOf(targetPlayer->getCharacter()))
				pendingItems.push_front(boost::shared_ptr<Item>(new ChangePropertyItem(*this, instance, *descriptor)));
			else
				pendingItems.push_back(boost::shared_ptr<Item>(new ChangePropertyItem(*this, instance, *descriptor)));
		}

		// Sends a newly added object with its class and properties.
		void Replicator::NewInstanceItem::write(RakNet::BitStream& bitStream)
		{
			if (replicator.pendingNewInstances.erase(instance.get()) == 0)
				return;

			Item::writeItemType(bitStream, Item::ItemTypeNew);
			replicator.serializeId(bitStream, instance.get());
			if (NetworkSettings::singleton().printInstances)
				// INFERRED: guid registered inside the argument list as in ChangePropertyItem::write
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

		// Packs queued items into a packet up to a size limit and sends it.
		// INFERRED: the client's ItemSender, with its byte budget and result.
		template <class Item>
		struct PacketSender
		{
			Replicator& replicator;
			RakPeerInterface* peer;
			RakNet::BitStream bitStream;
			unsigned int maxBytes;
			bool sent;

			PacketSender(Replicator& replicator, RakPeerInterface* peer)
			    : replicator(replicator), peer(peer),
			      maxBytes(peer->GetMTUSize(replicator.remotePlayerId) - NetworkSettings::singleton().replicationMtuAdjust),
			      sent(false)
			{
			}

			~PacketSender()
			{
				int bytesUsed = bitStream.GetNumberOfBytesUsed();
				if (bytesUsed > 0)
				{
					Item::writeItemType(bitStream, Item::ItemTypeEnd);
					peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, replicator.remotePlayerId, false);
				}
				bitStream.Reset();
			}
		};

		// Sends queued items until the packet is full.
		bool Replicator::sendItems()
		{
			if (!canSendItems())
				return false;

			Profiling::Mark mark(*profileDataOut, false);

			PacketSender<Item> sender(*this, peer);

			while (pendingItems.size() > 0)
			{
				boost::shared_ptr<Item> item = pendingItems.front();
				if (item)
				{
					if (sender.bitStream.GetNumberOfBytesUsed() >= sender.maxBytes)
						break;
					if (sender.bitStream.GetNumberOfBitsUsed() == 0)
						sender.bitStream << static_cast<unsigned char>(ID_DATA);
					item->write(sender.bitStream);
					sender.sent = true;
				}
				pendingItems.pop_front();
			}

			return sender.sent;
		}

		// Sends queued items and physics at the configured rate.
		void Replicator::Update(RakPeerInterface* peer)
		{
			PluginInterface::Update(peer);

			// INFERRED: a member of Replicator that the header does not declare.
			struct PhysicsPacket
			{
				int send(int maxPackets)
				{
					Replicator* replicator = reinterpret_cast<Replicator*>(this);
					Profiling::Mark mark(*replicator->profilePhysicsOut, false);
					Profiling::Mark mark2(*replicator->profileWrite, false);
					return replicator->physicsSender->sendPackets(maxPackets);
				}
			};

			if (getParent())
			{
				Profiling::Mark mark(*profileReplication, false);
				G3D::RealTime t = G3D::System::getLocalTime();

				if (lastSendTime + 1.0f / NetworkSettings::singleton().sendRate < t)
				{
					bool sendPhysics = sendPhysicsEnabled;
					if (sendPhysics)
					{
						Profiling::Mark mark2(*profilePhysicsOut, false);
						Profiling::Mark mark3(*profileStep, false);
						physicsSender->step();
					}

					RakNetStatistics* statistics = peer->GetStatistics(remotePlayerId);
					if (statistics)
					{
						profileBitsReceived->sample(statistics->bitsReceived);
						profileBitsSent->sample(statistics->totalBitsSent);
						profileUnsplitMessagesSent->sample(statistics->numberOfUnsplitMessages);
						profileSplitMessagesSent->sample(statistics->numberOfSplitMessages);

						int budget = NetworkSettings::singleton().maxSendBuffer;
						budget -= statistics->messageSendBuffer[MEDIUM_PRIORITY] + statistics->messageSendBuffer[HIGH_PRIORITY];
						if (budget >= 1 && !statistics->bandwidthExceeded)
						{
							if (sendPhysics)
								budget -= reinterpret_cast<PhysicsPacket*>(this)->send(1);
							if (sendItems())
								--budget;
							if (sendPhysics)
								reinterpret_cast<PhysicsPacket*>(this)->send(budget);
							lastSendTime = t;
						}

						if (NetworkSettings::singleton().printPacketBuffer)
						{
							size_t sendBuffer = statistics->messageSendBuffer[MEDIUM_PRIORITY] + statistics->messageSendBuffer[HIGH_PRIORITY] * 2;
							if (sendBuffer > NetworkSettings::singleton().maxSendBuffer)
								StandardOut::singleton()->print(MESSAGE_WARNING, "SendBuffer = %d", sendBuffer);
							else if (sendBuffer > 0)
								StandardOut::singleton()->print(MESSAGE_INFO, "SendBuffer = %d", sendBuffer);
						}
					}

					if (!sendPhysics)
					{
						Profiling::Mark mark4(*profilePhysicsIn, false);
						physicsReceiver->step(RakNet::GetTime());
					}
				}
			}
		}

		RakNet::BitStream& operator<<(RakNet::BitStream& stream, unsigned int value);
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const std::string& value);
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, std::string& value);
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, int& value);
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned int& value);
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, long& value);

		// Returns the number of bits needed to hold a value.
		static int calcBits(unsigned int n)
		{
			int b = -1;
			while (n > 0)
			{
				n >>= 1;
				++b;
			}
			return b + 1;
		}

		static std::vector<Reflection::ClassDescriptor*>& registry(const Reflection::ClassDescriptor*)
		{
			return Reflection::allClassDescriptors();
		}

		static std::vector<Reflection::PropertyDescriptor*>& registry(const Reflection::PropertyDescriptor*)
		{
			return Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::allDescriptors();
		}

		// Numbers every registered descriptor and works out how many bits an index needs.
		template<class Descriptor>
		DescriptorDictionaryBase<Descriptor>::DescriptorDictionaryBase()
		{
			typename std::vector<Descriptor*>::const_iterator iter = registry((const Descriptor*)0).begin();
			typename std::vector<Descriptor*>::const_iterator end = registry((const Descriptor*)0).end();
			for (; iter != end; iter++)
			{
				const Descriptor* key = *iter;
				dictionary[key] = (int)dictionary.size();
				bits = calcBits(dictionary.size());
			}
		}

		template<class Descriptor>
		DescriptorDictionary<Descriptor>::DescriptorDictionary()
		{
		}

		template DescriptorDictionary<Reflection::ClassDescriptor>::DescriptorDictionary();
		template DescriptorDictionary<Reflection::PropertyDescriptor>::DescriptorDictionary();

		// INFERRED: non-virtual members of DescriptorDictionary.
		struct DictionaryName
		{
			std::string name(const Reflection::ClassDescriptor* d) const { return d->name.toString(); }
			std::string name(const Reflection::PropertyDescriptor* d) const { return d->owner.name.toString() + "." + d->name.toString(); }
		};

		// Sends the class name dictionary.
		template <>
		void DescriptorDictionary<Reflection::ClassDescriptor>::send(RakNet::BitStream& out)
		{
			out << static_cast<unsigned int>(dictionary.size());
			for (std::map<const Reflection::ClassDescriptor*, int>::iterator it = dictionary.begin();
			    it != dictionary.end(); ++it)
			{
				int index = it->second;
				out << index;
				std::string text = reinterpret_cast<DictionaryName*>(this)->name(it->first);
				out << text;
			}
		}

		// Sends the property name dictionary.
		template <>
		void DescriptorDictionary<Reflection::PropertyDescriptor>::send(RakNet::BitStream& out)
		{
			out << static_cast<unsigned int>(dictionary.size());
			for (std::map<const Reflection::PropertyDescriptor*, int>::iterator it = dictionary.begin();
			    it != dictionary.end(); ++it)
			{
				int index = it->second;
				out << index;
				std::string text = reinterpret_cast<DictionaryName*>(this)->name(it->first);
				out << text;
			}
		}

		// INFERRED: members of the dictionary receivers.
		struct ClassReceiver : DescriptorDictionary<Reflection::ClassDescriptor>::Receiver
		{
			void learn(std::string name, int id);
		};
		struct PropertyReceiver : DescriptorDictionary<Reflection::PropertyDescriptor>::Receiver
		{
			void learn(std::string name, int id);
		};

		// Resolves one received class name.
		void ClassReceiver::learn(std::string name, int id)
		{
			const Name& n = Name::lookup(name);
			for (std::vector<Reflection::ClassDescriptor*>::const_iterator it = Reflection::allClassDescriptors().begin();
			    it != Reflection::allClassDescriptors().end(); ++it)
			{
				if ((*it)->name == n)
				{
					descriptors[id] = *it;
					return;
				}
			}
			descriptors[id] = NULL;
		}

		// Resolves one received "Class.property" name.
		void PropertyReceiver::learn(std::string name, int id)
		{
			std::vector<std::string> parts;
			boost::split(parts, name, boost::is_any_of("."));
			const Name& className = Name::lookup(parts[0]);
			std::vector<Reflection::ClassDescriptor*>::const_iterator it = Reflection::allClassDescriptors().begin();
			while (it != Reflection::allClassDescriptors().end())
			{
				Reflection::ClassDescriptor* c = *it;
				if (c->name == className)
				{
					const Name& propName = Name::lookup(parts[1]);
					std::vector<Reflection::PropertyDescriptor*>::const_iterator found = c->Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::findDescriptor(propName);
					if (found != c->Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::descriptors_end())
					{
						descriptors[id] = *found;
						return;
					}
					break;
				}
				++it;
			}
			descriptors[id] = NULL;
		}

		// Reads the class name dictionary and resolves each entry.
		template <>
		void DescriptorDictionary<Reflection::ClassDescriptor>::Receiver::receive(RakNet::BitStream& in)
		{
			unsigned int count;
			in >> count;
			descriptors.resize(count, NULL);
			for (unsigned int i = 0; i < count; ++i)
			{
				int key;
				in >> key;
				std::string text;
				in >> text;
				static_cast<ClassReceiver*>(this)->learn(text, key);
			}
			receiveBits = calcBits(static_cast<unsigned int>(descriptors.size()));
		}

		// Reads the property name dictionary and resolves each entry.
		template <>
		void DescriptorDictionary<Reflection::PropertyDescriptor>::Receiver::receive(RakNet::BitStream& in)
		{
			unsigned int count;
			in >> count;
			descriptors.resize(count, NULL);
			for (unsigned int i = 0; i < count; ++i)
			{
				int key;
				in >> key;
				std::string text;
				in >> text;
				static_cast<PropertyReceiver*>(this)->learn(text, key);
			}
			receiveBits = calcBits(static_cast<unsigned int>(descriptors.size()));
		}

		class Item
		{
		public:
			virtual ~Item() {}
		};

		struct ItemPtr
		{
			boost::shared_ptr<Item> ptr;
			ItemPtr(Item* p);
		};

		ItemPtr::ItemPtr(Item* p) : ptr(p) {}
	}

	struct InstanceIterator
	{
		void* cont;
		void* ptr;
		bool operator!=(const InstanceIterator& other) const;
	};

	bool InstanceIterator::operator!=(const InstanceIterator& other) const
	{
		return ptr != other.ptr;
	}

	namespace Network
	{
		// Creates or finds an incoming instance, reads its properties and parents it.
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
				Guid::Data parentId;
				deserializeId(stream, parentId);
			}
			else
			{
				data.connection1 = Instance::event_propertyChanged.connect(
				    instance.get(), boost::bind(&Replicator::onPropertyChanged, this, instance, _1), 0);
				Reflection::Property property(Instance::propParent, instance.get());
				deserializeValue(stream, property);
			}

			if (!blocked)
				resolvePendingBindings(instance.get(), id);

			unsigned int endBits = stream.GetReadOffset();
			if (statsItem)
			{
				++statsItem->instanceCount;
				statsItem->instanceBits += endBits - startBits;
			}
			lastReceivedName = &descriptor->name;
		}

		// Processes a data packet's replication items.
		void Replicator::receiveData(Packet* packet)
		{
			Profiling::Mark mark(*profileDataIn, false);
			RakNet::BitStream stream(packet->data, packet->length, false);
			stream.IgnoreBits(8);
			readItems(stream);
		}

		// Starts replicating a container and everything under it.
		void Replicator::addReplicationContainer(Instance* container, bool flag)
		{
			if (container)
			{
				replicationContainers.push_back(container);
				addReplicationData(shared_from(container), flag);
				container->visitChildren(boost::bind(&Replicator::onDescendentAdded, this, _1));
			}
		}

		// Records an instance as replicated and connects its change events.
		Replicator::ReplicationData& Replicator::addReplicationData(
		    boost::shared_ptr<Instance> instance, bool listenChanges)
		{
			std::pair<std::map<const Instance*, ReplicationData>::iterator, bool> result =
			    containerConnections.insert(std::map<const Instance*, ReplicationData>::value_type(instance.get(), ReplicationData()));
			if (result.second)
			{
				ReplicationData& data = result.first->second;
				data.instance = instance;
				data.removeOnClose = false;
				data.connection0 = Instance::event_childAdded.connect(
				    instance.get(), boost::bind(&Replicator::onDescendentAdded, this, _1), 0);
				if (listenChanges)
					data.connection1 = Instance::event_propertyChanged.connect(
					    instance.get(), boost::bind(&Replicator::onPropertyChanged, this, instance, _1), 0);
				return data;
			}
			else
			{
				ReplicationData& data = result.first->second;
				if (!listenChanges)
					data.connection1.disconnect();
				else if (!data.connection1.connected())
					data.connection1 = Instance::event_propertyChanged.connect(
					    instance.get(), boost::bind(&Replicator::onPropertyChanged, this, instance, _1), 0);
				return data;
			}
		}

		// Queues a new descendant for sending and visits its children.
		void Replicator::onDescendentAdded(boost::shared_ptr<Instance> instance)
		{
			Profiling::Mark mark(*profileReplication, false);
			Profiling::Mark listening(*profileDataListening, false);
			if (!wantReplicate(instance.get()))
				return;
			if (containerConnections.find(instance.get()) == containerConnections.end())
			{
				addReplicationData(instance, true);
				pendingItems.push_back(boost::shared_ptr<Item>(new NewInstanceItem(*this, instance)));
				instance->visitChildren(boost::bind(&Replicator::onDescendentAdded, this, _1));
			}
		}

		// Removes an object the remote peer deleted.
		inline void Replicator::readInstanceDelete(RakNet::BitStream& stream)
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

		template <typename T>
		void serialize(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream)
		{
			bitStream << property.getValue<T>();
		}

		// Reads a value of a given type and assigns it to the property.
		template <typename T>
		void deserialize(Reflection::Property& property, RakNet::BitStream& bitStream)
		{
			T value;
			bitStream >> value;
			if (property.getInstance())
				property.setValue<T>(value);
		}
	}
}

// the 2008 ReadNormQuat (signs picked by ?:) comes from the 2008 RakNet header

namespace RBX
{
	namespace Network
	{
		InterpolatingPhysicsReceiver::InterpolatingPhysicsReceiver(Replicator* replicator)
			: replicator(replicator)
		{
		}

		// Reads a timestamped transform and motor angles into the part's history ring buffer.
		void InterpolatingPhysicsReceiver::PartItem::receive(RakNet::BitStream& bitStream, unsigned int timestamp, ModelInstance* character)
		{
			head = (head + 9) % 8;
			if (count < 8)
				count++;

			History& item = history[head];
			item.timestamp = timestamp;

			IPhysicsSender::readPosition(bitStream, item.frame.translation);

			Quaternion q;
			if (!bitStream.ReadNormQuat(q.w, q.x, q.y, q.z))
				throw std::runtime_error("Failed to read Quaternion");
			q.toRotationMatrix(item.frame.rotation);

			unsigned char numMotors;
			bitStream >> numMotors;
			if (numMotors > 50 && NetworkSettings::singleton().printPhysicsErrors)
				StandardOut::singleton()->print(MESSAGE_WARNING, "Physics-in has %d motors", numMotors);

			int n = numMotors;
			item.motorAngles.resize(n, 0.0f);
			for (int i = 0; i < n; i++)
			{
				unsigned char value;
				bitStream >> value;
				float angle = Math::rotationFromByte(value);
				item.motorAngles[i] = angle;
			}

			if (character && part && part->isDescendentOf(character))
			{
				interval = 0.0;
			}
			else if (count >= 2)
			{
				const History& previous = history[(head + 7) % 8];
				double delta = static_cast<unsigned int>(item.timestamp - previous.timestamp);
				if (delta > interval)
					interval = interval * 0.2 + delta * 0.8;
				else
					interval = interval * 0.8 + delta * 0.2;
			}
		}

		// Reads a physics packet and feeds each part's update into its interpolation history.
		void InterpolatingPhysicsReceiver::receivePacket(RakNet::BitStream& bitStream, unsigned int timeStamp)
		{
			PartItems::nth_index<0>::type& index = items.get<0>();

			Player* player = replicator->findTargetPlayer();
			ModelInstance* character = player ? player->getCharacter() : NULL;

			while (true)
			{
				boost::shared_ptr<PartInstance> part;

				Instance* instance;
				Guid::Data id;
				if (replicator->deserializeInstanceRef(bitStream, instance, id))
				{
					if (!instance)
						return;
					part = shared_from_polymorphic_downcast<PartInstance>(instance);
				}
				else if (NetworkSettings::singleton().printPhysicsErrors)
				{
					StandardOut::singleton()->print(MESSAGE_WARNING, "Physics-in of unidentified %s", id.readableString(4).c_str());
				}

				if (part)
				{
					if (!PartInstance::nonNullInWorkspace(part))
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(MESSAGE_INFO, "Physics-in of part not in workspace %s", id.readableString(4).c_str());
						part.reset();
					}
					else if (!part->getPrimitive()->getAssembly())
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(MESSAGE_INFO, "Physics-in of primitive with no assembly %s", id.readableString(4).c_str());
						part.reset();
					}
					else if (part->getPrimitive()->getAssembly()->getAnchored())
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(MESSAGE_INFO, "Physics-in of anchored assembly %s", id.readableString(4).c_str());
						part.reset();
					}
				}

				PartItems::nth_index<0>::type::iterator it = index.find(part);
				if (it != index.end())
				{
					index.modify(it, boost::bind(&PartItem::receive, _1, boost::ref(bitStream), timeStamp, character));
				}
				else
				{
					PartItem item(part);
					item.receive(bitStream, timeStamp, character);
					if (part)
						index.insert(item);
				}
			}
		}

		// Blends the part's transform and motor angles between two snapshots.
		void InterpolatingPhysicsReceiver::PartItem::interpolate(const History& from, const History& to, float alpha)
		{
			part->setPhysics(from.frame.lerp(to.frame, alpha));
			if (from.motorAngles.size() == to.motorAngles.size())
			{
				Assembly* assembly = part->getPrimitive()->getAssembly();
				if (assembly && assembly->numMotors() == from.motorAngles.size())
				{
					for (unsigned int i = 0; i < from.motorAngles.size(); i++)
						assembly->getMotor(i)->setCurrentAngle(G3D::lerp(from.motorAngles[i], to.motorAngles[i], alpha));
				}
			}
		}

		void InterpolatingPhysicsReceiver::PartItem::setPosition(const History& history)
		{
			part->setPhysics(history.frame);
			Assembly* assembly = part->getPrimitive()->getAssembly();
			if (assembly && assembly->numMotors() == history.motorAngles.size())
			{
				for (unsigned int i = 0; i < history.motorAngles.size(); i++)
					assembly->getMotor(i)->setCurrentAngle(history.motorAngles[i]);
			}
		}

		// Positions a part for the given time from its history, returning false when it should be dropped.
		bool InterpolatingPhysicsReceiver::PartItem::step(unsigned int time)
		{
			if (part->getDragging())
				return false;
			if (!part->getPrimitive()->getAssembly())
				return false;
			if (count == 0)
				return true;
			if (count == 1)
			{
				setPosition(history[head]);
				return true;
			}

			double t = time - interval;
			const History* newer = NULL;
			for (int i = 0; i < count; i++)
			{
				const History& item = history[(head + 8 - i) % 8];
				if (!(item.timestamp > t))
				{
					if (newer)
					{
						interpolate(item, *newer, static_cast<float>(t - item.timestamp) / static_cast<unsigned int>(newer->timestamp - item.timestamp));
						return true;
					}
					newer = &item;
					break;
				}
				newer = &item;
			}
			setPosition(*newer);
			return true;
		}

		InterpolatingPhysicsReceiver::PartItem::PartItem(const boost::shared_ptr<PartInstance>& part)
		    : part(part),
		      interval(0.0),
		      head(0),
		      count(0)
		{
		}

		// Steps every tracked part and erases those that are finished.
		void InterpolatingPhysicsReceiver::step(unsigned int time)
		{
			PartItems::nth_index<0>::type& index = items.get<0>();
			PartItems::nth_index<0>::type::iterator it = index.begin();
			PartItems::nth_index<0>::type::iterator end = index.end();
			while (it != end)
			{
				if (!const_cast<PartItem&>(*it).step(time))
					it = index.erase(it);
				else
					++it;
			}
		}
	}
}
#pragma float_control(pop)
