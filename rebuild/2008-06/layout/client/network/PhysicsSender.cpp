// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_PRIMITIVE_NATIVE_BODY
#define NATIVE_CLUMP_DECL
#define NATIVE_REPLICATOR_NO_STATS_ITEM
#include "Network/PhysicsSenders2008.h"
#include "Network/Replicator2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8world/AssemblyLayout.h"
#include "v8world/Joints2008.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "Network/NetworkSettings.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "Network/ClientProxy2008.h" // Server::ClientProxy: the server-side Replicator (ownership filter below is client-only)
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PhysicsService.h"
#include "v8tree/Service.h"
#include "reflection/signal.h"
#include <RakPeerInterface.h>
#include <GetTime.h>
#include <boost/bind.hpp>
#include <algorithm>
#include "util/Math.h"
#include <G3D/g3dmath.h>
#include <float.h>
#include "AppUnit4BC_2008/AssociationTimeStamp.h"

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

namespace RBX
{
	namespace Network
	{
		// 004ca980 (thiscall, ret 8; INFERRED name in PhysicsSenders2008.h). Evidence:
		bool PhysicsSender::writePhysicsSnapshot(RakNet::BitStream& bitStream, const PartItem& item)
		{
			PartInstance* part = item.part.get();
			if (replicator->isSerializePending(part))
				return false;

			if (!replicator->trySerializeId(bitStream, part))
				return false;

			const G3D::CoordinateFrame& cf = part->getCoordinateFrame();
			IPhysicsSender::writePosition(bitStream, cf.translation, item.error < 20.0f);

			// INFERRED: the target expands the normalization inline (fsqrt, fld1/fdivrp, products stored back into q),
			Quaternion q(cf.rotation);
			float inverse = 1.0f / (float)sqrt(q.z * q.z + q.y * q.y + q.x * q.x + q.w * q.w);
			q.x *= inverse;
			q.y *= inverse;
			q.z *= inverse;
			q.w *= inverse;
			bitStream.WriteNormQuat(q.w, q.x, q.y, q.z);

			Assembly* assembly = part->getPrimitive()->getAssembly();
			int motors = assembly ? assembly->numMotors() : 0;
			bitStream << (unsigned char)motors;
			for (int i = 0; i < motors; i++)
			{
				float angle = 0.0f;
				if (MotorJoint* motor = assembly->getMotor(i))
					angle = motor->getCurrentAngle();
				unsigned char value = Math::rotationToByte(angle);
				bitStream << value;
			}
			return true;
		}
	}
}

namespace
{
	typedef boost::_bi::bind_t<boost::shared_ptr<RBX::PartInstance>,
	    boost::shared_ptr<RBX::PartInstance> (*)(RBX::PartInstance*), boost::_bi::list1<boost::arg<1> > >
	    SenderSharedFromPart;
	typedef boost::_bi::bind_t<void,
	    boost::_mfi::mf1<void, RBX::Network::PhysicsSender, boost::shared_ptr<RBX::Instance> >,
	    boost::_bi::list2<boost::_bi::value<RBX::Network::PhysicsSender*>, SenderSharedFromPart> >
	    SenderAddPart;
}

template SenderAddPart std::for_each(
    std::set<RBX::PartInstance*>::iterator, std::set<RBX::PartInstance*>::iterator, SenderAddPart);

namespace RBX
{
	namespace Network
	{
		void IPhysicsSender::readPosition(RakNet::BitStream& bitStream, G3D::Vector3& position)
		{
			bool compressed;
			bitStream >> compressed;
			if (compressed)
			{
				unsigned short x;
				unsigned short y;
				unsigned short z = 0;
				if (!bitStream.ReadBits((unsigned char*)&x, 15))
					throw std::runtime_error("IPhysicsSender::readPosition failed reading x");
				if (!bitStream.ReadBits((unsigned char*)&y, 14))
					throw std::runtime_error("IPhysicsSender::readPosition failed reading y");
				if (!bitStream.ReadBits((unsigned char*)&z, 15))
					throw std::runtime_error("IPhysicsSender::readPosition failed reading z");
				position.x = x / 16.0f - 1024.0f;
				position.y = y / 16.0f - 512.0f;
				position.z = z / 16.0f - 1024.0f;
			}
			else
			{
				if (!bitStream.ReadVector(position.x, position.y, position.z))
					throw std::runtime_error("IPhysicsSender::readPosition failed reading vector");
			}
		}
	}
}

#define NATIVE_PRIMITIVE_NATIVE_BODY
#define NATIVE_CLUMP_DECL // the 2008 RBX::Clump / RBX::Assembly of v8world/AssemblyLayout.h (getMaxRadius)

namespace
{
	float physicsMinError = 3.0f;        // 0093cc38 INFERRED name: low bound of the error clamp in 004c9e30
	float physicsMaxError = 1000.0f;     // 0093cc3c INFERRED name: high bound of the error clamp in 004c9e30
	float physicsMaxAccumulated = 50.0f; // 0093cc44 INFERRED name: high bound of the accumulated clamp in 004c9e30
}

namespace RBX
{
	namespace Network
	{
		bool PhysicsSender::PartItem::update(
		    const G3D::CoordinateFrame& reference, ModelInstance* character, int newSequence)
		{
			if (lastSendStep >= newSequence)
				return false;

			Assembly* assembly = part->getPrimitive()->getAssembly();
			if (assembly)
				accumulated = G3D::clamp(assembly->getMaxRadius() * 2.0f, accumulated, physicsMaxAccumulated);
			float radius = assembly ? assembly->getMaxRadius() : 0.0f;

			error = Math::taxiCabMagnitude(part->getCoordinateFrame().translation - reference.translation) - radius;
			error = G3D::clamp(error, physicsMinError, physicsMaxError);

			if (lastSendStep == -1)
			{
				priority = accumulated * accumulated / error;
				lastFrame = part->getCoordinateFrame();
			}
			else if (part->isDescendentOf(character))
			{
				priority = DBL_MAX;
			}
			else
			{
				float delta = Math::taxiCabMagnitude(part->getCoordinateFrame().translation - lastFrame.translation);
				float rotation = (part->getCoordinateFrame().rotation != lastFrame.rotation) ? 1.0f : 0.0f;
				priority = (rotation + delta) / error * accumulated * accumulated;
			}
			lastSendStep = newSequence;
			return true;
		}
	}
}

#define NATIVE_PRIMITIVE_NATIVE_BODY
#define NATIVE_CLUMP_DECL
#define NATIVE_REPLICATOR_NO_STATS_ITEM

namespace RBX
{
	namespace Network
	{
		void DirectPhysicsReceiver::receivePacket(RakNet::BitStream& bitStream, unsigned int timeStamp)
		{
			while (true)
			{
				boost::shared_ptr<PartInstance> part;

				Instance* instance;
				Guid::Data id;
				if (replicator->deserializeInstanceRef(bitStream, instance, id))
				{
					if (!instance)
						return;
					part = shared_from_polymorphic_downcast<PartInstance>(instance);
				}
				else if (NetworkSettings::singleton().printPhysicsErrors)
				{
					StandardOut::singleton()->print(
					    MESSAGE_WARNING, "Physics-in of unidentified %s", id.readableString(4).c_str());
				}

				if (part)
				{
					if (!PartInstance::nonNullInWorkspace(part))
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(
							    MESSAGE_INFO, "Physics-in of part not in workspace %s", id.readableString(4).c_str());
						part.reset();
					}
					else if (!part->getPrimitive()->getAssembly())
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(MESSAGE_INFO, "Physics-in of primitive with no assembly %s",
							    id.readableString(4).c_str());
						part.reset();
					}
					else if (part->getPrimitive()->getClump()->getAnchored())
					{
						if (NetworkSettings::singleton().printPhysicsErrors)
							StandardOut::singleton()->print(
							    MESSAGE_INFO, "Physics-in of anchored primitive %s", id.readableString(4).c_str());
						part.reset();
					}
					else
					{
						TimeStamp& stamp = part->assoc.get<TimeStamp>();
						if (stamp.time > timeStamp)
						{
							if (NetworkSettings::singleton().printPhysicsErrors)
								StandardOut::singleton()->print(MESSAGE_INFO, "Physics-in old packet");
							part.reset();
						}
						else
						{
							stamp.time = timeStamp;
						}
					}
				}

				G3D::CoordinateFrame cf;
				IPhysicsSender::readPosition(bitStream, cf.translation);

				Quaternion q(0.0f, 0.0f, 0.0f, 1.0f);
				if (!bitStream.ReadNormQuat(q.w, q.x, q.y, q.z))
					throw std::runtime_error("Failed to read Quaternion");
				q.toRotationMatrix(cf.rotation);

				if (part && !part->getPrimitive()->getClump()->getAnchored())
					part->setPhysics(cf);

				unsigned char numMotors;
				bitStream >> numMotors;
				if (numMotors > 50 && NetworkSettings::singleton().printPhysicsErrors)
					StandardOut::singleton()->print(
					    MESSAGE_WARNING, "Physics-in of %s has %d motors", id.readableString(4).c_str(), numMotors);

				int n = numMotors;
				Assembly* assembly;
				if (part && (assembly = part->getPrimitive()->getAssembly()) && assembly->numMotors() == n)
				{
					for (int i = 0; i < n; i++)
					{
						unsigned char value;
						bitStream >> value;
						assembly->getMotor(i)->setCurrentAngle(Math::rotationFromByte(value));
					}
				}
				else
				{
					for (int i = 0; i < n; i++)
					{
						unsigned char value;
						bitStream >> value;
					}
				}
			}
		}
	}
}
