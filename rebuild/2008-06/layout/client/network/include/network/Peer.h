// Peer.h
// Declares Peer.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "ProfiledRakPeer.h"
#include "PluginInterface.h"
#include "PacketLogger.h"
#include "v8tree/Instance.h"
#include "util/RunStateOwner.h"
#include <boost/scoped_ptr.hpp>

class RakPeerInterface;

struct NativeNetworkClientServer2008Layout;

namespace RBX
{
	namespace Network
	{
		class Replicator;

		extern const char sPeer[];

		class Peer : public Reflection::Described<Peer, sPeer, Instance>,
					 public PluginInterface,
					 public Listener<RunService, Heartbeat>
		{
			friend struct ::NativeNetworkClientServer2008Layout; // NetworkClientServer2008Layout.cpp offset asserts

		private:
			boost::scoped_ptr<PacketLogger> logger;                                 // +0x138
			boost::scoped_ptr<Profiling::CodeProfiler> profilePacketsThread;        // +0x13c

		protected:
			boost::scoped_ptr<RakPeer> rakPeer;                                     // +0x140

		protected:
			Peer();                                                                 // 004b4640
			virtual ~Peer();                                                        // 004ac830 (deleting 004ad7a0)
			virtual bool askAddChild(const Instance* instance) const;               // 0049ee20
			// 00609a30 (donor Replicator.h Peer::peerInterface, out of line: Server::onServiceProvider 004a4100 and the
			// ClientProxy constructor 004a1ed0 call it; its 7-byte body mov eax,[ecx+0x140]; ret is identical-code folded)
			RakPeerInterface* peerInterface();
			virtual void onEvent(const RunService* source, Heartbeat event);       // 004add50
			virtual void onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider); // 004b5700

		public:
			// 004ae950 (donor Replicator.cpp Peer::updateNetworkSimulator: rakPeer slot 0x100 ApplyNetworkSimulator with
			// NetworkSettings maxSendBPS +0x154, minExtraPing +0x158, extraPingVariance +0x15c; caller Client::connect
			// 004a0c54). Body in PeerRecovery_004b5700.cpp.
			void updateNetworkSimulator();
			// 004ac9e0 (INFERRED name; registry placeholder func_004ac9e0): the setter of the reflected function
			// BoundFuncDesc<Peer, void(bool), 1> "LogPackets" (static initializer 007f2260). Body in
			// NetworkClientServer2008Peer.cpp.
			void logPackets(bool value);
		};
	}
}
