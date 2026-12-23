// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/Client2008.h"
#include "Network/Players.h"
#include "AppLeaves2008/Exposer2008.h"
#include <boost/shared_ptr.hpp>
#include <string>
#include <typeinfo>
#include "Network/API.h"
#include "security/SecurityContext.h"
#include "util/standardout.h"
#include <stdexcept>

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
				// disconnect(3000), inlined in the original.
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
			typename BoundFuncDesc<Class, Function, 1>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			typename BoundFuncDesc<Class, Function, 1>::Arg1 default1,
			Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(default1)
		{
			declareSignature(arg1Name);
		}

		// BoundFuncDesc<C, F, 4> members reflection/reflection.h declares without a body.
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 4>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 4>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			const char* arg2Name,
			const char* arg3Name,
			typename BoundFuncDesc<Class, Function, 4>::Arg3 default3,
			const char* arg4Name,
			typename BoundFuncDesc<Class, Function, 4>::Arg4 default4,
			Security security)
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
		void BoundFuncDesc<Class, Function, 4>::declareSignature(const char* arg1Name, const char* arg2Name,
			const char* arg3Name, const char* arg4Name)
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

template RBX::Reflection::SignalDesc<NetworkClient, void(std::string, boost::shared_ptr<RBX::Instance>)>::SignalDesc(
	const char*, const char*, const char*);
template RBX::Reflection::BoundFuncDesc<NetworkClient, void(std::string, int, int, int), 4>::BoundFuncDesc(
	void (NetworkClient::*)(std::string, int, int, int), const char*, const char*, const char*, const char*, int,
	const char*, int, RBX::Reflection::FunctionDescriptor::Security);
template void RBX::Reflection::BoundFuncDesc<NetworkClient, void(std::string, int, int, int), 4>::execute(
	RBX::Reflection::DescribedBase*, RBX::Reflection::FunctionDescriptor::Arguments&) const;
template RBX::Reflection::BoundFuncDesc<NetworkClient, void(int), 1>::BoundFuncDesc(void (NetworkClient::*)(int),
	const char*, const char*, int, RBX::Reflection::FunctionDescriptor::Security);
template void RBX::Reflection::BoundFuncDesc<NetworkClient, void(int), 1>::execute(RBX::Reflection::DescribedBase*,
	RBX::Reflection::FunctionDescriptor::Arguments&) const;

// (strings at 008231f0..00823218); defaults 0 for clientPort and 30 for threadSleepTime, security AnyCaller.
static RBX::Reflection::BoundFuncDesc<NetworkClient, void(std::string, int, int, int), 4> f_connect(&NetworkClient::connect, "Connect",
	"server", "serverPort", "clientPort", 0, "threadSleepTime", 30, RBX::Reflection::FunctionDescriptor::AnyCaller);

namespace RBX
{
	namespace Network
	{
		// 004a0a70
		void Client::connect(std::string server, int serverPort, int clientPort, int threadSleepTime)
		{
			if (server != "localhost" && server.find_first_of("192.168", 0, 7) != 0)
			{
				// INFERRED: the 2008 Security::Permissions value 4 (pushed as the permission argument of
				// requirePermission 00489810); the available SecurityContext.h only names None and Administrator.
				Security::Context::current().requirePermission((Security::Permissions)4, " connect to an extranet game");
			}

			SocketDescriptor socketDescriptor(clientPort, "");
			if (!rakPeer->Startup(1, threadSleepTime, &socketDescriptor, 1))
				throw std::runtime_error("Failed to start network client");

			if (!rakPeer->Connect(server.c_str(), serverPort, API::version.c_str(), (int)API::version.size(), 0))
				throw std::runtime_error("Failed to connect to server");

			StandardOut::singleton()->print(MESSAGE_INFO, "Connecting to %s:%d", server.c_str(), serverPort);

			updateNetworkSimulator();
		}
	}
}

template RBX::Reflection::SignalDesc<NetworkClient, void(std::string)>::SignalDesc(const char*, const char*);

class XmlElement;

namespace RBX
{
	namespace Network
	{
		XmlElement* Client::write()
		{
			return 0;
		}
	}
}
