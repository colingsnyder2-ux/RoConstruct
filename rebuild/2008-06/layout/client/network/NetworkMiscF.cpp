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

#include "v8datamodel/JointInstance.h"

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

// 2008-06 native rows of the joint-creator block 004b21c0..004b337f inside the application range 004b0000..004bc000
// (inactive). Verified by tests/record_native_app_unit4b0_2008.py. All headers are read-only here.
//
// The block is one run of compiler-emitted template instances, in the order Lighting, Snap, Weld, Glue, Rotate,
// RotateP, RotateV, Motor. Each class has four bodies:
//   * FactoryProduct<C, D, N>::Creator::create() const (175 B, slot 0 of the Creator vtable): calls
//     Creatable<Instance>::create<C>() and returns it as shared_ptr<Object>;
//   * boost::detail::shared_count(C*, Creatable<Instance>::Deleter) (131 B; counted by creatable-shared-count);
//   * boost::shared_ptr<C>(C*, Creatable<Instance>::Deleter) (171 B, the enable_shared_from_this hook-up);
//   * Creatable<Instance>::create<C>() (120 B: malloc(sizeof(C)), C(), shared_ptr<C>(p, Deleter())).
// Lighting's create<Lighting> 004adb60 and its shared_ptr / shared_count sit below the range (lighting2008).
// sizeof(C) comes from the native v8datamodel/JointInstance.h: malloc 0x154 in create<Weld> 004b2620 and the
// other create<C> rows.
#include "v8datamodel/Lighting2008.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only; this is the definition every Creator vtable slot 0 reaches.
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

template boost::shared_ptr<RBX::Weld> RBX::Creatable<RBX::Instance>::create<RBX::Weld>();
template boost::shared_ptr<RBX::Glue> RBX::Creatable<RBX::Instance>::create<RBX::Glue>();
template boost::shared_ptr<RBX::Rotate> RBX::Creatable<RBX::Instance>::create<RBX::Rotate>();
template boost::shared_ptr<RBX::RotateP> RBX::Creatable<RBX::Instance>::create<RBX::RotateP>();
template boost::shared_ptr<RBX::RotateV> RBX::Creatable<RBX::Instance>::create<RBX::RotateV>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Lighting, RBX::Instance, RBX::sLighting>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Snap, RBX::AutoJoint, RBX::sSnap>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Weld, RBX::AutoJoint, RBX::sWeld>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Glue, RBX::AutoJoint, RBX::sGlue>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Rotate, RBX::AutoJoint, RBX::sRotate>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::RotateP, RBX::AutoJoint, RBX::sRotateP>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::RotateV, RBX::AutoJoint, RBX::sRotateV>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Motor, RBX::AutoJoint, RBX::sMotor>::Creator::create() const;

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<RBX::Glue>;
template class boost::shared_ptr<RBX::Lighting>;
template class boost::shared_ptr<RBX::Motor>;
template class boost::shared_ptr<RBX::Rotate>;
template class boost::shared_ptr<RBX::RotateP>;
template class boost::shared_ptr<RBX::RotateV>;
template class boost::shared_ptr<RBX::Snap>;

// 004ac370: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "tool/ToolsArrow.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sArrowTool>();

#include "Network/Players.h"

namespace RBX { namespace Network {
bool Replicator::canSendItems() { return receivedGlobals; }
Player* Replicator::findTargetPlayer() { return players ? players->getLocalPlayer() : 0; }
} }

// 2008-06 native RBX::Network::Server (inactive); evidence in native-headers/Network/Server2008.h.
// Verified by tests/record_native_network_client_server2008.py. Original bodies: constructor 004a4b30,
// DescribedCreatable<Server> 004a42c0, FactoryProduct<Server> 004a15f0 / ~FactoryProduct 004a1580, destructor
// 004a3540, classDescriptor 0049eba0.
#include "Network/Server2008.h"
#include "Network/ClientProxy2008.h"
#include "Network/API.h"
#include "script/Script.h"
#include "util/standardout.h"
#include "MessageIdentifiers.h"
#include <boost/bind.hpp>

namespace RBX
{
	// Template members the shared headers only declare (same definitions as TimerService.cpp / ClickDetector.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	namespace Network
	{
		char sServer[] = "NetworkServer"; // 00939724 (classDescriptor 0049eba0, constructor setName)

		Server::Server()
			: outgoingPort(0)
		{
			setName(sServer);
			rakPeer->SetMaximumIncomingConnections(64);
			rakPeer->SetIncomingPassword(API::version.c_str(), (int)API::version.size());
		}

#ifdef SERVER_HEADER_DECLARES_START
		// 004a1d80 (registry placeholder func_004a1d80; bound as "Start" by the initializer 007f1c50). Donor Server.cpp
		// start, 2008 shape read from the target: Startup(64, ...) slot 1, "Failed to start network server" 008234fc,
		// GetInternalID(UNASSIGNED_SYSTEM_ADDRESS) slot 40 -> outgoingPort, "Started network server %s" 008234e0 with
		// SystemAddress::ToString(true) 004a98b0, then updateNetworkSimulator 004ae950.
		// BLOCKED: Network/Server2008.h does not declare Server::start.
		void Server::start(int port, int threadSleepTime)
		{
			SocketDescriptor d(port, "");
			if (!rakPeer->Startup(64, threadSleepTime, &d, 1))
				throw std::runtime_error("Failed to start network server");

			SystemAddress address = rakPeer->GetInternalID();
			outgoingPort = address.port;
			StandardOut::singleton()->print(MESSAGE_INFO, "Started network server %s", address.ToString(true));

			updateNetworkSimulator();
		}
#endif

		bool Server::serverIsPresent(const Instance* context, bool testInDatamodel)
		{
			return ServiceProvider::find<Server>(ServiceProvider::findServiceProvider(context)) != NULL;
		}

		Server::~Server()
		{
		}

		// 004a31d0 (name provisional; see Server2008.h)
		void Server::registerScript(boost::shared_ptr<Instance> instance)
		{
			if (Script* script = dynamic_cast<Script*>(instance.get()))
			{
				if (script->getScriptId().isNull())
					names.insert(script->getEmbeddedCode());
				else
					names.insert(script->getScriptId().toString());
			}
		}

		// 004a4100 (donor Server.cpp onServiceProvider; 2008 adds the script-name bookkeeping through registerScript
		// 004a31d0: visitDescendents 004a27e0 and event_descendentAdded.connect 004a3340, group 10)
		void Server::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			if (oldProvider)
			{
				players->setConnection(NULL);

				if (rakPeer->IsActive())
					rakPeer->Shutdown(1000);

				removeAllChildren();

				players.reset();

				connection.disconnect();
			}

			Peer::onServiceProvider(oldProvider, newProvider);

			if (newProvider)
			{
				players = shared_from(newProvider->create<Players>());

				players->setConnection(peerInterface());

				newProvider->visitDescendents(boost::bind(&Server::registerScript, this, _1));
				connection = Instance::event_descendentAdded.connect(const_cast<ServiceProvider*>(newProvider), boost::bind(&Server::registerScript, this, _1), 10);
			}
		}

		// 004a1ed0 (donor Server.cpp ClientProxy constructor: Replicator(address, server->peerInterface() 00609a30)
		// 004b9bd0, then remotePlayer +0x2d68 zeroed and server +0x2d70)
		Server::ClientProxy::ClientProxy(SystemAddress systemAddress, Server* server)
			: Replicator(systemAddress, server->peerInterface()),
			  server(server)
		{
		}

		// 004a18c0 (donor Server.cpp: releases remotePlayer +0x2d6c, then ~Replicator 004b96b0)
		Server::ClientProxy::~ClientProxy()
		{
		}

		// 004a4dc0 (donor Server.cpp OnReceive; strings 00823bcc "New connection from %s\n", "Server::OnReceive packet
		// %d: %s"; create<ClientProxy> 004a21c0, setParent 0055a8f0, sendTop 004a2ac0, fire 0049d2b0 on 00970ebc)
		PluginReceiveResult Server::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			PluginReceiveResult result = PluginInterface::OnReceive(peer, packet);
			if (result != RR_CONTINUE_PROCESSING)
				return result;

			if (packet->data[0] == ID_NEW_INCOMING_CONNECTION)
			{
				try
				{
					StandardOut::singleton()->print(MESSAGE_INFO, "New connection from %s\n", packet->systemAddress.ToString());

					boost::shared_ptr<ClientProxy> proxy = Creatable<Instance>::create<ClientProxy>(packet->systemAddress, this);
					proxy->setParent(this);
					proxy->sendTop();

					event_IncommingConnection.fire(this, packet->systemAddress.ToString(), proxy);
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Server::OnReceive packet %d: %s", packet->data[0], e.what());
				}
			}

			return RR_CONTINUE_PROCESSING;
		}
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::scoped_ptr<RakPeer>;
template class std::_Tree<std::_Tset_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,0> >;
template class std::allocator<std::_Tree_nod<std::_Tset_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,0> >::_Node *>;
template class std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >;
