// Client.cpp
// Network client: connects to a server, handles packets and disconnects.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Instance.h"

namespace RBX
{
	namespace Reflection
	{
		template <typename Class>
		class SignalDesc<Class, void(std::string, int, std::string)>
		    : public SignalDescImpl<3, void(std::string, int, std::string)>
		{
			typedef void CallbackSignature(std::string, int, std::string);

		public:
			// Declares a three-argument signal with its argument names and types.
			SignalDesc(const char* name, const char* arg1name, const char* arg2name, const char* arg3name)
			    : SignalDescImpl<3, CallbackSignature>(Class::classDescriptor(), name)
			{
				SignatureDescriptor::Item item1 = {&Name::declare(arg1name, -1),
				    &Type::singleton<boost::function_traits<CallbackSignature>::arg1_type>()};
				signature.arguments.push_back(item1);
				SignatureDescriptor::Item item2 = {&Name::declare(arg2name, -1),
				    &Type::singleton<boost::function_traits<CallbackSignature>::arg2_type>()};
				signature.arguments.push_back(item2);
				SignatureDescriptor::Item item3 = {&Name::declare(arg3name, -1),
				    &Type::singleton<boost::function_traits<CallbackSignature>::arg3_type>()};
				signature.arguments.push_back(item3);
			}
		};

		template <int N, typename CallbackSignature>
		SignalDescImpl<N, CallbackSignature>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* w) : wrapper(w)
		{
		}

		// Packs the three signal arguments into a list for a script slot.
		template <int N, typename CallbackSignature>
		void SignalDescImpl<N, CallbackSignature>::GenericSlotAdapter::operator()(
		    typename boost::function_traits<CallbackSignature>::arg1_type a1,
		    typename boost::function_traits<CallbackSignature>::arg2_type a2,
		    typename boost::function_traits<CallbackSignature>::arg3_type a3)
		{
			std::vector<boost::any> args(3);
			args[0] = a1;
			args[1] = a2;
			args[2] = a3;
			wrapper->execute(args);
		}

		template <int N, typename CallbackSignature>
		boost::signals::connection SignalDescImpl<N, CallbackSignature>::connectGeneric(
		    SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<CallbackSignature>::TSignalInstance*>(instance)->connect(
			    GenericSlotAdapter(wrapper), pos);
		}
	}
}

#include "Network/Client.h"
#include "Network/Server.h"
#include "Network/Players.h"
#include "Exposer.h"
#include "Network/API.h"
#include "security/SecurityContext.h"
#include "Network/NetworkSettings.h"
#include "Network/Replicator.h"
#include <MessageIdentifiers.h>
#include "v8tree/ServiceFind.h"

namespace RBX
{
	namespace Network
	{
		// Disconnects and shuts down when leaving a provider, and sets up networking on joining one.
		void Client::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			Notifier<ServiceProvider, Closing>::disconnect(oldProvider, this);

			if (oldProvider)
			{
				removeAllChildren();
				rakPeer->CloseConnection(serverId, true, 0);
				rakPeer->Shutdown(3000, 0);

				Players* players = oldProvider->find<Players>();
				players->setConnection(NULL);
			}

			Peer::onServiceProvider(oldProvider, newProvider);

			if (newProvider)
			{
				Players* players = newProvider->create<Players>();
				players->setConnection(rakPeer.get());
			}

			Notifier<ServiceProvider, Closing>::connect(newProvider, this);
		}
	}
}

const char* Exposer::IDTOString(int id)
{
	Exposer exposer;
	return exposer.PacketLogger::IDTOString(static_cast<unsigned char>(id));
}

typedef RBX::Network::Client NetworkClient;

static RBX::Reflection::BoundFuncDesc<NetworkClient, void(std::string, int, int, int), 4> f_connect(
    &NetworkClient::connect, "Connect", "server", "serverPort", "clientPort", 0, "threadSleepTime", 30,
    RBX::Reflection::FunctionDescriptor::AnyCaller);

namespace RBX
{
	namespace Network
	{
		// Starts the network client and connects to a server, requiring permission for non-local addresses.
		void Client::connect(std::string server, int serverPort, int clientPort, int threadSleepTime)
		{
			if (server != "localhost" && server.find_first_of("192.168", 0, 7) != 0)
			{
				// INFERRED: 2008 Security::Permissions value 4; SecurityContext.h only names None and Administrator.
				Security::Context::current().requirePermission(
				    (Security::Permissions)4, " connect to an extranet game");
			}

			SocketDescriptor socketDescriptor(clientPort, "");
			if (!rakPeer->Startup(1, threadSleepTime, &socketDescriptor, 1))
				throw std::runtime_error("Failed to start network client");

			if (!rakPeer->Connect(server.c_str(), serverPort, API::version.c_str(), static_cast<int>(API::version.size()), 0))
				throw std::runtime_error("Failed to connect to server");

			StandardOut::singleton()->print(MESSAGE_INFO, "Connecting to %s:%d", server.c_str(), serverPort);

			updateNetworkSimulator();
		}

		XmlElement* Client::write()
		{
			return 0;
		}
	}

	static Reflection::BoundFuncDesc<Network::Client, void(int), 1> f_disconnect(
	    &Network::Client::disconnect, "Disconnect", "blockDuration", 3000,
	    Reflection::FunctionDescriptor::AnyCaller);

	Reflection::SignalDesc<Network::Client, void(std::string, boost::shared_ptr<Instance>)>
	    Network::Client::event_ConnectionAccepted("ConnectionAccepted", "peer", "replicator");

	Reflection::SignalDesc<Network::Client, void(std::string)> Network::Client::event_ConnectionRejected(
	    "ConnectionRejected", "peer");

	Reflection::SignalDesc<Network::Client, void(std::string, int, std::string)>
	    Network::Client::event_ConnectionFailed("ConnectionFailed", "peer", "code", "reason");

	namespace Network
	{
		std::string API::version;

		// Stores the protocol version and forces network classes to register.
		void API::init(const char* v)
		{
			version = v;
			Client::classDescriptor();
			Server::classDescriptor();
			Player::classDescriptor();
			Players::classDescriptor();
			GlobalSettings::classDescriptor();
			NetworkSettings::classDescriptor();
			NetworkSettings::singleton();
		}
	}

	template <>
	inline boost::shared_ptr<Object>
	FactoryProduct<Network::Client, Network::Peer, Network::sClient>::Creator::create() const
	{
		return Creatable<Instance>::create<Network::Client>();
	}

	namespace Network
	{
		char sClient[] = "NetworkClient";

		Client::Client()
		{
			setName(sClient);
		}

		bool Client::clientIsPresent(const Instance* context, bool testInDatamodel)
		{
			return ServiceProvider::find<Client>(ServiceProvider::findServiceProvider(context)) != NULL;
		}

		Client::~Client()
		{
			rakPeer->CloseConnection(serverId, true, 0);
		}

		// Closes the server connection and removes replicators.
		void Client::disconnect(int blockDuration)
		{
			removeAllChildren();
			rakPeer->CloseConnection(serverId, true, 0);
			rakPeer->Shutdown(blockDuration, 0);
		}
	}

	// INFERRED: the ServiceProvider Closing event.
	class Closing
	{
	};

	namespace Network
	{
		void Client::onEvent(const ServiceProvider* source, Closing event)
		{
			disconnect(3000);
		}

		// INFERRED: the ID_INVALID_PASSWORD case keeps &packet->systemAddress in the dead `peer` slot ([ebp+8]) and reloads it once after the print; this
		// helper reproduces that store.
		static const SystemAddress* stash(const SystemAddress* volatile& slot, const SystemAddress* v)
		{
			slot = v;
			return v;
		}

		// Handles connection results from RakNet, including accept, rejection and disconnect.
		PluginReceiveResult Client::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			PluginReceiveResult result = PluginInterface::OnReceive(peer, packet);
			if (result != RR_CONTINUE_PROCESSING)
				return result;

			switch (packet->data[0])
			{
				case ID_CONNECTION_REQUEST_ACCEPTED:
					try
					{
						StandardOut::singleton()->print(
						    MESSAGE_INFO, "Connection accepted from %s\n", packet->systemAddress.ToString());
						serverId = packet->systemAddress;

						boost::shared_ptr<Replicator> proxy =
						    Creatable<Instance>::create<Replicator>(packet->systemAddress, rakPeer.get());
						proxy->setParent(this);

						event_ConnectionAccepted.fire(this, packet->systemAddress.ToString(), proxy);
					}
					catch (std::exception& e)
					{
						StandardOut::singleton()->print(
						    MESSAGE_ERROR, "Client::OnReceive packet %d: %s", packet->data[0], e.what());
						return RR_CONTINUE_PROCESSING;
					}
					break;

				case ID_CONNECTION_ATTEMPT_FAILED:
				case ID_NO_FREE_INCOMING_CONNECTIONS:
				case ID_CONNECTION_BANNED:
					try
					{
						StandardOut::singleton()->print(MESSAGE_ERROR, "Failed to connect to %s. %s\n",
						    packet->systemAddress.ToString(), Exposer::IDTOString(packet->data[0]));
						event_ConnectionFailed.fire(this, packet->systemAddress.ToString(), packet->data[0],
						    Exposer::IDTOString(packet->data[0]));
					}
					catch (std::exception& e)
					{
						StandardOut::singleton()->print(
						    MESSAGE_ERROR, "Client::OnReceive packet %d: %s", packet->data[0], e.what());
						return RR_CONTINUE_PROCESSING;
					}
					break;

				case ID_INVALID_PASSWORD:
					try
					{
						const SystemAddress* volatile paddress;
						StandardOut::singleton()->print(MESSAGE_ERROR, "Invalid version from %s",
						    stash(paddress, &packet->systemAddress)->ToString());
						const SystemAddress& address = *paddress;
						event_ConnectionFailed.fire(
						    this, address.ToString(), packet->data[0], Exposer::IDTOString(packet->data[0]));
						event_ConnectionRejected.fire(this, address.ToString());
					}
					catch (std::exception& e)
					{
						StandardOut::singleton()->print(
						    MESSAGE_ERROR, "Client::OnReceive packet %d: %s", packet->data[0], e.what());
						return RR_CONTINUE_PROCESSING;
					}
					break;

				case ID_DISCONNECTION_NOTIFICATION:
				case ID_CONNECTION_LOST:
					serverId = UNASSIGNED_SYSTEM_ADDRESS;
					break;
			}

			return RR_CONTINUE_PROCESSING;
		}
	}

	namespace Reflection
	{
		template <int N, typename CallbackSignature>
		void SignalDescImpl<N, CallbackSignature>::fire(SignalSource* source,
		    typename boost::function_traits<CallbackSignature>::arg1_type arg1,
		    typename boost::function_traits<CallbackSignature>::arg2_type arg2,
		    typename boost::function_traits<CallbackSignature>::arg3_type arg3)
		{
			if (TSignalInstance* instance = findSig(source))
				(*instance)(arg1, arg2, arg3);
		}
	}
}

#include "Network/ClientProxy.h"
#include "script/Script.h"
#include "MessageIdentifiers.h"
#include "Network/PacketIds.h"
#include "util/Streaming.h"
#include "v8datamodel/Message.h"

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
