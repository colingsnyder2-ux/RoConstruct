#include "variants/repl/util/scopedassign.h"
#define RBX_PROFILING_MARK_NOINLINE
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#undef _RELEASEASSERT // 004b6d10 builds its ConstProperty without RBXASSERT(isMemberOf) (as NetworkReplicator2008StatsItem.cpp)
#include "Network/Replicator2008.h"
#include "Network/NetworkSettings.h"
#include "Network/Players.h"
#include "util/standardout.h"
#include "RakPeerInterface.h"
#include "MessageIdentifiers.h"
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/JointsService.h"
#include "v8datamodel/Teams.h"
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
#include "Network/ReplicatorMarker.h"
#include "security/SecurityContext.h"
#include "AppUnit4AC/PeerHeartbeat.h"
#include "Network/Peer2008.h"
#include <G3D/System.h>
#include "util/GuidItem.h"
#include "v8datamodel/Selection.h"
#include "util/Debug.h"
#include "v8datamodel/JointInstance.h"
#include "stats/Stats.h"
#include "v8tree/Service.h"
#include <stdlib.h>
#include "util/Profiling.h"
#include "Network/PhysicsSenders2008.h"
#include "reflection/signal.h"
#include "reflection/reflection.h"
#include "util/Log.h"
#include "GetTime.h"
#include <stdio.h>
#include "RakNetStatistics.h"
#include "reflection/property.h"
#include "v8tree/Instance.h"
#include <string>
#include "util/Guid.h"
#include "util/Name.h"
#include "Network/IdSerializer.h"
#include "util/Object.inl"

namespace RBX
{
	namespace Network
	{
		// ReplicatorMarker.h keeps it unit-local, so the signal is redeclared here (same descriptor, "Received").
		static Reflection::SignalDesc<Marker, void(void)> event_Returned("Received");

		void Replicator::readMarker(RakNet::BitStream& inBitstream)
		{
			long markerId;
			inBitstream >> markerId;

			if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(
				    MESSAGE_INFO, "Received marker %d from %s", (int)markerId, remotePlayerId.ToString());
			}

			event_Returned.fire(incomingMarkers.front().get());
			incomingMarkers.pop();
		}
	}
}

// replicators whose +0x2d4d disconnected flag is set (setParent 0055a8f0).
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
		bool Replicator::canSendItems()
		{
			return receivedGlobals;
		}

		Player* Replicator::findTargetPlayer()
		{
			return players ? players->getLocalPlayer() : 0;
		}

		// 004add50
		void Peer::onEvent(const RunService* source, Heartbeat event)
		{
			double tick = G3D::System::getTick() + event.step / 5.0;

			do
			{
				Packet* receivedPacket = rakPeer->Receive();
				if (receivedPacket)
					rakPeer->DeallocatePacket(receivedPacket);
				else
					break;
			} while (G3D::System::getTick() < tick);

			for_eachChild(&checkDisconnect);
		}
	}
}

// 2008-06 native RBX::Network::Replicator::readItems 004b8970 (inactive; INFERRED name). Shape from the analog of the
// 0 or >3 reads a full 32-bit type), dispatch (1 readInstanceDelete, 2 readInstanceNew, 3 readChangedProperty, 4 readMarker,
// 0 ends the loop) and remember the last type in counter0 (+0x2d5c).

namespace RBX
{
	namespace Network
	{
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
	class Instance;
}

void RBX::GuidItem<RBX::Instance>::setGuid(const RBX::Guid::Data& data)
{
	this->~GuidItem();
	guid.assign(data);
	registerGuid();
	onGuidChanged();
}

//   * callers: RoundRobinPhysicsSender::sendPhysicsData 004caaf0 (this = [sender+0x4] = Replicator*) and the
//     PhysicsSender row 004ca980 (this = [sender+0x3c]); both pass one PartInstance* on the stack.

namespace RBX
{
	namespace Network
	{
		// 004aeac0
		bool Replicator::isSerializePending(const Instance* instance) const
		{
			return pendingNewInstances.find(instance) != pendingNewInstances.end();
		}
	}

	// 00568180
	Selection::Selection() : selection(std::vector<boost::shared_ptr<Instance> >())
	{
		setName("Selection");
	}

	// 00566f00
	// create<Selection> 00409620 is instantiated by its owner unit, AppUnit400_2008Creators.cpp.
}

// 004ac330: forwarding thunk generated from its proven jump target

// INFERRED: sWeld is declared in v8datamodel/JointInstance.h and defined nowhere in the native tree; its value is read from the image.
namespace RBX
{
	const char sWeld[] = "Weld";

	namespace Network
	{
		// 004b5700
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

		// slot 0x100 ApplyNetworkSimulator(double, unsigned short, unsigned short))
		void Peer::updateNetworkSimulator()
		{
			rakPeer->ApplyNetworkSimulator(NetworkSettings::singleton().maxSendBPS,
			    NetworkSettings::singleton().minExtraPing, NetworkSettings::singleton().extraPingVariance);
		}
	}
}

// INFERRED: no native headers were provided, so the types below are minimal local stand-ins.
// The shared_ptr is modelled as a plain {px, pn} pair.
struct SharedPtrStats
{
	void* px;
	void* pn;
};

// INFERRED: Creatable<Instance>::Deleter is passed by value as one 4-byte stack argument, initialised to 0.
struct CreatableDeleter
{
	int flag;
};

extern "C" void __fastcall fn_00458520(void* self, int unusedEdx);

extern "C" void __fastcall fn_00456f10(SharedPtrStats* self, int unusedEdx, void* p, CreatableDeleter d);

// INFERRED: the target is unnamed, so it uses the fn_ convention. It returns the shared_ptr
// through a hidden return pointer, which matches the disassembly (esi = arg, eax = esi).
extern "C" SharedPtrStats fn_00458590()
{
	SharedPtrStats result;
	CreatableDeleter deleter;
	deleter.flag = 0;

	void* mem = malloc(0x130);
	void* obj = 0;
	if (mem)
	{
		fn_00458520(mem, 0);
		obj = mem;
	}
	fn_00456f10(&result, 0, obj, deleter);
	return result;
}

// Absorbs Replicator_4.cpp (twin unit, removed).

namespace RBX
{
	namespace Network
	{
		// event_Disconnection). INFERRED: file-local here because Network/Replicator2008.h (not this lease) does not
		Reflection::SignalDesc<Replicator, void(std::string, bool)> Replicator::event_Disconnection(
		    "Disconnection", "peer", "lostConnection");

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
	}
}

template class RBX::Reflection::BoundFuncDesc<RBX::Network::Replicator, void(void), 0>;

namespace RBX
{
	namespace Network
	{
		boost::shared_ptr<Reflection::DescribedBase> Replicator::sendMarker()
		{
			boost::shared_ptr<Marker> marker = Marker::newMarker();

			long id = reinterpret_cast<long>(marker.get());

			RakNet::BitStream bitStream;
			bitStream << (unsigned char)0x4f;
			bitStream << (int)id;

			if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(
				    MESSAGE_INFO, "Replicator: Requesting Marker %d of %s", (int)id, remotePlayerId.ToString());
			}

			incomingMarkers.push(marker);
			peer->Send(&bitStream, HIGH_PRIORITY, RELIABLE, 0, remotePlayerId, false);

			return marker;
		}

		static Reflection::BoundFuncDesc<Replicator, boost::shared_ptr<Reflection::DescribedBase>(), 0> f_sendMarker(
		    &Replicator::sendMarker, "SendMarker", Reflection::FunctionDescriptor::AnyCaller);

		const char sPeer[] = "NetworkPeer"; // 008244d8 (classDescriptor 0049ea10)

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

// 004ac9e0 Peer::logPackets (INFERRED name): the setter of the reflected function
class FilePacketLogger : public PacketLogger
{
private:
	FILE* packetLogFile;

public:
	FilePacketLogger(RBX::Network::Peer*);
	virtual ~FilePacketLogger();
	virtual void OnAttach(RakPeerInterface* peer);
	virtual void WriteLog(const char*);
	// INFERRED: 004aae00 is the UserIDTOString vftable override identified by class RTTI and link order.
	virtual char* UserIDTOString(unsigned char id);
};

FilePacketLogger::~FilePacketLogger()
{
	if (packetLogFile)
		fclose(packetLogFile);
}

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

		// 009716c8 (static initializer 007f2260: "LogPackets", "value", ctor 004b4240, AnyCaller). INFERRED: object name.
		static Reflection::BoundFuncDesc<Peer, void(bool), 1> f_logPackets(
		    &Peer::logPackets, "LogPackets", "value", Reflection::FunctionDescriptor::AnyCaller);
	}
}

template class boost::scoped_ptr<PacketLogger>;
template class boost::scoped_ptr<RBX::Profiling::CodeProfiler>;

#undef _RELEASEASSERT // 004b7f20 builds its ConstProperty without RBXASSERT(isMemberOf): 00570c40 has one caller in the exe

namespace RBX
{
	// Same inline definition as AppUnit558_2008Instance.cpp (reflection/member.h only declares it); the target inlines it.
	template<>
	inline Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::ConstIterator& Reflection::
	    MemberDescriptorContainer<Reflection::PropertyDescriptor>::ConstIterator::operator++()
	{
		++iter;
		return *this;
	}

	namespace Network
	{
		// 00592610 (both identical-code folded with other pointer-keyed maps), AbstractFactoryProduct<Instance>::create
		// 00420190, "Replication: Can't create default object of type %s" 00824de4 at MESSAGE_ERROR).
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

		// code folded), new(0x2a24) SharedStringDictionary 004b3d10, shared_count(SharedStringDictionary*) 004b5d20).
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

		// 004a8b90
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

		// 004b7f20 (name INFERRED, see Replicator2008.h; getDefault 004b4bb0, serializeValue 004b6890,
		// operator<<(bool) 004a5b10, NetworkSettings::singleton 0049e890 +0x131 / +0x132, StandardOut::print 005693a0).
		// PARKED, not exact (848 of 938 bytes): same control flow and calls, but the target inlines the StandardOut
		// shared_ptr release after the "1 bit" and "%d bits" prints (lock xadd, ebx = -1) and calls ~shared_ptr
		// 00600660 only after the "(default)" print; this compile calls 00600660 after all three prints.
		// Building the ConstProperty first and reading the descriptor through it gives the target's stack slots
		// (described instance at esp+0x14, end at the argument slot); first divergence is now insn 28 (004b7f75).
		// Rejected: ConstProperty from *iter (does not compile: Describing is Property), RBXASSERT(isMemberOf)
		// active (target has no 00570c40 call), "%d bits" branch written before the "(default)" branch (same object,
		// also with this form), a descriptor reference taken from property.getDescriptor() (first divergence insn 20).
		void Replicator::writeProperties(const Instance* instance, RakNet::BitStream& stream)
		{
			const Instance* defaultInstance = getDefault(instance->getClassName());

			Reflection::ConstPropertyIterator iter = instance->properties_begin();
			Reflection::ConstPropertyIterator end = instance->properties_end();
			for (; iter != end; ++iter)
			{
				Reflection::ConstProperty property(iter.getDescriptor(), instance);
				if (property.getDescriptor().canStreamWrite() && &property.getDescriptor() != &Instance::propParent)
				{
					if (typeid(bool) == property.getDescriptor().type.type)
					{
						serializeValue(property, false, stream);
						if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
							StandardOut::singleton()->print(MESSAGE_INFO, "   write %s %s, 1 bit",
							    property.getDescriptor().type.name.c_str(), property.getDescriptor().name.c_str());
					}
					else if (defaultInstance && property.getDescriptor().equalValues(instance, defaultInstance))
					{
						stream << true;
						if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
							StandardOut::singleton()->print(MESSAGE_INFO, "   write %s %s, 1 bit (default)",
							    property.getDescriptor().type.name.c_str(), property.getDescriptor().name.c_str());
					}
					else
					{
						int bits = stream.GetNumberOfBitsUsed();
						stream << false;
						serializeValue(property, false, stream);
						if (NetworkSettings::singleton().printInstances && NetworkSettings::singleton().printProperties)
							StandardOut::singleton()->print(MESSAGE_INFO, "   write %s %s, %d bits",
							    property.getDescriptor().type.name.c_str(), property.getDescriptor().name.c_str(),
							    stream.GetNumberOfBitsUsed() - bits);
					}
				}
			}
		}

		// 0x94, GetAveragePing 0x8c, GetLastPing 0x90 (twice), formatValue(double, const char*, ...) 005c8f20 with
		// "%d avg:%d best:%d" 00825008, formatValue<unsigned int> 005c9140 on waitItems.size() (+0x2b70),
		// "%.1g%%" 00825000, formatMem 005c8ea0.
		void Replicator::ReplicatorStatsItem::update()
		{
			if (replicator->peer)
			{
				ping->formatValue(replicator->peer->GetLastPing(replicator->remotePlayerId), "%d avg:%d best:%d",
				    replicator->peer->GetLastPing(replicator->remotePlayerId),
				    replicator->peer->GetAveragePing(replicator->remotePlayerId),
				    replicator->peer->GetLowestPing(replicator->remotePlayerId));

				waitingRefs->formatValue(replicator->waitItems.size());

				// 2^32) but never rounds the quotient to a float before both uses.
				double ratio = (float)statistics->messagesTotalBitsResent / statistics->totalBitsSent;
				packetLoss->formatValue(ratio, "%.1g%%", ratio * 100.0);

				instanceSize->formatMem(instanceCount != 0 ? instanceBits / (instanceCount * 8) : 0);
			}
		}

		// 0045ebe0
		Replicator::ReplicatorStatsItem::ReplicatorStatsItem(
		    const boost::shared_ptr<Replicator>& replicator, const RakNetStatistics* statistics)
		    : replicator(replicator),
		      statistics(statistics),
		      instanceCount(0),
		      instanceBits(0)
		{
			ping = createChildItem("Ping");
			// A named item: the target calls 005ca240 before pushing the arguments of 004b60c0.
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
	}

	template boost::shared_ptr<Network::Replicator::ReplicatorStatsItem> Creatable<Instance>::create<
	    Network::Replicator::ReplicatorStatsItem, boost::shared_ptr<Network::Replicator>, RakNetStatistics*>(
	    boost::shared_ptr<Network::Replicator>, RakNetStatistics*); // 004b7e50
}

#ifdef REPLICATOR_HEADER_DECLARES_STATS_AND_MARKER

namespace RBX
{
	namespace Network
	{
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
}
#endif

#undef _RELEASEASSERT // 004b6d10 builds its ConstProperty without RBXASSERT(isMemberOf) (as NetworkReplicator2008StatsItem.cpp)

namespace RBX
{
	// Same inline shape as the ConstIterator definition in NetworkReplicator2008StatsItem.cpp (reflection/member.h
	// only declares it); readProperties 004b6f00 inlines the checked vector-iterator increment.
	template<>
	inline Reflection::MemberDescriptorContainer<Reflection::PropertyDescriptor>::Iterator& Reflection::
	    MemberDescriptorContainer<Reflection::PropertyDescriptor>::Iterator::operator++()
	{
		++iter;
		return *this;
	}

	namespace Network
	{
		// 004aba60: a partly filled packet is terminated with ItemTypeEnd and sent (peer slot 0x34 Send, MEDIUM_PRIORITY,
		// RELIABLE_ORDERED, channel 0, remotePlayerId, no broadcast), then the stream is reset.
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

		// the 2-bit escape 0 followed by the full 32-bit value.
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

		// 004ae9a0
		void Replicator::MarkerItem::write(RakNet::BitStream& bitStream)
		{
			writeItemType(bitStream, ItemTypeMarker);
			bitStream << (int)id;

			if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(
				    MESSAGE_INFO, "Replication: Sending marker %d to %s", id, replicator.remotePlayerId.ToString(true));
			}

			replicator.onSentMarker(id);
		}

		// the `mov al,1; ret 4` block first. Rejected: raw member comparison with `if (...) return true` (59 B, block
		// order swapped), locals, single `return a || b` (63 B), direct `return instance == findLocalCharacter` (63 B).
		// it out of line only (00422ae0), so the inlined first level is spelled here.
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
			// The target inlines the first level of Instance::isDescendentOf (004ab960 compares the +0x104 parent with
			// players, then calls 00422ae0 on the parent).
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
				replicator.propNames.send(bitStream, &desc);

				if (NetworkSettings::singleton().printProperties)
				{
					// INFERRED: the target registers the guid (0049bba0) inside the argument list, right before
					// Guid::readableString reads it inline (the 2008 getGuid() registers first; util/GuidItem.h proposal).
					StandardOut::singleton()->print(MESSAGE_INFO, "Replication: %s:%s.%s >> %s",
					    instance->getClassName().c_str(), instance->getGuid().readableString(4).c_str(),
					    desc.name.c_str(), replicator.remotePlayerId.ToString(true));
				}

				replicator.serializeValue(Reflection::ConstProperty(desc, instance.get()), true, bitStream);
			}
		}

		// write 004b8620, called from the descendant-added handler 004aff70 after new(0x10)). The 2008 constructor also
		// records the instance in pendingNewInstances +0x2c90 (set insert 005e8c40, identical-code folded).
		Replicator::NewInstanceItem::NewInstanceItem(
		    Replicator& replicator, const boost::shared_ptr<Instance>& instance)
		    : Item(replicator),
		      instance(instance)
		{
			replicator.pendingNewInstances.insert(instance.get());
		}

		// constructor records the instance in pendingDeleteInstances +0x2cb0 (same folded set insert 005e8c40).
		Replicator::DeleteInstanceItem::DeleteInstanceItem(
		    Replicator& replicator, const boost::shared_ptr<const Instance>& instance)
		    : Item(replicator),
		      instance(instance)
		{
			replicator.pendingDeleteInstances.insert(instance.get());
		}

		// INFERRED: models the 2008 getGuid() that registers the guid before returning it (0049bba0 then the inline
		// `lea ecx,[instance+8]`, the instance pointer loaded once): util/GuidItem.h proposal. Unit-local, no body.
		static inline const Guid& registeredGuidOf(const Instance* instance)
		{
			return instance->getGuid();
		}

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
					    instance->getClassName().c_str(), replicator.remotePlayerId.ToString(true), e.what());
				}
			}
		}

		// tests the set erase 005e9f60 result through `setne al; test al,al`).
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

			closeReplicationItem(*iter); // inlined 004ab850 (one checked dereference after the visit)
			containerConnections.erase(iter);
			return true;
		}

		// 004adfd0 on instance +0x104), new(0x14) ChangePropertyItem with Instance::propParent 00973d34 and
		// shared_ptr<Item> 004ac160, else disconnectReplicationData 004afd00, pendingNewInstances erase and new(0x10)
		// DeleteInstanceItem 004afe90 with shared_ptr<Item> 004ac1f0; list push_back 004ad860 / 004acb50).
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
							StandardOut::singleton()->print(MESSAGE_INFO, "   read %s %s, 1 bit",
							    descriptor.type.name.c_str(), descriptor.name.c_str());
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

		// ?wantReplicate@Replicator@Network@RBX@@MBE_NPBVInstance@3@@Z, __RTDynamicCast from Instance 0092907c to
		// Camera 0093ab54, `sete al`, ret 4).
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

				StandardOut::singleton()->print(
				    MESSAGE_INFO, "Replicator: Requesting character for %s", id.readableString(4).c_str());
			}

			peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, remotePlayerId, false);
		}

		// 004aeba0
		template<class Descriptor>
		void DescriptorDictionary<Descriptor>::send(RakNet::BitStream& bitStream, const Descriptor* descriptor)
		{
			int index = dictionary.find(descriptor)->second;
			bitStream.WriteBits((const unsigned char*)&index, bits, true);
		}

		template void DescriptorDictionary<Reflection::ClassDescriptor>::send(
		    RakNet::BitStream&, const Reflection::ClassDescriptor*);

		// 004ab850 (static; template-instance caller: for_each over containerConnections +0x2c38)
		void Replicator::closeReplicationItem(const std::pair<const Instance* const, ReplicationData>& item)
		{
			item.second.connection0.disconnect();
			item.second.connection1.disconnect();
			if (item.second.removeOnClose)
				item.second.instance->setParent(NULL);
		}

		// Reflected functions, initializers 007f21d0 (object 00971710, ctor 004b40a0), 007f2200 (00971750, 004b40a0) and
		// 007f2230 (00971790, 004b4170): all AnyCaller. INFERRED: object names; the binary records none.
		static Reflection::BoundFuncDesc<Replicator, void(), 0> f_requestCharacter(
		    &Replicator::requestCharacter, "RequestCharacter", Reflection::FunctionDescriptor::AnyCaller);
		static Reflection::BoundFuncDesc<Replicator, void(), 0> f_closeConnection(
		    &Replicator::closeConnection, "CloseConnection", Reflection::FunctionDescriptor::AnyCaller);
		static Reflection::BoundFuncDesc<Replicator, boost::shared_ptr<Instance>(), 0> f_getPlayer(
		    &Replicator::getPlayer, "GetPlayer", Reflection::FunctionDescriptor::AnyCaller);
	}
}

template class std::map<const RBX::Instance*, RBX::Network::Replicator::ReplicationData>;

void FilePacketLogger::OnAttach(RakPeerInterface* peer)
{
	PacketLogger::OnAttach(peer);
	LogHeader();
}

void FilePacketLogger::WriteLog(const char* str)
{
	if (packetLogFile)
	{
		fputs(str, packetLogFile);
		fputs("\n", packetLogFile);
	}
}

char* FilePacketLogger::UserIDTOString(unsigned char id)
{
	switch (id)
	{
	case 0x4b:
		return "ID_SET_GLOBALS";
	case 0x4c:
		return "ID_REQUEST_CHARACTER";
	case 0x4e:
		return "ID_DATA";
	case 0x4f:
		return "ID_REQUEST_MARKER";
	case 0x50:
		return "ID_PHYSICS";
	case 0x51:
		return "ID_CHAT_ALL";
	case 0x52:
		return "ID_REPORT_ABUSE";
	default:
		return "Unknown";
	}
}

using namespace RBX;
using namespace RBX::Reflection;

namespace
{
	typedef void Sig3(std::string, int, std::string);

	struct Fire3Access : public TSignalDesc<Sig3>
	{
		void fire3(SignalSource* source, std::string a, int b, std::string c) const
		{
			TSignalInstance* instance = findSig(source);
			if (instance)
				(*instance)(a, b, c);
		}
	};
}

extern "C" void __fastcall fire3_004a0f00(
    TSignalDesc<Sig3>* self, int unusedEdx, SignalSource* source, std::string a, int b, std::string c)
{
	static_cast<Fire3Access*>(self)->fire3(source, a, b, c);
}

template void SignalDescImpl<2, void(std::string, bool)>::fire(SignalSource*, std::string, bool);

namespace RBX
{
	namespace Network
	{
		const char sMarker[] = "NetworkMarker"; // 008244f8 (classDescriptor 004b18d0)

		static Reflection::SignalDesc<Marker, void(void)> event_Received("Received");

		extern boost::shared_ptr<Marker> (*nativeReplicatorNewMarker)();
		boost::shared_ptr<Marker> (*nativeReplicatorNewMarker)() = &Marker::newMarker;

		void reportNullBinding(Guid::Data id, int counter, const Name* lastName)
		{
			StandardOut::singleton()->print(
			    MESSAGE_INFO, "Replicator: Last item %d, Last name %s", counter, lastName ? lastName->c_str() : "NULL");
			StandardOut::singleton()->print(
			    MESSAGE_ERROR, "Replicator: Can't find object for %s:%d", id.scope->c_str(), id.index);
			// BROWSER DEVIATION (was RBXCRASH, an intentional null write): throw so the
			// replicator's OnReceive can drop this one connection instead of killing the
			// whole server process. A malformed or hostile client packet must not be a DoS.
			throw std::runtime_error(std::string("Replicator: Can't find object for ") + id.scope->c_str());
		}

		class Replicator;
		extern const char sReplicator[];
		const char sReplicator[] =
		    "NetworkReplicator"; // 008244e4 (RTTI $1?sReplicator@23@3QBDB; classDescriptor 004b3800)
	}

	template class DescribedNonCreatable<Network::Replicator, Network::IdSerializer, Network::sReplicator>;
}

template class std::_Tree<std::_Tmap_traits<RBX::Guid::Data,
    std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
    std::less<RBX::Guid::Data>,
    std::allocator<std::pair<RBX::Guid::Data const,
        std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> > > >,
    0> >;
template class std::_Tree<std::_Tmap_traits<std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
    unsigned char, std::less<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >,
    std::allocator<
        std::pair<std::basic_string<char, std::char_traits<char>, std::allocator<char> > const, unsigned char> >,
    0> >;
template class std::_Vector_val<RBX::Network::IdSerializer::WaitItem,
    std::allocator<RBX::Network::IdSerializer::WaitItem> >;
template class std::allocator<RBX::Network::IdSerializer::WaitItem>;
template class std::map<RBX::Guid::Data,
    std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >,
    std::less<RBX::Guid::Data>,
    std::allocator<std::pair<RBX::Guid::Data const,
        std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> > > > >;
template class std::vector<RBX::Network::IdSerializer::WaitItem, std::allocator<RBX::Network::IdSerializer::WaitItem> >;

struct Data
{
	unsigned long a, b, c, d;
};

struct Argument
{
	Data data;
	unsigned long extra;
};

extern unsigned char tag;

struct S
{
	const void* type;
	unsigned long unused;
	Data data;

	S(Argument value);
};

S::S(Argument value)
{
	type = 0;
	if (!boost::detail::function::has_empty_target(&value))
	{
		Data* destination = &data;
		if (destination)
			*destination = value.data;
		type = &tag;
	}
	else
	{
		type = 0;
	}
}

template std::_Vector_const_iterator<RBX::Reflection::PropertyDescriptor*,
    std::allocator<RBX::Reflection::PropertyDescriptor*> >
RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::findDescriptor(RBX::Name const&) const;

namespace RBX { class Workspace : public Instance {}; }

// ---- merged from ReplicatorOnReceive.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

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

		#pragma float_control(precise, on, push)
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
#pragma float_control(pop)

namespace RBX
{
	namespace Network
	{
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, unsigned int value);
		RakNet::BitStream& operator<<(RakNet::BitStream& stream, const std::string& value);
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, std::string& value);
		RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned int& value); // 004a62d0
	}

	namespace Reflection
	{
		std::vector<ClassDescriptor*>& allClassDescriptors();
		void initPropertyRegistry();
		std::vector<PropertyDescriptor*>& allPropertyDescriptors();
		extern boost::once_flag propertyRegistryOnce;
	}

	namespace Network
	{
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

		// 12-13: bodies are the real DescriptorDictionary<T> members (header Network/Replicator2008.h), no longer
		// ClassDictionarySender/... stand-ins reached through link-line /alternatename (wasm has no such alias).

		template<>
		void DescriptorDictionary<Reflection::ClassDescriptor>::send(RakNet::BitStream& out)
		{
			out << (unsigned int)dictionary.size();
			for (std::map<const Reflection::ClassDescriptor*, int>::const_iterator it = dictionary.begin();
			    it != dictionary.end(); ++it)
			{
				out << (unsigned int)it->second;
				std::string text = it->first->name.toString();
				out << text;
			}
		}

		template<>
		void DescriptorDictionary<Reflection::PropertyDescriptor>::send(RakNet::BitStream& out)
		{
			out << (unsigned int)dictionary.size();
			for (std::map<const Reflection::PropertyDescriptor*, int>::const_iterator it = dictionary.begin();
			    it != dictionary.end(); ++it)
			{
				out << (unsigned int)it->second;
				std::string text = it->first->owner.name.toString() + "." + it->first->name.toString();
				out << text;
			}
		}

		template<>
		void DescriptorDictionary<Reflection::ClassDescriptor>::Receiver::receive(RakNet::BitStream& in)
		{
			unsigned int count = 0;
			in >> count;
			descriptors.assign(count, NULL);
			std::vector<Reflection::ClassDescriptor*>& all = Reflection::allClassDescriptors();
			for (unsigned int i = 0; i < count; ++i)
			{
				unsigned int key = 0;
				std::string text;
				in >> key;
				in >> text;
				if (key < descriptors.size())
				{
					for (size_t j = 0; j < all.size(); ++j)
					{
						if (all[j]->name.toString() == text)
						{
							descriptors[key] = all[j];
							break;
						}
					}
				}
			}
			receiveBits = calcBits((unsigned int)descriptors.size());
		}

		template<>
		void DescriptorDictionary<Reflection::PropertyDescriptor>::Receiver::receive(RakNet::BitStream& in)
		{
			unsigned int count = 0;
			in >> count;
			descriptors.assign(count, NULL);
			boost::call_once(&Reflection::initPropertyRegistry, Reflection::propertyRegistryOnce);
			std::vector<Reflection::PropertyDescriptor*>& all = Reflection::allPropertyDescriptors();
			for (unsigned int i = 0; i < count; ++i)
			{
				unsigned int key = 0;
				std::string text;
				in >> key;
				in >> text;
				if (key < descriptors.size())
				{
					for (size_t j = 0; j < all.size(); ++j)
					{
						if ((all[j]->owner.name.toString() + "." + all[j]->name.toString()) == text)
						{
							descriptors[key] = all[j];
							break;
						}
					}
				}
			}
			receiveBits = calcBits((unsigned int)descriptors.size());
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
}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
extern void G1_func_0049f200();

void func_0049f200()
{
	G1_func_0049f200();
}

#pragma float_control(pop)

// ---- merged from ReplicatorReceive.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#undef _RELEASEASSERT
// NOT BYTE-EXACT: 2005 of 2006 bytes (target frame 0xa0 / this 0xa4; the target keeps the zero constant in ebx and the class
// descriptor in ebp, the index local shares the std::string temp slot at +0x50). ~12 variants measured, none closer.
// 2008-06 native RBX::Network::Replicator::readInstanceNew 004b7250 (inactive; INFERRED name). Shape after the mined
// class index (classNames bits +0x2bec), look the instance up by guid (0049ba80) or create it, register the guid,
// addReplicationData 004b52b0, read the "removeOnClose" bit, readProperties 004b6f00, replicates (slot 16), then for a
// non-service the parent property or, for a service / illegal instance, just the parent id; resolvePendingBindings
// 004a9250 and the stats counters (+0x2b88 item +0x174 / +0x178).
#include "variants/repl/util/scopedassign.h"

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
		void Replicator::receiveData(Packet* packet) // 004b8b60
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
		inline 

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
