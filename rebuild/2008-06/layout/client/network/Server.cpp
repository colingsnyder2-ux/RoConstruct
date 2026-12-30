// Server.cpp
// NetworkServer, Server::ClientProxy replicator, and incoming client packet dispatch.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/ContentProvider.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/Backpack.h"
#include "Network/Players.h"
#include "humanoid/Humanoid.h"
#include "security/SecurityContext.h"
#include "v8xml/XmlSerializer.h"
#include "util/Http.h"
#include <boost/algorithm/string.hpp>
#include "v8datamodel/Feature.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Teams.h"
#include "reflection/signal.inl"
#include "util/Region2.h"
#include "v8tree/ServiceFind.h"
#include "v8datamodel/Accoutrement.h"

#include "Network/Client.h"
#include "Network/Server.h"
#include "Network/API.h"
#include "Network/NetworkSettings.h"
#include "Network/Replicator.h"
#include <MessageIdentifiers.h>
#include "Network/PacketIds.h"
#include "util/Streaming.h"
#include "v8datamodel/Message.h"

namespace RBX
{
	namespace Network
	{
		class Player;

		class Server::ClientProxy : public Replicator
		{
		private:
			boost::shared_ptr<Player> remotePlayer;                                 // +0x2d68 (constructor zeroes it; slot 17 004a1a30 returns it)
			Server* server;                                                         // +0x2d70 (slot 16 004a3290 reads its +0x164 name set)

		public:
			// Browser compatibility: bind exactly one newly created remote Player
			// to the connection that introduced it; no class layout change.
			bool browserBindRemotePlayer(const boost::shared_ptr<Player>& player);
			ClientProxy(SystemAddress address, Server* server);                    // 004a1ed0 (body in NetworkClientServer2008Server.cpp)
			virtual ~ClientProxy();                                                 // 004a18c0 (body in NetworkClientServer2008Server.cpp)
			// Sends top-level replication containers and properties to the newly connected client.
			void sendTop();
			// slot 16 004a3290: overrides Replicator::replicates (Server script-name set lookup).
			virtual bool replicates(const Instance* instance) const override;
			// slot 17 004a1a30: returns remotePlayer (+0x2d68).
			virtual Player* findTargetPlayer() override;
			// slot 19 004a1570: sets the inherited Replicator::sendPhysicsEnabled (+0x2cd0).
			virtual void onSentMarker(long id) override;
			// slot 21 00565950: server always sends items without waiting for receivedGlobals.
			virtual bool canSendItems() override { return true; }
			// PluginInterface slot 5 override for incoming client packets.
			virtual PluginReceiveResult OnReceive(RakPeerInterface* peer, Packet* packet) override; // 004a2c20
		};
	}
}

namespace RBX
{
	namespace Network
	{
		char sServer[] = "NetworkServer";

		// Allows 64 connections and requires the version as password.
		Server::Server() : outgoingPort(0)
		{
			setName(sServer);
			rakPeer->SetMaximumIncomingConnections(64);
			rakPeer->SetIncomingPassword(API::version.c_str(), static_cast<int>(API::version.size()));
		}

		// Starts listening for clients on the given port.
		void Server::start(int port, int threadSleepTime)
		{
			SocketDescriptor d(port, "");
			if (!rakPeer->Startup(64, threadSleepTime, &d, 1))
				throw std::runtime_error("Failed to start network server");

			SystemAddress address = rakPeer->GetInternalID();
			outgoingPort = address.port;
			StandardOut::singleton()->print(MESSAGE_INFO, "Started network server %s", address.ToString(true));

			updateNetworkSimulator();
		}

		Server::~Server() {}

		// Records a script's id or embedded source.
		void Server::registerScript(boost::shared_ptr<Instance> instance)
		{
			if (Script* script = dynamic_cast<Script*>(instance.get()))
			{
				if (script->getScriptId().isNull())
					names.insert(script->getEmbeddedCode());
				else
					names.insert(script->getScriptId().toString());
			}
		}

		// Shuts down or sets up the server as it leaves or joins a provider.
		void Server::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			if (oldProvider)
			{
				players->setConnection(NULL);

				if (rakPeer->IsActive())
					rakPeer->Shutdown(1000);

				removeAllChildren();

				players.reset();

				connection.disconnect();
			}

			Peer::onServiceProvider(oldProvider, newProvider);

			if (newProvider)
			{
				players = shared_from(newProvider->create<Players>());

				players->setConnection(peerInterface());

				newProvider->visitDescendents(boost::bind(&Server::registerScript, this, _1));
				connection = Instance::event_descendentAdded.connect(
				    const_cast<ServiceProvider*>(newProvider), boost::bind(&Server::registerScript, this, _1), 10);
			}
		}

		Server::ClientProxy::ClientProxy(SystemAddress systemAddress, Server* server)
		    : Replicator(systemAddress, server->peerInterface()), server(server)
		{
		}

		Server::ClientProxy::~ClientProxy() {}

		// Creates a client proxy and replicator when a new connection arrives.
		PluginReceiveResult Server::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			PluginReceiveResult result = PluginInterface::OnReceive(peer, packet);
			if (result != RR_CONTINUE_PROCESSING)
				return result;

			if (packet->data[0] == ID_NEW_INCOMING_CONNECTION)
			{
				try
				{
					StandardOut::singleton()->print(
					    MESSAGE_INFO, "New connection from %s\n", packet->systemAddress.ToString());

					boost::shared_ptr<ClientProxy> proxy =
					    Creatable<Instance>::create<ClientProxy>(packet->systemAddress, this);
					proxy->setParent(this);
					proxy->sendTop();

					event_IncommingConnection.fire(this, packet->systemAddress.ToString(), proxy);
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(
					    MESSAGE_ERROR, "Server::OnReceive packet %d: %s", packet->data[0], e.what());
				}
			}

			return RR_CONTINUE_PROCESSING;
		}

		// Sends the client the server scope and the top-level replicated containers.
		void Server::ClientProxy::sendTop()
		{
			RakNet::BitStream bitStream;

			bitStream << static_cast<unsigned char>(ID_SET_GLOBALS);
			bitStream << Guid::getLocalScope().toString();

			std::vector<Instance*>::iterator end = replicationContainers.end();
			for (std::vector<Instance*>::iterator iter = replicationContainers.begin(); iter != end; iter++)
				serializeId(bitStream, *iter);

			writeProperties(replicationContainers[0], bitStream);

			peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, remotePlayerId, false);
		}

		// Handles the client's character request and passes other packets to the replicator.
		PluginReceiveResult Server::ClientProxy::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			const SystemAddress& systemAddress = packet->systemAddress;
			// Packets from another address are only passed on.
			if (systemAddress != remotePlayerId)
				return Replicator::OnReceive(peer, packet);

			switch (packet->data[0])
			{
				case ID_REQUEST_CHARACTER:
				{
					try
					{
						RakNet::BitStream inBitstream(packet->data, packet->length, false);
						inBitstream.IgnoreBits(8);

						Instance* instance;
						Guid::Data id;
						if (deserializeInstanceRef(inBitstream, instance, id))
						{
							if (NetworkSettings::singleton().printInstances)
							{
								StandardOut::singleton()->print(MESSAGE_INFO, "Received remotePlayer %s from %s", this,
								    id.readableString(4).c_str(), systemAddress.ToString());
							}

							remotePlayer = shared_from_dynamic_cast<Player>(instance);

							if (!remotePlayer)
								throw std::runtime_error("remotePlayer is NULL");

							remotePlayer->loadCharacter(true);
						}
						else
						{
							throw std::runtime_error(G3D::format("Couldn't resolve remotePlayer %s from %s",
							    id.readableString(4).c_str(), systemAddress.ToString()));
						}
					}
					catch (std::exception& e)
					{
						StandardOut::singleton()->print(MESSAGE_ERROR,
						    "Replicator::ClientProxy::OnReceive packet %d: %s", packet->data[0], e.what());
					}
					return RR_STOP_PROCESSING_AND_DEALLOCATE;
				}

				default:
					return Replicator::OnReceive(peer, packet);
			}
		}
	}
}

bool isReplicator(boost::shared_ptr<RBX::Instance> instance)
{
	return dynamic_cast<RBX::Network::Replicator*>(instance.get()) != NULL;
}

static RBX::Reflection::BoundFuncDesc<RBX::Network::Server, void(int, int), 2> f_start(&RBX::Network::Server::start,
    "Start", "port", 0, "threadSleepTime", 20, RBX::Reflection::FunctionDescriptor::AnyCaller);
static RBX::Reflection::BoundFuncDesc<RBX::Network::Server, void(int), 1> f_stop(&RBX::Network::Server::stop, "Stop",
    "blockDuration", 1000, RBX::Reflection::FunctionDescriptor::AnyCaller);

// INFERRED: object name; the binary records none.
static RBX::Reflection::BoundFuncDesc<RBX::Network::Server, int(), 0> f_getClientCount(
    &RBX::Network::Server::getClientCount, "GetClientCount", RBX::Reflection::FunctionDescriptor::AnyCaller);
static RBX::Reflection::PropDescriptor<RBX::Network::Server, int> prop_Port(
    "Port", "Data", &RBX::Network::Server::getPort, NULL, RBX::Reflection::PropertyDescriptor::STANDARD);
RBX::Reflection::SignalDesc<RBX::Network::Server, void(std::string, boost::shared_ptr<RBX::Instance>)> RBX::Network::
    Server::event_IncommingConnection("IncommingConnection", "peer", "replicator");

namespace RBX
{
	namespace Network
	{
		XmlElement* Server::write()
		{
			return NULL;
		}

		// Shuts down networking and removes client proxies.
		void Server::stop(int blockDuration)
		{
			if (rakPeer->IsActive())
				rakPeer->Shutdown(blockDuration, 0);
			removeAllChildren();
		}

		// Counts the connected client replicators.
		int Server::getClientCount()
		{
			if (children)
				return std::count_if(children->begin(), children->end(), isReplicator);
			return 0;
		}

		bool __cdecl Server::serverIsPresent(const Instance* context, bool)
		{
			const ServiceProvider* sp = ServiceProvider::findServiceProvider(context);
			return (sp ? sp->find<Server>() : 0) != 0;
		}

		// Limits script replication to approved scripts and never replicates messages.
		bool Server::ClientProxy::replicates(const Instance* instance) const
		{
			if (const Script* script = dynamic_cast<const Script*>(instance))
			{
				if (script->getScriptId().isNull())
					return server->names.find(script->getEmbeddedCode()) != server->names.end();
				else
					return server->names.find(script->getScriptId().toString()) != server->names.end();
			}
			if (dynamic_cast<const Message*>(instance))
				return false;
			return true;
		}

		// INFERRED: name from the slot; the body returns remotePlayer's stored pointer.
		Player* Server::ClientProxy::findTargetPlayer()
		{
			return remotePlayer.get();
		}

		// INFERRED: name from the slot; the inherited Replicator::sendPhysicsEnabled flag is set.
		void Server::ClientProxy::onSentMarker(long id)
		{
			sendPhysicsEnabled = true;
		}

		bool Server::askAddChild(const Instance* instance) const
		{
			return dynamic_cast<const ClientProxy*>(instance) != NULL;
		}
	}
}
