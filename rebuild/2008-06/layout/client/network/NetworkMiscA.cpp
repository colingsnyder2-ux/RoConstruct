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

// 2008-06 native rows of the event and bound-function descriptor instances of the Network::Client unit
// (Network/Client.cpp, 0049ed30..004a156f) inside the application range 004a0000..004a4000 (inactive). Verified by
// tests/record_native_app_unit4a0.py. All headers are read-only here (Client: native-headers/Network/Client2008.h,
// network-client-server owner; descriptors: reflection/signal.h and reflection/reflection.h, core owner).
//
// Original descriptor classes (RTTI of the vtables the constructors store):
//   * SignalDesc<Client, void(std::string, shared_ptr<Instance>)> vtable 008230b0, constructor 004a0020 (static
//     initializer 007f1bd0; three names, ret 0xc);
//   * SignalDesc<Client, void(std::string)> vtable 008230d0, constructor 004a02e0 (007f1c00; two names, ret 8);
//   * BoundFuncDesc<Client, void(std::string, int, int, int), 4> vtable 008230e0, constructor 004a03b0 (007f1b60;
//     defaults for the third and fourth arguments, ret 0x28) with declareSignature 0049ee50 and execute 004a04b0;
//   * BoundFuncDesc<Client, void(int), 1> vtable 008230ec, constructor 004a06b0 (007f1ba0; with a default for the
//     argument, ret 0x18) and execute 004a0780;
//   * the deleting destructor 004a0690 both BoundFuncDesc vtables share (identical-code folded).
// The member functions they bind are not needed here: only the descriptor templates are instantiated.
#include "Network/Client2008.h"
#include <boost/shared_ptr.hpp>
#include <string>
#include <typeinfo>

namespace RBX
{
	namespace Reflection
	{
		// BoundFuncDesc<C, F, 1> constructor with a default reflection/reflection.h declares without a body (same
		// definition as native-classes/AppLeaves2008DHTMLWindow.cpp): 004a06b0 stores Value(int) for the default.
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 1>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 1>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			typename BoundFuncDesc<Class, Function, 1>::Arg1 default1,
			Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(default1)
		{
			declareSignature(arg1Name);
		}

		// BoundFuncDesc<C, F, 4> members reflection/reflection.h declares without a body.
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 4>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 4>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			const char* arg2Name,
			const char* arg3Name,
			typename BoundFuncDesc<Class, Function, 4>::Arg3 default3,
			const char* arg4Name,
			typename BoundFuncDesc<Class, Function, 4>::Arg4 default4,
			Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(),
			  default2(),
			  default3(default3),
			  default4(default4)
		{
			declareSignature(arg1Name, arg2Name, arg3Name, arg4Name);
		}

		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 4>::declareSignature(const char* arg1Name, const char* arg2Name,
			const char* arg3Name, const char* arg4Name)
		{
			signature.resultType = &Type::singleton<typename result_type>();
			signature.addArgument(Name::declare(arg1Name, -1), Type::singleton<typename Arg1>(), default1);
			signature.addArgument(Name::declare(arg2Name, -1), Type::singleton<typename Arg2>(), default2);
			signature.addArgument(Name::declare(arg3Name, -1), Type::singleton<typename Arg3>(), default3);
			signature.addArgument(Name::declare(arg4Name, -1), Type::singleton<typename Arg4>(), default4);
		}

		// 004a04b0: the four arguments are copied from the defaults, overridden from the call arguments, converted
		// right to left and passed straight to the bound member (no separate call<void> member in the original).
		template<typename Class, typename Function>
		void BoundFuncDesc<Class, Function, 4>::execute(DescribedBase* instance, Arguments& arguments) const
		{
			Value arg1 = default1;
			arguments.get(1, arg1);
			Value arg2 = default2;
			arguments.get(2, arg2);
			Value arg3 = default3;
			arguments.get(3, arg3);
			Value arg4 = default4;
			arguments.get(4, arg4);

			Class* o = dynamic_cast<Class*>(instance);
			if (!o)
				throw std::bad_cast();

			(o->*function)(arg1.convert<typename Arg1>(), arg2.convert<typename Arg2>(), arg3.convert<typename Arg3>(),
				arg4.convert<typename Arg4>());
		}
	}
}

typedef RBX::Network::Client NetworkClient;

template RBX::Reflection::SignalDesc<NetworkClient, void(std::string, boost::shared_ptr<RBX::Instance>)>::SignalDesc(
	const char*, const char*, const char*);
template RBX::Reflection::SignalDesc<NetworkClient, void(std::string)>::SignalDesc(const char*, const char*);
template RBX::Reflection::BoundFuncDesc<NetworkClient, void(std::string, int, int, int), 4>::BoundFuncDesc(
	void (NetworkClient::*)(std::string, int, int, int), const char*, const char*, const char*, const char*, int,
	const char*, int, RBX::Reflection::FunctionDescriptor::Security);
template void RBX::Reflection::BoundFuncDesc<NetworkClient, void(std::string, int, int, int), 4>::execute(
	RBX::Reflection::DescribedBase*, RBX::Reflection::FunctionDescriptor::Arguments&) const;
template RBX::Reflection::BoundFuncDesc<NetworkClient, void(int), 1>::BoundFuncDesc(void (NetworkClient::*)(int),
	const char*, const char*, int, RBX::Reflection::FunctionDescriptor::Security);
template void RBX::Reflection::BoundFuncDesc<NetworkClient, void(int), 1>::execute(RBX::Reflection::DescribedBase*,
	RBX::Reflection::FunctionDescriptor::Arguments&) const;

// 007f1b60 (object 00970be8; atexit 007fbb60): the "Connect" descriptor. INFERRED: argument names from the donor Client.cpp
// (strings at 008231f0..00823218); defaults 0 for clientPort and 30 for threadSleepTime, security AnyCaller.
static RBX::Reflection::BoundFuncDesc<NetworkClient, void(std::string, int, int, int), 4> f_connect(&NetworkClient::connect, "Connect",
	"server", "serverPort", "clientPort", 0, "threadSleepTime", 30, RBX::Reflection::FunctionDescriptor::AnyCaller);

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

// 00415150 ?create@Creator@?$FactoryProduct@VChangeHistoryService@RBX@@VInstance@2@$1?sChangeHistoryService@2@3PADA@RBX@@UBE?AV?$sh: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/ChangeHistoryService.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ChangeHistoryService, RBX::Instance, RBX::sChangeHistoryService>::Creator::create() const;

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
#include "Network/Players.h"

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
