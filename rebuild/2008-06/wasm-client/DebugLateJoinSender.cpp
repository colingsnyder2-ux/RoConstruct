// 2008-06 native RBX::Network::PhysicsSender step/sendPackets recovery (inactive).
// Layout and virtual identities: native-headers/Network/PhysicsSenders2008.h.
// Statement order follows the byte-exact mined analogs; all object access uses the native classes.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/part-embedded /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
#include "Network/PhysicsSenders2008.h"
#include "Network/Replicator2008.h"
#include "Network/NetworkSettings.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "Network/ClientProxy2008.h" // Server::ClientProxy: the server-side Replicator (ownership filter below is client-only)
#include "AppUnit49C_2008/Streaming2008.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/PhysicsService.h"
#include "v8tree/Service.h"
#include "util/standardout.h"
#include "reflection/signal.h"
#include <RakPeerInterface.h>
#include <GetTime.h>
#include <boost/bind.hpp>
#include <algorithm>
#include <map>

namespace
{
	struct DebugSend { unsigned int last; int sent; int skipped; DebugSend():last(0),sent(0),skipped(0) {} };
	std::map<std::pair<const void*,const void*>, DebugSend> debugSends;
	// Mutable .data float 0093cc40 in the client.
	float physicsResetValue = 2.0f;

	// 004c9cf0: the modifier bound by sendPackets at 004cd02d.
	void resetPhysicsItem(RBX::Network::PhysicsSender::PartItem& item)
	{
		item.lastFrame = item.part->getCoordinateFrame();
		item.accumulated = physicsResetValue;
		item.lastSendStep = 0;
	}

	// BROWSER DEVIATION: a client owns only its own character. The 2008 client never
	// sent physics at all (sendPhysicsEnabled is set only by the server's ClientProxy);
	// this build runs the client's sender so the server mirror follows the character.
	// Without this filter the client also sends every replicated loose part and map
	// assembly back to the server, which applies those stale samples on top of its own
	// simulation -- a dropped bomb gets yanked between two positions.
	bool isCharacterPart(const boost::shared_ptr<RBX::PartInstance>& part, RBX::ModelInstance* character)
	{
		for (RBX::Instance* node = part->getParent(); node; node = node->getParent())
			if (node == character)
				return true;
		return false;
	}
}

namespace RBX
{
	namespace Network
	{
		int PhysicsSender::sendPackets(int maxPackets)
		{
			PartItems::nth_index<1>::type& index = items.get<1>();
			PartItems::nth_index<1>::type::iterator& cursor = nextItem;
			unsigned int maxBytes = this->replicator->peer->GetMTUSize(this->replicator->remotePlayerId);
			maxBytes += NetworkSettings::singleton().physicsMtuAdjust;
			RakNet::BitStream packet(maxBytes);
			int packets = 0;
			bool open = false;

			// BROWSER DEVIATION: only a client filters; the server keeps sending every
			// assembly, as in 2008. Resolve the owned character the same way step() does,
			// and fail open when it is not available yet.
			bool clientPeer = dynamic_cast<Server::ClientProxy*>(this->replicator) == NULL;
			ModelInstance* ownedCharacter = NULL;
			if (clientPeer)
			{
				Player* player = this->replicator->findTargetPlayer();
				if (!player)
				{
					Players* players = ServiceProvider::find<Players>(this->replicator);
					if (players)
						player = players->getLocalPlayer();
				}
				if (player)
					ownedCharacter = player->getCharacter();
			}

			while (cursor != index.end())
			{
				PartItem snapshot(*cursor);
				if (clientPeer && ownedCharacter && !isCharacterPart(snapshot.part, ownedCharacter))
				{
					++cursor;
					continue;
				}

				if (!open)
				{
					if (packets >= maxPackets)
						break;
					packet.Reset();
					++packets;
					open = true;
					packet << (unsigned char)24;
					packet << (int)RakNet::GetTime();
					packet << (unsigned char)80;
				}

				bool tracked = snapshot.part && snapshot.part->getName()=="Torso" && (!clientPeer || (ownedCharacter && isCharacterPart(snapshot.part, ownedCharacter)));
				bool written = writePhysicsSnapshot(packet, snapshot);
				if (tracked && NetworkSettings::singleton().printPhysicsErrors)
				{
					DebugSend& d=debugSends[std::make_pair(static_cast<const void*>(this),static_cast<const void*>(snapshot.part.get()))];
					if(written) ++d.sent; else ++d.skipped;
					unsigned int now=RakNet::GetTime();
					if(now-d.last>=1000) { const G3D::Vector3& p=snapshot.part->getCoordinateFrame().translation; Player* target=replicator->findTargetPlayer(); Instance* parent=snapshot.part->getParent(); StandardOut::singleton()->print(MESSAGE_WARNING,"[PD] send peer=%s target=%s part=%s sent=%d skipped=%d x=%.1f z=%.1f",clientPeer ? "client" : "server",target ? target->getName().c_str() : "nil",parent ? parent->getName().c_str() : "nil",d.sent,d.skipped,p.x,p.z); d.last=now; d.sent=d.skipped=0; }
				}
				if (!written)
				{
					++cursor;
					continue;
				}

				if (snapshot.part->getPrimitive()->getAssembly())
				{
					snapshot.accumulated = physicsResetValue;
					snapshot.lastFrame = snapshot.part->getCoordinateFrame();
					index.modify(cursor, boost::bind(&resetPhysicsItem, _1));
					++cursor;
				}
				else
				{
					cursor = index.erase(cursor);
				}

				if ((unsigned int)packet.GetNumberOfBytesUsed() > maxBytes)
				{
					this->replicator->serializeId(packet, 0);
					this->replicator->peer->Send(&packet, MEDIUM_PRIORITY, RELIABLE_SEQUENCED, 0,
						this->replicator->remotePlayerId, false);
					open = false;
				}
			}

			if (open)
			{
				this->replicator->serializeId(packet, 0);
				this->replicator->peer->Send(&packet, MEDIUM_PRIORITY, RELIABLE_SEQUENCED, 0,
					this->replicator->remotePlayerId, false);
			}
			return packets;
		}

		void PhysicsSender::step()
		{
			if (!physicsService)
			{
				physicsService = shared_from(ServiceProvider::create<PhysicsService>(replicator));
				std::for_each(physicsService->parts.begin(), physicsService->parts.end(),
					boost::bind(&PhysicsSender::addPhysicsInstance, this,
						boost::bind(&shared_from<Instance>, _1)));
				partAddedConnection = PhysicsService::eventAdded.connect(physicsService.get(),
					boost::bind(&PhysicsSender::addPhysicsInstance, this, _1), 10);
			}

			++stepCount;
			ModelInstance* character = 0;
			G3D::CoordinateFrame playerFrame;
			Player* player = this->replicator->findTargetPlayer();
			// BROWSER DEVIATION: on a client the target player comes from Replicator::players
			// (+0x2c70), which can still be null early in the join; the character then lost its
			// DBL_MAX priority and competed with every loose part in the map, so its samples
			// starved and the server's mirror froze or drifted. Fall back to the Players service.
			if (!player)
			{
				Players* players = ServiceProvider::find<Players>(this->replicator);
				if (players)
					player = players->getLocalPlayer();
			}
			if (player)
			{
				character = player->getCharacter();
				if (character)
				{
					PartInstance* primary = character->getPrimaryPart();
					if (primary)
						playerFrame = primary->getCoordinateFrame();
				}
			}

			int budget = NetworkSettings::singleton().physicsReplicationUpdateRate / 30;
			if (!budget)
				budget = 1;
			PartItems::nth_index<2>::type& index = items.get<2>();
			while (budget > 0)
			{
				PartItems::nth_index<2>::type::iterator next = index.begin();
				if (next == index.end())
					break;
				PartItem snapshot(*next);
				if (snapshot.lastSendStep > 0)
					--budget;
				if (snapshot.update(playerFrame, character, stepCount))
					index.replace(next, snapshot);
				else
					break;
			}
			nextItem = items.get<1>().begin();
		}
	}
}
