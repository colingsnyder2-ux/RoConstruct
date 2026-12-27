// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Instance.h"

#include "v8tree/Service.inl"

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

namespace RBX
{
	namespace Reflection
	{
		// BoundFuncDesc<C, F, 1> constructor with a default reflection/reflection.h declares without a body (same
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 1>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 1>::FunctionSig function, const char* name, const char* arg1Name,
		    typename BoundFuncDesc<Class, Function, 1>::Arg1 default1, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(default1)
		{
			declareSignature(arg1Name);
		}

		// BoundFuncDesc<C, F, 4> members reflection/reflection.h declares without a body.
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 4>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 4>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, const char* arg3Name, typename BoundFuncDesc<Class, Function, 4>::Arg3 default3,
		    const char* arg4Name, typename BoundFuncDesc<Class, Function, 4>::Arg4 default4, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2(),
		      default3(default3),
		      default4(default4)
		{
			declareSignature(arg1Name, arg2Name, arg3Name, arg4Name);
		}

		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 4>::declareSignature(
		    const char* arg1Name, const char* arg2Name, const char* arg3Name, const char* arg4Name)
		{
			signature.resultType = &Type::singleton<typename result_type>();
			signature.addArgument(Name::declare(arg1Name, -1), Type::singleton<typename Arg1>(), default1);
			signature.addArgument(Name::declare(arg2Name, -1), Type::singleton<typename Arg2>(), default2);
			signature.addArgument(Name::declare(arg3Name, -1), Type::singleton<typename Arg3>(), default3);
			signature.addArgument(Name::declare(arg4Name, -1), Type::singleton<typename Arg4>(), default4);
		}

		// 004a04b0: the four arguments are copied from the defaults, overridden from the call arguments, converted
		// right to left and passed straight to the bound member (no separate call<void> member in the original).
		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 4>::execute(DescribedBase* instance, Arguments& arguments) const
		{
			Value arg1 = default1;
			arguments.get(1, arg1);
			Value arg2 = default2;
			arguments.get(2, arg2);
			Value arg3 = default3;
			arguments.get(3, arg3);
			Value arg4 = default4;
			arguments.get(4, arg4);

			Class* o = dynamic_cast<Class*>(instance);
			if (!o)
				throw std::bad_cast();

			(o->*function)(arg1.convert<typename Arg1>(), arg2.convert<typename Arg2>(), arg3.convert<typename Arg3>(),
			    arg4.convert<typename Arg4>());
		}
	}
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

#pragma float_control(precise, on, push)

#pragma float_control(pop)

#include "Network/Replicator2008.h"
#include <MessageIdentifiers.h>
#include "reflection/reflection.inl"

// Both live in ServiceFind.cpp.
extern template RBX::Network::Players* RBX::ServiceProvider::find<RBX::Network::Players>() const;
extern template RBX::Network::Client* RBX::ServiceProvider::find<RBX::Network::Client>() const;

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

		void Client::disconnect(int blockDuration)
		{
			removeAllChildren();
			rakPeer->CloseConnection(serverId, true, 0);
			rakPeer->Shutdown(blockDuration, 0);
		}
	}

	// INFERRED: the ServiceProvider Closing event, defined exactly as the unit-local class in DataModelClose.cpp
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
