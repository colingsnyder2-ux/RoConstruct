// PhysicsReplication.h
// Declares RakNet, __declspec, DirectPhysicsReceiver and related types.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <boost/noncopyable.hpp>
#include <G3D/System.h>
#include <G3D/Vector3.h>
#include "v8world/MechanismTracker.h" // RBX::MechanismTracker (2008 shape; was the global v8world/Mechanism.h stub)

struct NativeNetworkPhysicsLayout;

namespace RakNet
{
	class BitStream;
}

namespace RBX
{
	class Assembly;
	class SimJob;

	namespace Network
	{
		class Replicator;

		class __declspec(novtable) IPhysicsSender : boost::noncopyable
		{
		public:
			virtual ~IPhysicsSender() {}
			virtual void step() = 0;                                              // slot 1
			virtual int sendPackets(int maxPackets) = 0;                          // slot 2
			// 004ca5c0 (cdecl; error string 008268e8 "IPhysicsSender::readPosition failed read"); called by
			// InterpolatingPhysicsReceiver::PartItem::receive 004c8150.
			static void readPosition(RakNet::BitStream& bitStream, G3D::Vector3& position);
			// 004ca7b0 (cdecl, ret 0: the writer twin of readPosition with the same bounds and widths). Analog name.
			// Body in native-classes/NetworkPhysics.cpp.
			static void writePosition(RakNet::BitStream& bitStream, const G3D::Vector3& position, bool fullPrecision);
		};

		class __declspec(novtable) IPhysicsReceiver : boost::noncopyable
		{
		public:
			virtual ~IPhysicsReceiver() {}
			virtual void step(unsigned int time) = 0;                             // slot 1
			virtual void receivePacket(RakNet::BitStream& bitStream, unsigned int timeStamp) = 0; // slot 2
		};

		class DirectPhysicsReceiver : public IPhysicsReceiver
		{
			friend struct ::NativeNetworkPhysicsLayout; // tests/NativeNetworkPhysicsLayout.cpp offset asserts
		private:
			Replicator* replicator;                                               // +0x4

		public:
			DirectPhysicsReceiver(Replicator* replicator)                         // inlined in Replicator 004ba117
				: replicator(replicator)
			{
			}
			/*override*/ virtual void step(unsigned int time);                    // 0070bdf0 (empty)
			/*override*/ virtual void receivePacket(RakNet::BitStream& bitStream, unsigned int timeStamp); // 004c83b0
		};

		class RoundRobinPhysicsSender : public IPhysicsSender
		{
			friend struct ::NativeNetworkPhysicsLayout; // tests/NativeNetworkPhysicsLayout.cpp offset asserts
		public:
			// The 0x134-byte packet writer local to sendPackets 004cd420 (constructor 004cbd40, destructor 004c9a70,
			// close 004c9a10, report 004cac30): the 2008 form of the donor Replicator::JobSender. Defined in
			// native-classes/NetworkPhysics.cpp.
			class JobSender;
		private:
			// 004caaf0 (thiscall (BitStream&, Assembly*), the assembly a SimJob's slot 1 returns; null-checked; reads
			// Assembly +0x24 root clump / Clump +0x1c root primitive, then PartInstance 00599f80). INFERRED name after
			// the donor Replicator::sendPhysicsData(BitStream&, const Assembly&). Body not recovered. Shape (312 B, ret 8):
			//   part = PartInstance::fromPrimitive(root primitive); if (part && !replicator->isSerializePending(part)
			//   004aeac0 && replicator->trySerializeId(bitStream, part) 004a8cc0) { cf = part->getCoordinateFrame()
			//   00598cb0; full = findTargetPlayer() (slot 17) && its character +0x170 && character->isAncestorOf(part)
			//   004c9c50; writePosition(bitStream, cf.translation, full); Quaternion q(cf.rotation) 005dd570;
			//   q.normalize() 004c9d40; bitStream.WriteNormQuat(q.w, q.x, q.y, q.z) 004a5dd0; n = numMotors() 005e62d0;
			//   bitStream << (unsigned char)n 004a6350; per motor getMotor(i) 005e6400 -> currentAngle +0x8c (0.0f
			//   when NULL) -> Math::rotationToByte 005ded60 -> << }.
			// Body: native-classes/RoundRobinSendPhysicsData.cpp (own unit: it needs v8world/AssemblyLayout.h with
			// NATIVE_CLUMP_DECL, v8world/Joints2008.h and IdSerializer::trySerializeId 004a8cc0, now declared). It stays
			// behind ROUNDROBIN_SENDER_HEADERS_DECLARE_ISANCESTOROF until core v8tree/Instance.h declares
			// Instance::isAncestorOf 004c9c50; Network/Replicator2008.h now has `friend class RoundRobinPhysicsSender;`
			// for findTargetPlayer (slot 17). Measured byte-identical with both lines (batch 37 nw01).
			void sendPhysicsData(RakNet::BitStream& bitStream, const Assembly* assembly);
			// 004ca040 (thiscall, no arguments; registry placeholder): Replicator slot 17 findTargetPlayer, the player's
			// character (+0x170), its primary part (slot 0 of the PrimaryPart holder at +0x134), then
			// Mechanism::getMechanismFromPrimitive 005e50c0 of that part's Primitive (+0x228); NULL at any missing step.
			// The donor Replicator::findTargetPlayerCharacterMechanism; analog name. Body not recovered: it needs
			// friend access to the protected Replicator::findTargetPlayer and a declaration of the registry row
			// 005e50c0 ?getMechanismFromPrimitive@Mechanism@RBX@@SAPAV12@PBVPrimitive@2@@Z on the 2008 RBX::Mechanism
			// (v8world/SimJob2008.h, not this lease), whose result this returns as the job (Assembly +0x40).
			SimJob* findTargetPlayerCharacterMechanism();
		private:
			Replicator* replicator;                                               // +0x4
			MechanismTracker tracker;                                             // +0x8
			G3D::RealTime lastSendTime;                                           // +0x10

		public:
			RoundRobinPhysicsSender(Replicator* replicator);                      // 004c99c0
			/*override*/ virtual void step();                                     // 0047d410 (empty)
			/*override*/ virtual int sendPackets(int maxPackets);                 // 004cd420
		public:
			RakNet::BitStream* sub_004cb3c0(RakNet::BitStream* result, RoundRobinPhysicsSender* owner);   // INFERRED: 004cb3c0, placeholder name (identity tier), body byte-proved (Inferred_004cb3c0.cpp)
		};
	}
}
