// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
#include "reflection/signal.h"
#include <RakPeerInterface.h>
#include <GetTime.h>
#include <boost/bind.hpp>
#include <algorithm>

namespace
{
	float physicsResetValue = 2.0f;

	void resetPhysicsItem(RBX::Network::PhysicsSender::PartItem& item)
	{
		item.lastFrame = item.part->getCoordinateFrame();
		item.accumulated = physicsResetValue;
		item.lastSendStep = 0;
	}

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

				if (!writePhysicsSnapshot(packet, snapshot))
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
					this->replicator->peer->Send(
					    &packet, MEDIUM_PRIORITY, RELIABLE_SEQUENCED, 0, this->replicator->remotePlayerId, false);
					open = false;
				}
			}

			if (open)
			{
				this->replicator->serializeId(packet, 0);
				this->replicator->peer->Send(
				    &packet, MEDIUM_PRIORITY, RELIABLE_SEQUENCED, 0, this->replicator->remotePlayerId, false);
			}
			return packets;
		}

		void PhysicsSender::step()
		{
			if (!physicsService)
			{
				physicsService = shared_from(ServiceProvider::create<PhysicsService>(replicator));
				std::for_each(physicsService->parts.begin(), physicsService->parts.end(),
				    boost::bind(&PhysicsSender::addPhysicsInstance, this, boost::bind(&shared_from<Instance>, _1)));
				partAddedConnection = PhysicsService::eventAdded.connect(
				    physicsService.get(), boost::bind(&PhysicsSender::addPhysicsInstance, this, _1), 10);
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
