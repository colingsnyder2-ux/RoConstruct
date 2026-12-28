// ClientProxy.h
// Declares Server.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "Network/Server.h"
#include "Network/Replicator.h"

namespace RBX
{
	namespace Network
	{
		class Player;

		class Server::ClientProxy : public Replicator
		{
		private:
			boost::shared_ptr<Player> remotePlayer;                                 // +0x2d68 (constructor zeroes it; slot 17 004a1a30 returns it)
			Server* server;                                                         // +0x2d70 (slot 16 004a3290 reads its +0x164 name set)

		public:
			// Browser compatibility: bind exactly one newly created remote Player
			// to the connection that introduced it; no class layout change.
			bool browserBindRemotePlayer(const boost::shared_ptr<Player>& player);
			ClientProxy(SystemAddress address, Server* server);                    // 004a1ed0 (body in NetworkClientServer2008Server.cpp)
			virtual ~ClientProxy();                                                 // 004a18c0 (body in NetworkClientServer2008Server.cpp)
			// 004a2ac0 (donor Server::ClientProxy::sendTop; open). Body: BitStream; << (unsigned char)0x4b 004a6350;
			// << Guid::getLocalScope() 005a82e0 name string 004a6560; serializeId 004a8ae0 (declared in IdSerializer.h,
			// body blocked on util/GuidItem.h) for each replicationContainers entry; writeProperties 004b7f20 (declared in
			// Replicator2008.h) on replicationContainers[0]; peer->Send(&bs, 2, 3, 0, remotePlayerId, false) (slot 0x34).
			// StringSender::serializeString 004a83e0 and IdSerializer::serializeRef 004a8b90 have landed (serializeValue
			// 004b6890 is exact). Remaining blockers: util/Guid.h (core) does not declare static const Name&
			// Guid::getLocalScope() (005a82e0), and the serializeId 004a8ae0 body waits on the util/GuidItem.h (core)
			// GuidItem<Instance> guid accessor.
			// Server::OnReceive 004a4dc0 calls it non-virtually on the create<ClientProxy> 004a21c0 result.
			void sendTop();
			// slot 16 004a3290: overrides Replicator::replicates (Server script-name set lookup).
			virtual bool replicates(const Instance* instance) const override;
			// slot 17 004a1a30: returns remotePlayer (+0x2d68).
			virtual Player* findTargetPlayer() override;
			// slot 19 004a1570: sets the inherited Replicator::sendPhysicsEnabled (+0x2cd0).
			virtual void onSentMarker(long id) override;
			// slot 21 00565950: server always sends items without waiting for receivedGlobals.
			virtual bool canSendItems() override { return true; }
			// PluginInterface slot 5 override (ClientProxy vtable 008233c4 slot 5 = 004a2c20; donor
			// Server::ClientProxy::OnReceive). Body in ClientProxyOnReceive.cpp.
			virtual PluginReceiveResult OnReceive(RakPeerInterface* peer, Packet* packet) override; // 004a2c20
		};
	}
}
