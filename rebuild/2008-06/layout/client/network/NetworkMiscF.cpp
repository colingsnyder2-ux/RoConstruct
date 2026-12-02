// =============================================================================
// NetworkMiscF.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/NetworkMiscF.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source /I{headers}/boost-noinline-shared-destructor
// 2008-06 native RBX::Network::Client (inactive); evidence in native-headers/Network/Client2008.h.
// Verified by tests/record_native_network_client_server2008.py. Original bodies: constructor 004a0990,
// DescribedCreatable<Client> 0049ff10, FactoryProduct<Client> 0049eef0 / ~FactoryProduct 0049edb0, destructor
// 0049f2e0 (deleting 0049f4e0), classDescriptor 0049eb30 (atexit 007fba60).
#include <boost/thread/once.hpp>
#include "Network/Client2008.h"

extern template boost::shared_ptr<RBX::Instance>::~shared_ptr();

namespace RBX
{
	// Template members the shared headers only declare (same definitions as TimerService.cpp / ClickDetector.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	namespace Reflection
	{
		// 0049fa40: SignalDescImpl<3, void(std::string, int, std::string)>::GenericSlotAdapter::operator() of
		// event_ConnectionFailed (00970bb4). The binary's RTTI names SignalDescImpl<3, ...>::GenericSlotAdapter
		// (004a0900); its boost::function invoker 0049fd90 (function vtable 00822fa8) calls this body. Same shape as the
		// arity-1 adapter in reflection/signal.h: Arguments(3) (0041b170), any::operator= per argument (string 00417230,
		// int holder vtable 008106cc), then wrapper->execute (GenericSlotWrapper slot 1). The core header declares the
		// operator only; the definition lives here like the FactoryProduct members above.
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

// 0049fd90: the boost::function<void(std::string, int, std::string)> invoker of that adapter (function vtable
// 00822fa8 slot 1): copies both strings and calls 0049fa40 on the stored functor.
template struct boost::detail::function::void_function_obj_invoker3<
	RBX::Reflection::SignalDescImpl<3, void(std::string, int, std::string)>::GenericSlotAdapter,
	void, std::string, int, std::string>;

namespace RBX
{

	// 0049fc50: ServiceProvider::find<Client>() const (320 B), the only callee of Client::clientIsPresent 0049fe20
	// (call at 0049fe33). Same template body as TeamsServiceFind.cpp / WorkspaceServiceFind.cpp: getClassIndex<Client>
	// (call_once 00557330 on callDoGetClassIndex<Client> 0049f200, doGetClassIndex 0049f030), serviceArray.resize
	// 004124c0, then findServiceByClassName 00572a90 with Client::className() inlined to Name::declare<sClient>
	// (call_once on callDoDeclare 004968f0, doDeclare 004961d0 over sClient 00938c88), shared_ptr assign 004025b0 and
	// the out-of-line ~shared_ptr<Instance> 00600660.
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

	template Network::Client* ServiceProvider::find<Network::Client>() const;   // 0049fc50

	// INFERRED: the ServiceProvider Closing event, defined exactly as the unit-local class in DataModelClose.cpp
	// (an empty class: RTTI .?AV?$Listener@VServiceProvider@RBX@@VClosing@2@@RBX@@ names it a class; 0049f130
	// receives it by value and never reads it, ret 8 = source pointer + the one-byte event slot).
	class Closing
	{
	};

	namespace Network
	{

		// 0049f130 (Listener<ServiceProvider, Closing> slot 0, entered through the +0x144 subobject; inlines
		// disconnect 0049f0f0 with 3000). The complete RBX::Closing follows the unit-local definition in
		// DataModelClose.cpp (the native v8tree/Service.h only forward-declares it), defined above.
		void Client::onEvent(const ServiceProvider* source, Closing event)
		{
			disconnect(3000);
		}
	}
}
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
