// 00496eb0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "Network/Players.h"

template std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Nodeptr
std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Buynode();

// 00496f50: real name from the identity registry; body byte-proved against the native headers (named lane)

template void std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Incsize(std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::size_type);

// 004992e0: real name from the identity registry; body byte-proved against the native headers (named lane)

class XmlElement;

typedef boost::_bi::bind_t<void, void (__cdecl*)(const RBX::Network::AbuseReport::Message&, XmlElement*),
	boost::_bi::list2<boost::arg<1>, boost::_bi::value<XmlElement*> > > AbuseVisitFn;

typedef std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> > AbuseMsgList;

template AbuseVisitFn std::for_each<AbuseMsgList::_Iterator<1>, AbuseVisitFn>(
	AbuseMsgList::_Iterator<1> first,
	AbuseMsgList::_Iterator<1> last,
	AbuseVisitFn f);

// 2008-06 native RefPropDescriptor<Class, ReturnType>::setRefValue instances (inactive). reflection/reflection.h declares
// the member (and setValue) without a body; the original casts a non-null DescribedBase* to ReturnType* through
// boost::polymorphic_cast and stores it through the getset vtable (slot +0xc).
//   Humanoid/PartInstance 0049ab10, Camera/Instance 00491720, JointInstance/PartInstance 005a3d00,
//   ModelInstance/PartInstance 005e35f0, Instance/Instance 005cd810, Mouse/PartInstance 0060b9c0
// Batch 49 correction from the RTTI of the vtables that hold each address in slot 13 (setRefValue):
//   0049ab10 vtable 0082288c = RefPropDescriptor<Network::Players, Network::Player>; 00491720 vtable 00821b50 =
//   RefPropDescriptor<Network::Player, ModelInstance>; 005a3d00 vtable 00833ae0 = RefPropDescriptor<Workspace, Camera>;
//   0060b9c0 vtable 00842fbc = RefPropDescriptor<VelocityMotor, Hole>. The first four labels above are therefore not
//   the instances at those addresses. Each body calls an out-of-line polymorphic_cast<T*> (00492a90 for Player,
//   004914f0 for ModelInstance).
#include "util/NativeContentProvider.h"   // first: renames the donor util/ContentProvider.h class (PlayerCharacter.cpp pattern)
#include <boost/cast.hpp>
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Mouse.h"
#include "humanoid/Humanoid.h"
#include "Network/Player.h"

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setValue(DescribedBase* object, ReturnType* value) const
		{
			getset->setValue(object, value);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setRefValue(DescribedBase* object, DescribedBase* value) const
		{
			ReturnType* typed = value ? boost::polymorphic_cast<ReturnType*>(value) : NULL;
			setValue(object, typed);
		}

		template void RefPropDescriptor<Humanoid, PartInstance>::setRefValue(DescribedBase*, DescribedBase*) const;
		template void RefPropDescriptor<Camera, Instance>::setRefValue(DescribedBase*, DescribedBase*) const;
		template void RefPropDescriptor<JointInstance, PartInstance>::setRefValue(DescribedBase*, DescribedBase*) const;
		template void RefPropDescriptor<ModelInstance, PartInstance>::setRefValue(DescribedBase*, DescribedBase*) const;
		template void RefPropDescriptor<Instance, Instance>::setRefValue(DescribedBase*, DescribedBase*) const;
		template void RefPropDescriptor<Mouse, PartInstance>::setRefValue(DescribedBase*, DescribedBase*) const;
		// 0049ab10: vtable 0082288c slot 13 (RTTI RefPropDescriptor<Network::Players, Network::Player>, Players::propLocalPlayer
		// 00970388); polymorphic_cast<Player*> 00492a90 (__RTDynamicCast to .?AVPlayer@Network@RBX@@ 00937460).
		template void RefPropDescriptor<Network::Players, Network::Player>::setRefValue(DescribedBase*, DescribedBase*) const;
		// 00491720: vtable 00821b50 slot 13 (RTTI RefPropDescriptor<Network::Player, ModelInstance>, Player prop_Character
		// 0096fe70); polymorphic_cast<ModelInstance*> 004914f0.
		template void RefPropDescriptor<Network::Player, ModelInstance>::setRefValue(DescribedBase*, DescribedBase*) const;
	}
}

// 00496c20: translated from its byte-exact mined analog against the 2007 rbxgs donor headers (donor_translate.py); byte-proved standalone
#include <string>
#include <boost/shared_ptr.hpp>

typedef boost::shared_ptr<void> Shared;

namespace RBX {
    void __cdecl makeGuidString(std::string& s);
}

struct S {
    std::string first;
    std::string second;
    Shared owner;
    Shared empty;
    S(const char* text, Shared value);
};

S::S(const char* text, Shared value)
    : first(), second(text), owner(value), empty()
{
    RBX::makeGuidString(first);
}

// 2008-06 native RBX::Network::Replicator::readItems 004b8970 (inactive; INFERRED name). Shape from the mined analog of the
// donor Replicator receive loop: impersonate the Replicator identity (6), then read a 2-bit item type (an out-of-range value
// 0 or >3 reads a full 32-bit type), dispatch (1 readInstanceDelete, 2 readInstanceNew, 3 readChangedProperty, 4 readMarker,
// 0 ends the loop) and remember the last type in counter0 (+0x2d5c).
#include "Network/Replicator2008.h"
#include "security/SecurityContext.h"
#include "BitStream.h"

namespace RBX
{
	namespace Network
	{
		void Replicator::readItems(RakNet::BitStream& stream)
		{
			Security::Impersonator impersonate(Security::Replicator);

			bool done = false;
			do
			{
				int value = 0;
				stream.ReadBits((unsigned char*)&value, 2, true);
				if (value < 1 || value > 3)
					stream.ReadBits((unsigned char*)&value, 32, true);

				switch (value)
				{
				case 1: readInstanceDelete(stream); break;
				case 2: readInstanceNew(stream); break;
				case 3: readChangedProperty(stream); break;
				case 4: readMarker(stream); break;
				case 0: done = true; break;
				}
				counter0 = value;
			} while (!done);
		}
	}
}

// 2008-06 native RBX::Network::Replicator constructor 004b9bd0 and destructor 004b96b0 (inactive). Declarations and member
// layout in native-headers/Network/Replicator2008.h. Constructor statement order after the server-verified mined analog
// src/2008-06/004b9bd0.cpp. Destructor after the server-verified mined analog src/2008-06/004b96b0.cpp:
// the only user statement is peer->DetachPlugin(this) (RakPeerInterface slot 59, +0xec, PluginInterface subobject
// +0x2b74) behind a NULL test; the members are then destroyed in reverse declaration order (+0x2d48 .. +0x2b80).
#include "Network/ReplicatorMarker.h"
#include "util/Profiling.h"
#include "RakPeerInterface.h"
#include "Network/NetworkSettings.h"
#include "Network/PhysicsSenders2008.h"
#include <G3D/System.h>
#include "reflection/signal.h"

namespace RBX
{
	namespace Network
	{
		// Dynamic initializer 007f2170 (registry placeholder func_007f2170; atexit 007fc320): SignalDesc<Replicator,
		// void(std::string, bool)> constructor 004b3e00 (vtable 00824c98, RTTI .?AV?$SignalDesc@VReplicator@...) on
		// 009717d0 with "Disconnection" 008256a8, "peer" 00823258, "lostConnection" 008256b8 (donor Replicator.h
		// event_Disconnection). INFERRED: file-local here because Network/Replicator2008.h (not this lease) does not
		// declare the static member; the descriptor object and its constructor are the same.
		static Reflection::SignalDesc<Replicator, void(std::string, bool)> event_Disconnection("Disconnection", "peer", "lostConnection");

		// 004b9bd0 (ret 0xc): DescribedNonCreatable 004b9ad0, PluginInterface 0049ed30, G3D::System::time 00508410,
		// DescriptorDictionary constructors 004b1570 / 004b1620, CodeProfiler(const char*) 005c43a0 ("Replication" ..
		// "Write"), CountProfiler(const char*) 005c43d0 ("Bits Received" .. "Split Messages Sent"), NetworkSettings
		// physicsSendMethod (+0x134: PhysicsSender 004ccb10 / RoundRobinPhysicsSender 004c99c0) and physicsReceiveMethod
		// (+0x138: inline DirectPhysicsReceiver / InterpolatingPhysicsReceiver 004b5e80), AttachPlugin (slot 58, +0xe8),
		// SystemAddress::ToString 004a98b0 on the argument, Instance::setName 0055af90, profiler parents (+0xc040).
		Replicator::Replicator(SystemAddress remotePlayerId, RakPeerInterface* peer)
			: lastSendTime(G3D::System::time()),
			  players(NULL),
			  sendPhysicsEnabled(false),
			  deserializeProperty(NULL),
			  removingInstance(NULL),
			  profileReplication(new Profiling::CodeProfiler("Replication")),
			  profileDataListening(new Profiling::CodeProfiler("Data Listening")),
			  profileDataIn(new Profiling::CodeProfiler("Data In")),
			  profileDataOut(new Profiling::CodeProfiler("Data Out")),
			  profilePhysicsIn(new Profiling::CodeProfiler("Physics In")),
			  profilePhysicsOut(new Profiling::CodeProfiler("Physics Out")),
			  profileStep(new Profiling::CodeProfiler("Step")),
			  profileWrite(new Profiling::CodeProfiler("Write")),
			  profileBitsReceived(new Profiling::CountProfiler("Bits Received")),
			  profileBitsSent(new Profiling::CountProfiler("Bits Sent")),
			  profileUnsplitMessagesSent(new Profiling::CountProfiler("Unsplit Messages Sent")),
			  profileSplitMessagesSent(new Profiling::CountProfiler("Split Messages Sent")),
			  receivedGlobals(false),
			  disconnected(false),
			  peer(peer),
			  remotePlayerId(remotePlayerId),
			  counter0(0),
			  lastReceivedName(NULL)
		{
			switch (NetworkSettings::singleton().physicsSendMethod)
			{
			case NetworkSettings::ErrorComputation:
				physicsSender.reset(new PhysicsSender(this));
				break;
			case NetworkSettings::RoundRobin:
				physicsSender.reset(new RoundRobinPhysicsSender(this));
				break;
			}

			switch (NetworkSettings::singleton().physicsReceiveMethod)
			{
			case NetworkSettings::Direct:
				physicsReceiver.reset(new DirectPhysicsReceiver(this));
				break;
			case NetworkSettings::Interpolation:
				physicsReceiver.reset(new InterpolatingPhysicsReceiver(this));
				break;
			}

			if (peer)
				peer->AttachPlugin(this);

			Instance::setName(remotePlayerId.ToString(true));

			profileDataListening->parent = profileReplication.get();
			profileDataIn->parent = profileReplication.get();
			profileDataOut->parent = profileReplication.get();
			profilePhysicsIn->parent = profileReplication.get();
			profilePhysicsOut->parent = profileReplication.get();
			profileStep->parent = profilePhysicsOut.get();
			profileWrite->parent = profilePhysicsOut.get();
		}

		// 004b96b0
		Replicator::~Replicator()
		{
			if (peer)
				peer->DetachPlugin(this);
		}
	}
}

// 004b4110 (registry placeholder func_004b4110, ret 8): dynamic_cast<Replicator&> (__RTDynamicCast with the
// DescribedBase 009291fc / Replicator 00938db4 type descriptors, std::bad_cast on failure), then the bound void()
// member through the descriptor's pointer-to-member at +0x38 / +0x3c: BoundFuncDesc<Replicator, void(void), 0>::execute.
template class RBX::Reflection::BoundFuncDesc<RBX::Network::Replicator, void(void), 0>;
