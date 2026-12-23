// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "Network/Client2008.h"
#include "Network/Players.h"
#include "Network/Replicator2008.h"
#include "AppLeaves2008/Exposer2008.h"
#include "util/standardout.h"
#include <MessageIdentifiers.h>
#include <stdexcept>

extern template boost::shared_ptr<RBX::Instance>::~shared_ptr();

namespace RBX
{
	// Template members the shared headers only declare (same definitions as TimerService.cpp / ClickDetector.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D()
	{
	}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className()
	{
		return Name::declare<N>();
	}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const
	{
		return className();
	}

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable() : Reflection::Described<C, N, FactoryProduct<C, D, N> >()
	{
	}

	template<>
	inline boost::shared_ptr<Object> FactoryProduct<Network::Client, Network::Peer, Network::sClient>::Creator::create()
	    const
	{
		return Creatable<Instance>::create<Network::Client>();
	}

	namespace Reflection
	{
		template<int ArgCount, typename CallbackSignature>
		void SignalDescImpl<ArgCount, CallbackSignature>::GenericSlotAdapter::operator()(
		    typename boost::function_traits<CallbackSignature>::arg1_type arg1,
		    typename boost::function_traits<CallbackSignature>::arg2_type arg2,
		    typename boost::function_traits<CallbackSignature>::arg3_type arg3)
		{
			std::vector<boost::any> args(3);
			args[0] = arg1;
			args[1] = arg2;
			args[2] = arg3;

			wrapper->execute(args);
		}

		template void SignalDescImpl<3, void(std::string, int, std::string)>::GenericSlotAdapter::operator()(
		    std::string, int, std::string);
	}
}

template struct boost::detail::function::void_function_obj_invoker3<
    RBX::Reflection::SignalDescImpl<3, void(std::string, int, std::string)>::GenericSlotAdapter, void, std::string, int,
    std::string>;

namespace RBX
{
	template<class Class>
	size_t ServiceProvider::doGetClassIndex()
	{
		static size_t index = newIndex();
		return index;
	}

	template<class Class>
	void ServiceProvider::callDoGetClassIndex()
	{
		doGetClassIndex<Class>();
	}

	template<class Class>
	size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class>
	Class* ServiceProvider::find() const
	{
		size_t index = getClassIndex<Class>();
		Class* service;
		if (index + 1 > serviceArray.size())
		{
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
			service = NULL;
		}
		else
		{
			service = static_cast<Class*>(serviceArray[index].get());
			if (service)
				return service;
		}

		boost::shared_ptr<Instance> item = findServiceByClassName(Class::className());
		if (!item)
			return NULL;

		service = static_cast<Class*>(item.get());
		serviceArray[index] = item;
		return service;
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

	template Network::Client* ServiceProvider::find<Network::Client>() const; // 0049fc50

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
	}

	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className()
	{
		return Name::declare<N>();
	}

	template Network::Players* ServiceProvider::find<Network::Players>() const;

	namespace Network
	{
		// INFERRED: the ID_INVALID_PASSWORD case keeps &packet->systemAddress in the dead `peer` slot ([ebp+8]) and
		// reloads it once after the print; this helper reproduces that store (004a131a).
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
}
