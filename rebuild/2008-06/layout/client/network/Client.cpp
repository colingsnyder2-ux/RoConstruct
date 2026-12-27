// Client.cpp
// Network client: connects to a server, handles packets and disconnects.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Instance.h"

namespace RBX
{
	namespace Reflection
	{
		template<typename CallbackSignature>
		class SignalDescImpl<3, CallbackSignature> : public TSignalDesc<CallbackSignature>
		{
		public:
			class GenericSlotAdapter
			{
				boost::shared_ptr<GenericSlotWrapper> wrapper;

			public:
				GenericSlotAdapter(GenericSlotWrapper*);
				void operator()(typename boost::function_traits<CallbackSignature>::arg1_type,
				    typename boost::function_traits<CallbackSignature>::arg2_type,
				    typename boost::function_traits<CallbackSignature>::arg3_type);
			};

		protected:
			SignalDescImpl(ClassDescriptor& classDescriptor, const char* name) : TSignalDesc(classDescriptor, name) {}

			virtual boost::signals::connection connectGeneric(
			    SignalInstance*, GenericSlotWrapper*, boost::signals::connect_position) const;

		public:
			void fire(SignalSource* source, typename boost::function_traits<CallbackSignature>::arg1_type arg1,
			    typename boost::function_traits<CallbackSignature>::arg2_type arg2,
			    typename boost::function_traits<CallbackSignature>::arg3_type arg3);
		};

		template<typename Class>
		class SignalDesc<Class, void(std::string, int, std::string)>
		    : public SignalDescImpl<3, void(std::string, int, std::string)>
		{
			typedef void CallbackSignature(std::string, int, std::string);

		public:
			// Declares a three-argument signal with its argument names and types.
			SignalDesc(const char* name, const char* arg1name, const char* arg2name, const char* arg3name)
			    : SignalDescImpl<3, CallbackSignature>(Class::classDescriptor(), name)
			{
				SignatureDescriptor::Item a1 = {&Name::declare(arg1name, -1),
				    &Type::singleton<boost::function_traits<CallbackSignature>::arg1_type>()};
				signature.arguments.push_back(a1);
				SignatureDescriptor::Item a2 = {&Name::declare(arg2name, -1),
				    &Type::singleton<boost::function_traits<CallbackSignature>::arg2_type>()};
				signature.arguments.push_back(a2);
				SignatureDescriptor::Item a3 = {&Name::declare(arg3name, -1),
				    &Type::singleton<boost::function_traits<CallbackSignature>::arg3_type>()};
				signature.arguments.push_back(a3);
			}
		};

		template<typename CallbackSignature>
		SignalDescImpl<3, CallbackSignature>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* w) : wrapper(w)
		{
		}

		// Packs the three signal arguments into a list for a script slot.
		template<typename CallbackSignature>
		void SignalDescImpl<3, CallbackSignature>::GenericSlotAdapter::operator()(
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

		template<typename CallbackSignature>
		boost::signals::connection SignalDescImpl<3, CallbackSignature>::connectGeneric(
		    SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
		{
			return static_cast<typename TSignalDesc<CallbackSignature>::TSignalInstance*>(instance)->connect(
			    GenericSlotAdapter(wrapper), pos);
		}
	}
}

#include "Network/Client2008.h"
#include "Network/Players.h"
#include "AppLeaves2008/Exposer2008.h"
#include "Network/API.h"
#include "security/SecurityContext.h"
#include "Network/NetworkSettings.h"

namespace RBX
{
	namespace Network
	{
		// Disconnects and shuts down when leaving a provider, and sets up networking on joining one.
		// 0049fe50
		void Client::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			Notifier<ServiceProvider, Closing>::disconnect(oldProvider, this);

			if (oldProvider)
			{
				removeAllChildren();
				rakPeer->CloseConnection(serverId, true, 0);
				rakPeer->Shutdown(3000, 0);

				Players* p = oldProvider->find<Players>();
				p->setConnection(NULL);
			}

			Peer::onServiceProvider(oldProvider, newProvider);

			if (newProvider)
			{
				Players* p = newProvider->create<Players>();
				p->setConnection(rakPeer.get());
			}

			Notifier<ServiceProvider, Closing>::connect(newProvider, this);
		}
	}
}

const char* Exposer::IDTOString(int id)
{
	Exposer exposer;
	return exposer.PacketLogger::IDTOString((unsigned char)id);
}

typedef RBX::Network::Client NetworkClient;

// (strings at 008231f0..00823218); defaults 0 for clientPort and 30 for threadSleepTime, security AnyCaller.
static RBX::Reflection::BoundFuncDesc<NetworkClient, void(std::string, int, int, int), 4> f_connect(
    &NetworkClient::connect, "Connect", "server", "serverPort", "clientPort", 0, "threadSleepTime", 30,
    RBX::Reflection::FunctionDescriptor::AnyCaller);

namespace RBX
{
	namespace Network
	{
		// Starts the network client and connects to a server, requiring permission for non-local addresses.
		// 004a0a70
		void Client::connect(std::string server, int serverPort, int clientPort, int threadSleepTime)
		{
			if (server != "localhost" && server.find_first_of("192.168", 0, 7) != 0)
			{
				// INFERRED: the 2008 Security::Permissions value 4 (pushed as the permission argument of requirePermission 00489810); the available SecurityContext.h only names None and Administrator.
				Security::Context::current().requirePermission(
				    (Security::Permissions)4, " connect to an extranet game");
			}

			SocketDescriptor socketDescriptor(clientPort, "");
			if (!rakPeer->Startup(1, threadSleepTime, &socketDescriptor, 1))
				throw std::runtime_error("Failed to start network client");

			if (!rakPeer->Connect(server.c_str(), serverPort, API::version.c_str(), (int)API::version.size(), 0))
				throw std::runtime_error("Failed to connect to server");

			StandardOut::singleton()->print(MESSAGE_INFO, "Connecting to %s:%d", server.c_str(), serverPort);

			updateNetworkSimulator();
		}

		XmlElement* Client::write()
		{
			return 0;
		}
	}
}

static RBX::Reflection::BoundFuncDesc<RBX::Network::Client, void(int), 1> f_disconnect(
    &RBX::Network::Client::disconnect, "Disconnect", "blockDuration", 3000,
    RBX::Reflection::FunctionDescriptor::AnyCaller); // 00970cb0

RBX::Reflection::SignalDesc<RBX::Network::Client, void(std::string, boost::shared_ptr<RBX::Instance>)> RBX::Network::
    Client::event_ConnectionAccepted("ConnectionAccepted", "peer", "replicator");

// 00970c7c Client::event_ConnectionRejected (dynamic initializer 007f1c00: "ConnectionRejected" 0082326c, "peer" 00823258;
// SignalDesc ctor 004a02e0; atexit 007fbae0).
RBX::Reflection::SignalDesc<RBX::Network::Client, void(std::string)> RBX::Network::Client::event_ConnectionRejected(
    "ConnectionRejected", "peer");

// 00970bb4 (dynamic initializer 007f1c20)
RBX::Reflection::SignalDesc<RBX::Network::Client, void(std::string, int, std::string)> RBX::Network::Client::
    event_ConnectionFailed("ConnectionFailed", "peer", "code", "reason");

namespace RBX
{
	namespace Network
	{
		std::string API::version;

		// Stores the protocol version and forces network classes to register.
		void API::init(const char* v)
		{
			version = v;
			Instance::classDescriptor();
			Instance::classDescriptor();
			Player::classDescriptor();
			Players::classDescriptor();
			Instance::classDescriptor();
			NetworkSettings::classDescriptor();
			NetworkSettings::singleton();
		}
	}
}

#include "Network/Replicator2008.h"
#include <MessageIdentifiers.h>
#include "reflection/reflection.inl"

// Both live in ServiceFind.cpp.

extern template boost::shared_ptr<RBX::Instance>::~shared_ptr();

namespace RBX
{
	template<>
	inline boost::shared_ptr<Object> FactoryProduct<Network::Client, Network::Peer, Network::sClient>::Creator::create()
	    const
	{
		return Creatable<Instance>::create<Network::Client>();
	}

	namespace Network
	{
		char sClient[] = "NetworkClient"; // 00938c88 (classDescriptor 0049eb30, constructor setName)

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

		// INFERRED: the ID_INVALID_PASSWORD case keeps &packet->systemAddress in the dead `peer` slot ([ebp+8]) and reloads it once after the print; this helper reproduces that store (004a131a).
		static __forceinline const SystemAddress* stash(const SystemAddress* volatile& slot, const SystemAddress* v)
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
					event_ConnectionFailed.fire(
					    this, packet->systemAddress.ToString(), packet->data[0], Exposer::IDTOString(packet->data[0]));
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
					StandardOut::singleton()->print(
					    MESSAGE_ERROR, "Invalid version from %s", stash(paddress, &packet->systemAddress)->ToString());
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
		template<typename CallbackSignature>
		void SignalDescImpl<3, CallbackSignature>::fire(SignalSource* source, // 004a0f00
		    typename boost::function_traits<CallbackSignature>::arg1_type arg1,
		    typename boost::function_traits<CallbackSignature>::arg2_type arg2,
		    typename boost::function_traits<CallbackSignature>::arg3_type arg3)
		{
			if (TSignalInstance* instance = findSig(source))
				(*instance)(arg1, arg2, arg3);
		}
	}
}
