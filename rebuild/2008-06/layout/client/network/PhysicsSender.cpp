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
#include "v8world/SimJobStage2008.h" // SimJobStage::reportMechanisms 004cbad0 (sendPackets)
#include "v8datamodel/Workspace.h"   // Workspace::getWorld (+0x2e4)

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

#define NATIVE_PRIMITIVE_NATIVE_BODY
#define NATIVE_CLUMP_DECL
#define NATIVE_REPLICATOR_NO_STATS_ITEM
#define NATIVE_REPLICATOR_NO_STATS_ITEM // Network/Replicator2008.h: v8datamodel/Workspace.h brings its own Stats::Item

namespace RBX
{
	namespace Network
	{
		RoundRobinPhysicsSender::RoundRobinPhysicsSender(Replicator* replicator)
		    : replicator(replicator),
		      lastSendTime(G3D::System::time())
		{
		}

		void IPhysicsSender::writePosition(
		    RakNet::BitStream& bitStream, const G3D::Vector3& position, bool fullPrecision)
		{
			// The target's compares are the negated `>` / `<` forms (fcom; test ah,5; jnp / test ah,0x41; je).
			if (!fullPrecision && !(position.x > 1024.0f) && !(position.x < -1024.0f) && !(position.y > 512.0f) &&
			    !(position.y < -512.0f) && !(position.z > 1024.0f) && !(position.z < -1024.0f))
			{
				bitStream << true;
				unsigned short x = (unsigned short)((position.x - -1024.0f) * 16.0f);
				unsigned short y = (unsigned short)((position.y - -512.0f) * 16.0f);
				unsigned short z = (unsigned short)((position.z - -1024.0f) * 16.0f);
				if (x >= 0x8000)
					x = 0xffff;
				if (y >= 0x4000)
					y = 0xffff;
				if (z >= 0x8000)
					z = 0xffff;
				bitStream.WriteBits((const unsigned char*)&x, 15);
				bitStream.WriteBits((const unsigned char*)&y, 14);
				bitStream.WriteBits((const unsigned char*)&z, 15);
			}
			else
			{
				bitStream << false;
				bitStream.WriteVector(position.x, position.y, position.z);
			}
		}

		void RoundRobinPhysicsSender::step() {}

		class RoundRobinPhysicsSender::JobSender
		{
		private:
			const Assembly* firstA;
			const SimJob* firstM;
			RoundRobinPhysicsSender& sender; // +0x8
			RakPeerInterface* peer;          // +0xc
			bool hasOpenPacket;              // +0x10
			int maxStreamSize;               // +0x14  (report: `cmp eax, [esi+0x14]; setl`)
			RakNet::BitStream bitStream;     // +0x18  (BitStream(int) 004a50c0)
			PacketPriority packetPriority;   // +0x12c (MEDIUM_PRIORITY)
		public:
			int packetCount; // +0x130

		private:
			void closePacket(); // 004c9a10
		public:
			JobSender(RoundRobinPhysicsSender& sender, RakPeerInterface* peer); // 004cbd40
			~JobSender();                                                       // 004c9a70
			bool report(SimJob* job);                                           // 004cac30
		};

		RoundRobinPhysicsSender::JobSender::JobSender(RoundRobinPhysicsSender& sender, RakPeerInterface* peer)
		    : firstA(NULL),
		      firstM(NULL),
		      sender(sender),
		      peer(peer),
		      hasOpenPacket(false),
		      maxStreamSize(
		          peer->GetMTUSize(sender.replicator->remotePlayerId) + NetworkSettings::singleton().physicsMtuAdjust),
		      bitStream(maxStreamSize),
		      packetPriority(MEDIUM_PRIORITY),
		      packetCount(0)
		{
		}

		RoundRobinPhysicsSender::JobSender::~JobSender()
		{
			if (hasOpenPacket)
				closePacket();
		}

		void RoundRobinPhysicsSender::JobSender::closePacket()
		{
			if (bitStream.GetNumberOfBytesUsed() > 0)
			{
				sender.replicator->serializeId(bitStream, NULL);
				peer->Send(&bitStream, packetPriority, RELIABLE_SEQUENCED, 0, sender.replicator->remotePlayerId, false);
			}
			hasOpenPacket = false;
		}

		bool RoundRobinPhysicsSender::JobSender::report(SimJob* job)
		{
			if (!hasOpenPacket)
			{
				bitStream.Reset();
				bitStream << (unsigned char)24;
				bitStream << (int)RakNet::GetTime();
				bitStream << (unsigned char)80;
				++packetCount;
				hasOpenPacket = true;
			}
			sender.sendPhysicsData(bitStream, job->getAssemblyConst());
			return bitStream.GetNumberOfBytesUsed() < maxStreamSize;
		}

		int RoundRobinPhysicsSender::sendPackets(int maxPackets)
		{
			JobSender jobSender(*this, replicator->peer);
			if (Workspace* workspace = ServiceProvider::find<Workspace>(replicator))
			{
				SimJobStage& stage = workspace->getWorld()->getSimJobStage();
				SimJob* characterJob = findTargetPlayerCharacterMechanism();
				if (characterJob)
				{
					G3D::RealTime now = G3D::System::time();
					if (now > lastSendTime + 0.1f) // 00826938 holds (double)0.1f
					{
						jobSender.report(characterJob);
						lastSendTime = now;
					}
					else
					{
						characterJob = NULL;
					}
				}
				stage.reportMechanisms(jobSender, tracker, characterJob);
			}
			return jobSender.packetCount;
		}

		void DirectPhysicsReceiver::step(unsigned int) {}

		IPhysicsReceiver* nativeNetworkPhysicsNewDirectReceiver(Replicator* replicator)
		{
			return new DirectPhysicsReceiver(replicator);
		}
	}
}

#define NATIVE_PRIMITIVE_NATIVE_BODY
#define NATIVE_CLUMP_DECL
#define NATIVE_REPLICATOR_NO_STATS_ITEM

namespace RBX
{
	class Primitive;
	// INFERRED: 005e50c0 ?getMechanismFromPrimitive@Mechanism@RBX@@SAPAV12@PBVPrimitive@2@@Z (static; the 2008 Mechanism is the
	SimJob* getMechanismFromPrimitive_005e50c0(const Primitive* primitive);

	namespace Network
	{
		SimJob* RoundRobinPhysicsSender::findTargetPlayerCharacterMechanism()
		{
			Player* player = replicator->findTargetPlayer();
			if (player && player->getCharacter())
			{
				PartInstance* part = player->getCharacter()->getPrimaryPart();
				if (part)
					return getMechanismFromPrimitive_005e50c0(part->getPrimitive());
			}
			return NULL;
		}

		void RoundRobinPhysicsSender::sendPhysicsData(RakNet::BitStream& bitStream, const Assembly* assembly)
		{
			if (!assembly)
				return;

			PartInstance* part = PartInstance::fromPrimitive(assembly->getRootClump()->getRootPrimitive());
			if (!part || replicator->isSerializePending(part))
				return;

			if (!replicator->trySerializeId(bitStream, part))
				return;

			const G3D::CoordinateFrame& cf = part->getCoordinateFrame();

			Player* player = replicator->findTargetPlayer();
			IPhysicsSender::writePosition(bitStream, cf.translation,
			    player && player->getCharacter() && player->getCharacter()->isAncestorOf(part));

			Quaternion q(cf.rotation);
			q.normalize();
			bitStream.WriteNormQuat(q.w, q.x, q.y, q.z);

			Assembly* a = const_cast<Assembly*>(assembly);
			int motors = a->numMotors();
			bitStream << (unsigned char)motors;
			for (int i = 0; i < motors; i++)
			{
				float angle = 0.0f;
				if (MotorJoint* motor = a->getMotor(i))
					angle = motor->getCurrentAngle();
				unsigned char value = Math::rotationToByte(angle);
				bitStream << value;
			}
		}
	}
}

namespace RBX
{
	std::size_t hash_value(const boost::shared_ptr<PartInstance>& part)
	{
		return boost::hash<PartInstance*>()(part.get());
	}

	namespace Network
	{
		PhysicsSender::PhysicsSender(Replicator* replicator) : replicator(replicator), stepCount(0) {}

		PhysicsSender::~PhysicsSender() {}

		void PhysicsSender::addPhysicsInstance(boost::shared_ptr<Instance> instance)
		{
			boost::shared_ptr<PartInstance> part = boost::shared_dynamic_cast<PartInstance>(instance);

			PartItems::nth_index<0>::type& index = items.get<0>();
			PartItems::nth_index<0>::type::iterator it = index.find(part);
			if (it == index.end())
				index.insert(PartItem(part));
		}

		inline InterpolatingPhysicsReceiver::InterpolatingPhysicsReceiver(Replicator* replicator)
		    : replicator(replicator)
		{
		}
	}
}

template class boost::multi_index::multi_index_container<RBX::Network::PhysicsSender::PartItem,
    RBX::Network::PhysicsSender::PartItems::index_specifier_type_list>;

template bool RBX::Network::PhysicsSender::PartItems::nth_index<0>::type::modify_(
    RBX::Network::PhysicsSender::PartItems::nth_index<0>::type::node_type* x);

template class boost::multi_index::detail::auto_space<
    boost::multi_index::detail::copy_map_entry<boost::multi_index::detail::hashed_index_node<
        boost::multi_index::detail::ordered_index_node<boost::multi_index::detail::ordered_index_node<
            boost::multi_index::detail::index_node_base<RBX::Network::PhysicsSender::PartItem> > > > >,
    std::allocator<RBX::Network::PhysicsSender::PartItem> >;
template class boost::multi_index::detail::auto_space<boost::multi_index::detail::hashed_index_node_impl,
    std::allocator<RBX::Network::InterpolatingPhysicsReceiver::PartItem> >;
template class boost::multi_index::detail::auto_space<unsigned int,
    std::allocator<RBX::Network::PhysicsSender::PartItem> >;
template class boost::multi_index::detail::bidir_node_iterator<
    boost::multi_index::detail::ordered_index_node<boost::multi_index::detail::ordered_index_node<
        boost::multi_index::detail::index_node_base<RBX::Network::PhysicsSender::PartItem> > >,
    boost::mpl::na>;
template class std::pair<
    boost::multi_index::detail::copy_map_entry<boost::multi_index::detail::hashed_index_node<
        boost::multi_index::detail::ordered_index_node<boost::multi_index::detail::ordered_index_node<
            boost::multi_index::detail::index_node_base<RBX::Network::PhysicsSender::PartItem> > > > >*,
    boost::multi_index::detail::copy_map_entry<boost::multi_index::detail::hashed_index_node<
        boost::multi_index::detail::ordered_index_node<boost::multi_index::detail::ordered_index_node<
            boost::multi_index::detail::index_node_base<RBX::Network::PhysicsSender::PartItem> > > > >*>;

template class boost::multi_index::detail::bucket_array<
    std::allocator<RBX::Network::InterpolatingPhysicsReceiver::PartItem> >;
template class boost::shared_ptr<RBX::PhysicsService>;
template class std::_Vector_val<float, std::allocator<float> >;
template class std::allocator<RBX::Network::PhysicsSender::PartItem>;
template class std::vector<float, std::allocator<float> >;
