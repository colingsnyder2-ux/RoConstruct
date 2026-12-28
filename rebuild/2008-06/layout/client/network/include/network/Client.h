// Client.h
// Declares Client.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "Network/Peer.h"
#include "v8tree/Service.h"
#include "RakNetTypes.h"
#include "reflection/signal.h"
#include <boost/shared_ptr.hpp>
#include <string>

class XmlElement;

namespace RBX
{
	namespace Network
	{
		extern char sClient[];

		class Client : public DescribedCreatable<Client, Peer, sClient>,
					   public Service,
					   public Listener<ServiceProvider, Closing>
		{
			friend struct ::NativeNetworkClientServer2008Layout; // NetworkClientServer2008Layout.cpp offset asserts

		private:
			SystemAddress serverId;                                                 // +0x148

		public:
			// Signals (donor Client.h:21-23; descriptors read from the binary). OnReceive 004a1070 fires them as
			// fire(this, systemAddress.ToString(), ...): 0049d2b0 (ret 0x28: string + shared_ptr), 004a0f00 (ret 0x40:
			// string, int packet id, string Exposer::IDTOString(id) -- three arguments, unlike the donor's two), 0042ce50
			// (string). Constructors 004a0020 (static initializer 007f1bd0) / 004a02e0 (007f1c00).
			static Reflection::SignalDesc<Client, void(std::string, boost::shared_ptr<Instance>)> event_ConnectionAccepted; // 00970c48
			static Reflection::SignalDesc<Client, void(std::string, int, std::string)> event_ConnectionFailed; // 00970bb4
			// 00970bb4 event_ConnectionFailed: SignalDesc<Client, void(std::string, int, std::string)> is not declared:
			// the core reflection/signal.h has no SignalDescImpl<3, ...> (the arity-3 primary template is abstract,
			// C2259). Pending a core-header proposal.
			static Reflection::SignalDesc<Client, void(std::string)> event_ConnectionRejected;                              // 00970c7c

		public:
			Client();                                                               // 004a0990
			virtual ~Client();                                                      // 0049f2e0
			virtual PluginReceiveResult OnReceive(RakPeerInterface* peer, Packet* packet); // 004a1070
			virtual XmlElement* write();                                            // 00416690 (ICF)
			void disconnect(int blockDuration);                                     // 0049f0f0 (inlined in 0049f130)
			// 004a0a70 (donor Client::connect; ret 0x28). Body in ClientRecovery_004a0a70.cpp.
			void connect(std::string server, int serverPort, int clientPort, int threadSleepTime);

		protected:
			virtual void onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider); // 0049fe50
			virtual void onEvent(const ServiceProvider* source, Closing event);    // 0049f130

		public:
			// 0049fe20 (evidence name ?clientIsPresent@Client@Network@RBX@@SA_NPBVInstance@3@_N@Z; the bool is not read)
			static bool clientIsPresent(const Instance* context, bool testInDatamodel);
		};
	}
}
