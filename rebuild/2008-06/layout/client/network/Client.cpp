// Client.cpp
// NetworkClient connection lifecycle, RakNet peer setup, and packet logger.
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
#include "Network/API.h"
#include "Network/NetworkSettings.h"
#include "Network/Replicator.h"
#include <MessageIdentifiers.h>

// RTTI of vtable 00822d3c: Exposer : PacketLogger : PluginInterface (no other bases, no members). The only object
// is the stack Exposer of IDTOString 0049f180: PacketLogger::PacketLogger 004baa10 into a 0x20c-byte frame, then
// the vptr store 00822d3c (inline constructor), then ~PacketLogger 004baa40 (inline destructor). Slot 0 is ??_G
// 0049ed90 (~PacketLogger, then operator delete); slots 1..18 are inherited PacketLogger / PluginInterface entries.
class Exposer : protected PacketLogger
{
public:
    static const char* IDTOString(int id);   // 0049f180
};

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
