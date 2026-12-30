// Peer.cpp
// NetworkPeer and FilePacketLogger.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "../../libraries/raknet30-2008/Source/BitStream.h"
#include "Network/PhysicsSenders.h"
#include "Network/NetworkSettings.h"
#include "util/Streaming.h"
#include "v8datamodel/ModelInstance.h"
#include "Network/Replicator.h"
#include "v8world/Assembly.h"
#include "v8datamodel/Backpack.h"
#include "v8tree/InstanceAncestry.h"
#include "util/scopedassign.h"
#include <boost/algorithm/string.hpp>
#include "Network/Players.h"
#include "MessageIdentifiers.h"
#include "Network/PacketIds.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/JointsService.h"
#include "v8datamodel/Teams.h"
#include "security/SecurityContext.h"
#include "Network/Peer.h"
#include "util/Log.h"
#include "GetTime.h"
#include "util/GuidItemRegistry.h"
#include "v8tree/ServiceFind.h"

void checkDisconnect(RBX::Instance* instance);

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
