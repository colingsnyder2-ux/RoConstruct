// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_PRIMITIVE_NATIVE_BODY
#define NATIVE_CLUMP_DECL
#define NATIVE_REPLICATOR_NO_STATS_ITEM
#include "Network/Replicator2008.h"
#include "Network/Player.h"
#include "v8datamodel/PartInstance.h"
#include "v8world/AssemblyLayout.h"
#include "v8world/Joints2008.h"
#include "AppUnit49C_2008/Streaming2008.h"
#define NATIVE_REPLICATOR_NO_STATS_ITEM // Network/Replicator2008.h: v8datamodel/Workspace.h brings its own Stats::Item
#include "Network/NetworkSettings.h"
#include "v8world/SimJobStage2008.h" // SimJobStage::reportMechanisms 004cbad0 (sendPackets)
#include "v8datamodel/Workspace.h"   // Workspace::getWorld (+0x2e4)
#include <RakPeerInterface.h>
#include <GetTime.h>
#include "Network/PhysicsSenders2008.h"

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
