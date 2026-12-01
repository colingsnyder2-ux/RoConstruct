// 2008-06 native RBX::Network::RoundRobinPhysicsSender::sendPhysicsData 004caaf0 (inactive), declared in
// Network/PhysicsReplication.h. The body belongs to the RoundRobinPhysicsSender unit (NetworkPhysics.cpp); it has its
// own file because it needs the native Clump / Joint headers (NATIVE_CLUMP_DECL, part-embedded native-body Primitive),
// so NetworkPhysics.cpp's flags and includes stay unchanged. Flags follow the sender units (/fp:fast).
//
// Both former blockers are resolved: core v8tree/Instance.h declares Instance::isAncestorOf 004c9c50
// (?isAncestorOf@Instance@RBX@@QBE_NPBV12@@Z, thiscall, ret 4) and Network/Replicator2008.h has
// `friend class RoundRobinPhysicsSender;` for findTargetPlayer (slot 17, `call [edx+0x44]`). The registry row is still
// the placeholder func_004caaf0 (no candidate name).
#define NATIVE_PRIMITIVE_NATIVE_BODY
#define NATIVE_CLUMP_DECL
#define NATIVE_REPLICATOR_NO_STATS_ITEM
#include "Network/PhysicsReplication.h"
#include "Network/Replicator2008.h"
#include "Network/Player.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "v8world/AssemblyLayout.h"
#include "v8world/Joints2008.h"
#include "util/Quaternion.h"
#include "util/Math.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include <BitStream.h>

namespace RBX
{
	namespace Network
	{
		// 004caaf0 (registry placeholder func_004caaf0; thiscall, ret 8; INFERRED name after the donor
		// Replicator::sendPhysicsData(BitStream&, const Assembly&)). Evidence: NULL assembly returns; root clump
		// (+0x24) -> root primitive (+0x1c) -> PartInstance::fromPrimitive 00599f80; isSerializePending 004aeac0 and
		// trySerializeId 004a8cc0 on the replicator (+0x4); getCoordinateFrame 00598cb0; findTargetPlayer slot 17,
		// its character (+0x170) and isAncestorOf 004c9c50 select full precision for writePosition 004ca7b0;
		// Quaternion(const Matrix3&) 005dd570, normalize 004c9d40, WriteNormQuat 004a5dd0 (w, x, y, z); numMotors
		// 005e62d0, operator<<(uchar) 004a6350, per motor Assembly::getMotor 005e6400 -> currentAngle +0x8c (0 when
		// NULL) -> Math::rotationToByte 005ded60.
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

// 004968f0: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../native-classes/NetworkClientServer2008Client.cpp"

template void RBX::Name::callDoDeclare<RBX::Network::sClient>();

// 004aa9a0: explicit instantiation of the class the body at 004aa9a0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "Network/NetworkSettings.h"

template class RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsSendMethod>;
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsSendMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsSendMethod (RBX::NetworkSettings::*)() const, void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsSendMethod), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsSendMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsSendMethod (RBX::NetworkSettings::*)() const, void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsSendMethod const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsSendMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsSendMethod (RBX::NetworkSettings::*)(), void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsSendMethod), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsSendMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsSendMethod (RBX::NetworkSettings::*)(), void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsSendMethod const&), RBX::Reflection::PropertyDescriptor::Functionality);

// 004aaae0: explicit instantiation of the class the body at 004aaae0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>;
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsReceiveMethod (RBX::NetworkSettings::*)() const, void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsReceiveMethod), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsReceiveMethod (RBX::NetworkSettings::*)() const, void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsReceiveMethod const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsReceiveMethod (RBX::NetworkSettings::*)(), void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsReceiveMethod), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::NetworkSettings,enum RBX::NetworkSettings::PhysicsReceiveMethod>::EnumPropDescriptor(char const*, char const*, RBX::NetworkSettings::PhysicsReceiveMethod (RBX::NetworkSettings::*)(), void (RBX::NetworkSettings::*)(RBX::NetworkSettings::PhysicsReceiveMethod const&), RBX::Reflection::PropertyDescriptor::Functionality);

// 004992e0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "Network/Players.h"

class XmlElement;

typedef boost::_bi::bind_t<void, void (__cdecl*)(const RBX::Network::AbuseReport::Message&, XmlElement*),
	boost::_bi::list2<boost::arg<1>, boost::_bi::value<XmlElement*> > > AbuseVisitFn;

typedef std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> > AbuseMsgList;

template AbuseVisitFn std::for_each<AbuseMsgList::_Iterator<1>, AbuseVisitFn>(
	AbuseMsgList::_Iterator<1> first,
	AbuseMsgList::_Iterator<1> last,
	AbuseVisitFn f);

// std::list<RBX::Network::AbuseReport::Message> members emitted by the RBX::Network::Players unit (00496eb0..00498270):
//   00496eb0 ?_Buynode@...@IAEPAU_Node@...@XZ        (26 B, head node: new(0x44))
//   00496f50 ?_Incsize@...@IAEXI@Z                    (154 B, length_error when size > max_size 0x4444444)
//   004977c0 ?_Buynode@...@PAU342@0ABUMessage@...@Z  (144 B, new(0x44) + Message copy ctor 00496110)
//   00498270 ?clear@...@QAEXXZ                       (131 B, destroys the strings at node+8+0x20 and node+8+4)
// Identity: registry decorated names (identity-closure). Layout from the binary: node 0x44 = 8 + sizeof(Message),
// so sizeof(Message) = 0x3c (max_size 0xffffffff / 0x3c = 0x4444444): int +0x00, std::string +0x04, std::string
// +0x20 (clear destroys +0x20 then +0x04). writeMessage 00497620 writes the +0x20 string as attribute "guid".
// BLOCKED: Network/Players.h declares AbuseReport::Message as { int userID; std::string text; } (0x20 bytes).
// Measured with a scratch Players.h that adds `std::string guid; // +0x20` after text: all four bodies EXACT, plus
// Message copy ctor 00496110, ~Message 00495ee0, ehhandlers 007c6a9c / 007c6cf0 / 007c6d01 / 007de842 / 007ce811.
// Enable (drop the guard) once the Players.h owner lands that field.
#ifdef NATIVE_ABUSEREPORT_MESSAGE_GUID_DECLARED

template std::_List_nod<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Node *
	std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Buynode(); // 00496eb0
template void std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Incsize(std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::size_type); // 00496f50
template std::_List_nod<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Node *
	std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Buynode(
		std::_List_nod<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Node *,
		std::_List_nod<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Node *,
		const RBX::Network::AbuseReport::Message &); // 004977c0
template void std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::clear(); // 00498270
#endif
