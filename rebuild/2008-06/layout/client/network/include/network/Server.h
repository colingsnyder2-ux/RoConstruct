// Server.h
// Declares Server.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "Network/Peer.h"
#include "v8tree/Service.h"
#include "reflection/signal.h"
#include <boost/signals/connection.hpp>
#include <boost/shared_ptr.hpp>
#include <set>
#include <string>

class XmlElement;

namespace RBX
{
	namespace Network
	{
		class Players;

		extern char sServer[];

		class Server : public DescribedCreatable<Server, Peer, sServer>,
					   public Service
		{

		public:
			class ClientProxy;

		private:
			int outgoingPort;                                                       // +0x144
			boost::shared_ptr<Players> players;                                     // +0x148
			boost::signals::scoped_connection connection;                           // +0x150 (name provisional)
			std::set<std::string> names;                                            // +0x164 (name provisional)

		public:
			// 00970ebc (donor Server.h event_IncommingConnection): fired by OnReceive 004a4dc0 through 0049d2b0 with
			// (systemAddress.ToString(), shared_ptr<ClientProxy> converted to shared_ptr<Instance>).
			static Reflection::SignalDesc<Server, void(std::string, boost::shared_ptr<Instance>)> event_IncommingConnection;

		public:
			Server();                                                               // 004a4b30
			virtual ~Server();                                                      // 004a3540
			// 004a1560 (`mov eax, [ecx+0x144]; ret`; identical-code folded with Feature::getTopBottom): the getter of the
			int getPort() const { return outgoingPort; } // 004a1560
			void stop(int blockDuration);                                           // 004a1880 (donor Server::stop, bound as "Stop")
			void start(int port, int threadSleepTime);                              // 004a1d80 (donor Server::start, bound as "Start" by 007f1c50)
			int getClientCount();                                                   // 004a2250 (donor Server::getClientCount)
			virtual XmlElement* write();                                            // 00416690 (ICF)
			virtual PluginReceiveResult OnReceive(RakPeerInterface* peer, Packet* packet); // 004a4dc0

		protected:
			virtual void onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider); // 004a4100
			virtual bool askAddChild(const Instance* instance) const;               // 004a3640

		private:
			// 004a31d0 (thiscall, ret 8; name provisional, no symbol evidence): dynamic_cast<Script*> (type descriptor
			// 0092e1c8 .?AVScript@RBX@@), then inserts the script id (Script +0x138, when not empty: +0x14c size) or the
			// embedded source (*Script +0x130) into names (+0x164) via set::insert 004a2eb0. onServiceProvider 004a4100
			// binds it with boost::bind(&Server::registerScript, this, _1) into visitDescendents 004a27e0 and
			// Instance::event_descendentAdded.connect 004a3340.
			void registerScript(boost::shared_ptr<Instance> instance);

		public:
			// 004a40d0 (evidence name ?serverIsPresent@Server@Network@RBX@@SA_NPBVInstance@3@_N@Z; the bool is not read)
			static bool serverIsPresent(const Instance* context, bool testInDatamodel);
		};
	}
}
