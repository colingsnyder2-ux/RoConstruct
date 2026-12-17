// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source /fp:fast /DREPLICATOR_HEADER_DECLARES_SEND_BY_POINTER /D__RBXGS_LAST__
#undef _RELEASEASSERT // 004b6d10 builds its ConstProperty without RBXASSERT(isMemberOf) (as NetworkReplicator2008StatsItem.cpp)
// 2008-06 native RBX::Network::Replicator item/sender rows (inactive): Replicator::ItemSender::~ItemSender 004aba60,
// Replicator::MarkerItem::write 004ae9a0, Replicator::remoteDeleteOnDisconnect 004ab960, ChangePropertyItem::write
// 004b6d10 (near miss), getPlayer 004ae860, closeConnection 004aafd0, requestCharacter 004b49e0 and the +0x2c38 map
// members (implicit ReplicationData destructor 004ab8c0). Shapes after the donor
// tools/rbxgs Client/Network/Replicator.cpp; declarations in native-headers/Network/Replicator2008.h.
#include "Network/Replicator2008.h"
#include "Network/NetworkSettings.h"
#include "Network/Players.h"
#include "util/standardout.h"
#include "RakPeerInterface.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "v8datamodel/ModelInstance.h"
#include "BitStream.h"
#include "Network/Player.h"
#include <typeinfo>
#include "v8datamodel/PartInstance.h" // PartInstance::prop_Size (deserializeValue 004b6ab0)
#include "util/scopedassign.h"
#include "v8datamodel/Camera.h" // wantReplicate 004aaf90
#include <stdexcept>
#include <boost/bind.hpp> // disconnectReplicationData 004afd00 (visitChildren instance 004ae690)
#include "Network/ReplicatorMarker.h"
#include "security/SecurityContext.h"


namespace RBX
{
	namespace Network
	{
		// INFERRED: Marker::event_Returned is a public static of Marker in the donor header; the native
		// ReplicatorMarker.h keeps it unit-local, so the signal is redeclared here (same descriptor, "Received").
		static Reflection::SignalDesc<Marker, void(void)> event_Returned("Received");

		void Replicator::readMarker(RakNet::BitStream& inBitstream)
		{
			long markerId;
			inBitstream >> markerId;

			if (NetworkSettings::singleton().printInstances)
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Received marker %d from %s", (int)markerId, remotePlayerId.ToString());
			}

			event_Returned.fire(incomingMarkers.front().get());
			incomingMarkers.pop();
		}
	}
}

#include "AppUnit4AC/PeerHeartbeat.h"

// 004aaf50: donor Replicator.cpp checkDisconnect (pushed by Peer::onEvent 004add50 for for_eachChild): removes
// replicators whose +0x2d4d disconnected flag is set (setParent 0055a8f0).
void checkDisconnect(RBX::Instance* instance)
{
	RBX::Network::Replicator* repl = dynamic_cast<RBX::Network::Replicator*>(instance);

	if (repl && repl->disconnected)
	{
		repl->setParent(NULL);
	}
}

namespace RBX { namespace Network {
bool Replicator::canSendItems() { return receivedGlobals; }
Player* Replicator::findTargetPlayer() { return players ? players->getLocalPlayer() : 0; }
} }

// RBX::Network::Peer::~Peer() 004ac830 (rakPeer->DetachPlugin(this); __ehhandler 007c8420) is exact in
// NetworkClientServer2008Peer.cpp. The duplicate was removed so the body is kept only once; this unit previously
// failed to compile (no flags line: ReliabilityLayer.h could not find DS_LinkedList.h).

// RBX::Network::Peer::Peer() 004b4640 (and its __ehhandler 007c888e) is exact in NetworkClientServer2008Peer.cpp,
// with the same body this unit held (profilePacketsThread(new CodeProfiler("Packets Thread")), rakPeer.reset(new
// ProfiledRakPeer(...)), rakPeer->AttachPlugin(this)). The duplicate was removed so the body is kept only once;
// this unit previously failed to compile (no flags line: ReliabilityLayer.h could not find DS_LinkedList.h).

#include "Network/Peer2008.h"
#include <G3D/System.h>

namespace RBX
{
	namespace Network
	{
		// 004add50
		void Peer::onEvent(const RunService* source, Heartbeat event)
		{
			double tick = G3D::System::getTick() + event.step / 5.0;

			do
			{
				Packet* receivedPacket = rakPeer->Receive();
				if (receivedPacket)
					rakPeer->DeallocatePacket(receivedPacket);
				else
					break;
			}
			while (G3D::System::getTick() < tick);

			for_eachChild(&checkDisconnect);
		}
	}
}

// 2008-06 native RBX::Network::Replicator::readItems 004b8970 (inactive; INFERRED name). Shape from the mined analog of the
// donor Replicator receive loop: impersonate the Replicator identity (6), then read a 2-bit item type (an out-of-range value
// 0 or >3 reads a full 32-bit type), dispatch (1 readInstanceDelete, 2 readInstanceNew, 3 readChangedProperty, 4 readMarker,
// 0 ends the loop) and remember the last type in counter0 (+0x2d5c).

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

#include "util/GuidItem.h"

namespace RBX { class Instance; }

void RBX::GuidItem<RBX::Instance>::sub_004b3dd0(const RBX::Guid::Data& data)
{
    this->~GuidItem();
    guid.assign(data);
    registerGuid();
    onGuidChanged();
}

//   * callers: RoundRobinPhysicsSender::sendPhysicsData 004caaf0 (this = [sender+0x4] = Replicator*) and the
//     PhysicsSender row 004ca980 (this = [sender+0x3c]); both pass one PartInstance* on the stack.

namespace RBX
{
	namespace Network
	{
		// 004aeac0
		bool Replicator::isSerializePending(const Instance* instance) const
		{
			return pendingNewInstances.find(instance) != pendingNewInstances.end();
		}
	}
}

#include "v8datamodel/Selection.h"
#include "util/Debug.h"

namespace RBX {
// 00568180
Selection::Selection() : selection(std::vector<boost::shared_ptr<Instance> >()) { setName("Selection"); }
// 00566f00
// create<Selection> 00409620 is instantiated by its owner unit, AppUnit400_2008Creators.cpp.
}

// 004ac330: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "v8datamodel/JointInstance.h"

// INFERRED: sWeld is declared in v8datamodel/JointInstance.h and defined nowhere in the native tree; its value is read from the image.
namespace RBX { const char sWeld[] = "Weld"; }
template void RBX::Name::callDoDeclare<RBX::sWeld>();

// 2008-06 native RBX::Network::Peer::onServiceProvider 004b5700 and Peer::updateNetworkSimulator 004ae950 (inactive). The Peer unit (NetworkClientServer2008Peer.cpp)
// holds the constructor/destructor; this body is kept in its own unit. Declaration in native-headers/Network/Peer2008.h.
// Statement order follows the server-verified mined analog src/2008-06/004b5700.cpp; callees read from the target:
// ServiceProvider::find<StatsService>() 00457b60, Instance::findFirstChildByName 00557950, shared_from_polymorphic_downcast
// 004c7530 (the caller converts to enable_shared_from_this<Instance> +0xe4 with a NULL test), Instance::setParent 0055a8f0,
// ServiceProvider::find<RunService>() 00452c80, Notifier<RunService, Heartbeat>::removeListener 005e5a80 / addListener
// 004218a0 (identical-code folded), Creatable<Instance>::create<Stats::Item> 004b4e50, "Network" 00824384,
// Stats::Item::createBoundChildItem(const Profiler&) 005ca240 with profilePacketsThread (+0x13c).
#include "stats/Stats.h"
#include "v8tree/Service.h"

namespace RBX
{
	namespace Network
	{
		// 004b5700
		void Peer::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			if (oldProvider)
			{
				if (Stats::StatsService* stats = oldProvider->find<Stats::StatsService>())
				{
					boost::shared_ptr<Instance> network = shared_from_polymorphic_downcast<Instance>(stats->findFirstChildByName("Network"));
					if (network)
						network->setParent(NULL);
				}
			}

			Listener<RunService, Heartbeat>* listener = this;
			if (oldProvider)
			{
				if (RunService* runService = oldProvider->find<RunService>())
					runService->Notifier<RunService, Heartbeat>::removeListener(listener);
			}

			Listener<RunService, Heartbeat>* newListener = this;
			if (newProvider)
			{
				if (RunService* runService = newProvider->find<RunService>())
					runService->Notifier<RunService, Heartbeat>::addListener(newListener);

				if (Stats::StatsService* stats = newProvider->find<Stats::StatsService>())
				{
					boost::shared_ptr<Stats::Item> item = Creatable<Instance>::create<Stats::Item>();
					item->setName("Network");
					item->setParent(stats);
					item->createBoundChildItem(*profilePacketsThread);
				}
			}
		}
	}
}

namespace RBX
{
	namespace Network
	{
		// 004ae950 (donor Replicator.cpp Peer::updateNetworkSimulator; NetworkSettings::singleton 0049e890, rakPeer
		// slot 0x100 ApplyNetworkSimulator(double, unsigned short, unsigned short))
		void Peer::updateNetworkSimulator()
		{
			rakPeer->ApplyNetworkSimulator(
				NetworkSettings::singleton().maxSendBPS,
				NetworkSettings::singleton().minExtraPing,
				NetworkSettings::singleton().extraPingVariance
			);
		}
	}
}

namespace RBX
{
	template const Name& Name::declare<sSnap>();
	template const Name& Name::declare<sWeld>();
	template const Name& Name::declare<sGlue>();
	template const Name& Name::declare<sRotate>();
	template const Name& Name::declare<sRotateP>();
	template const Name& Name::declare<sRotateV>();
	template const Name& Name::declare<sMotor>();
}

#include <stdlib.h>

// INFERRED: no native headers were provided, so the types below are minimal local stand-ins.
// The shared_ptr is modelled as a plain {px, pn} pair.
struct SharedPtrStats {
    void* px;
    void* pn;
};

// INFERRED: Creatable<Instance>::Deleter is passed by value as one 4-byte stack argument, initialised to 0.
struct CreatableDeleter {
    int flag;
};

// RBX::Stats::StatsService::StatsService() at 0x00458520 (thiscall)
extern "C" void __fastcall fn_00458520(void* self, int unusedEdx);

// boost::shared_ptr<...>::shared_ptr<..., Creatable<Instance>::Deleter>(T*, Deleter) at 0x00456f10
// (thiscall, callee pops the 8 bytes of stack args)
extern "C" void __fastcall fn_00456f10(SharedPtrStats* self, int unusedEdx, void* p, CreatableDeleter d);

// INFERRED: the target is unnamed, so it uses the fn_ convention. It returns the shared_ptr
// through a hidden return pointer, which matches the disassembly (esi = arg, eax = esi).
extern "C" SharedPtrStats fn_00458590()
{
    SharedPtrStats result;
    CreatableDeleter deleter;
    deleter.flag = 0;

    void* mem = malloc(0x130);
    void* obj = 0;
    if (mem) {
        fn_00458520(mem, 0);
        obj = mem;
    }
    fn_00456f10(&result, 0, obj, deleter);
    return result;
}
// Absorbs Replicator_4.cpp (twin unit, removed).
