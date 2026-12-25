// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "NetworkClientServer2008Server.impl.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "Network/NetworkSettings.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Message.h"
#include "Network/ClientProxy2008.h"

struct __declspec(novtable) Thunk_004a1d70
    : RBX::FactoryProduct<class RBX::Network::Server, class RBX::Network::Peer, RBX::Network::sServer>
{
	~Thunk_004a1d70();
};

Thunk_004a1d70::~Thunk_004a1d70() {}

namespace RBX
{
	namespace Network
	{
		void Server::ClientProxy::sendTop()
		{
			RakNet::BitStream bitStream;

			bitStream << (unsigned char)0x4b;
			bitStream << Guid::getLocalScope().toString();

			std::vector<Instance*>::iterator end = replicationContainers.end();
			for (std::vector<Instance*>::iterator iter = replicationContainers.begin(); iter != end; iter++)
				serializeId(bitStream, *iter);

			writeProperties(replicationContainers[0], bitStream);

			peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, remotePlayerId, false);
		}

		PluginReceiveResult Server::ClientProxy::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			const SystemAddress& systemAddress = packet->systemAddress;
			// 004a2c20 calls operator!= (004a9850): packets from another address are only passed on
			if (systemAddress != remotePlayerId)
				return Replicator::OnReceive(peer, packet);

			switch (packet->data[0])
			{
			case 0x4c: // ID_REQUEST_CHARACTER (2008 numbering)
			{
				try
				{
					RakNet::BitStream inBitstream(packet->data, packet->length, false);
					inBitstream.IgnoreBits(8);

					Instance* instance;
					Guid::Data id;
					if (deserializeInstanceRef(inBitstream, instance, id))
					{
						if (NetworkSettings::singleton().printInstances)
						{
							StandardOut::singleton()->print(MESSAGE_INFO, "Received remotePlayer %s from %s", this,
							    id.readableString(4).c_str(), systemAddress.ToString());
						}

						remotePlayer = shared_from_dynamic_cast<Player>(instance);

						if (!remotePlayer)
							throw std::runtime_error("remotePlayer is NULL");

						remotePlayer->loadCharacter(true);
					}
					else
					{
						throw std::runtime_error(G3D::format("Couldn't resolve remotePlayer %s from %s",
						    id.readableString(4).c_str(), systemAddress.ToString()));
					}
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(
					    MESSAGE_ERROR, "Replicator::ClientProxy::OnReceive packet %d: %s", packet->data[0], e.what());
				}
				return RR_STOP_PROCESSING_AND_DEALLOCATE;
			}

			default:
#ifndef __EMSCRIPTEN__
				return Replicator::OnReceive(peer, packet);
#else
				// BROWSER DEVIATION: a malformed packet used to crash the whole server
				// (reportNullBinding's intentional null write). Drop this connection only.
				try
				{
					return Replicator::OnReceive(peer, packet);
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(
					    MESSAGE_ERROR, "Replicator::ClientProxy::OnReceive packet %d: %s", packet->data[0], e.what());
					return RR_STOP_PROCESSING_AND_DEALLOCATE;
				}
#endif
			}
		}
	}
}

// mangling is the same, and external linkage keeps it emitted in the main build, where getClientCount is pending).
bool isReplicator(boost::shared_ptr<RBX::Instance> instance)
{
	return dynamic_cast<RBX::Network::Replicator*>(instance.get()) != NULL;
}

typedef bool (*InstancePredicate)(boost::shared_ptr<RBX::Instance>);
template std::ptrdiff_t std::_Count_if<const boost::shared_ptr<RBX::Instance>*, InstancePredicate>(
    const boost::shared_ptr<RBX::Instance>*, const boost::shared_ptr<RBX::Instance>*, InstancePredicate);

typedef int (RBX::Network::Server::*ServerIntGetter)() const;
template RBX::Reflection::PropDescriptor<RBX::Network::Server, int>::PropDescriptor(
    const char*, const char*, ServerIntGetter, int, RBX::Reflection::PropertyDescriptor::Functionality);

// 007f1cf0: the dynamic initializer of the "Port" descriptor (object 00970f78): PropDescriptor<Server, int>
// constructor 004a3f80 with "Port" 00823c0c, category "Data" 00822490, the getter 004a1560 (Server::getPort, member
// pointer adjustor 0), no setter and flags 5; atexit of its destructor 007fbbb0.
static RBX::Reflection::PropDescriptor<RBX::Network::Server, int> prop_Port(
    "Port", "Data", &RBX::Network::Server::getPort, NULL, RBX::Reflection::PropertyDescriptor::STANDARD);

namespace RBX
{
	namespace Network
	{
		// 004a1880
		void Server::stop(int blockDuration)
		{
			if (rakPeer->IsActive())
				rakPeer->Shutdown(blockDuration, 0);
			removeAllChildren();
		}

		// 004a2250
		int Server::getClientCount()
		{
			if (children)
				return std::count_if(children->begin(), children->end(), isReplicator);
			return 0;
		}
	}
}

// 004a40d0

namespace RBX
{
	namespace Network
	{
		bool __cdecl Server::serverIsPresent(const Instance* context, bool)
		{
			const ServiceProvider* sp = ServiceProvider::findServiceProvider(context);
			return (sp ? sp->find<Selection>() : 0) != 0;
		}

	}
}

// Only getset is instantiated explicitly. GetImpl's vtable, getValue and
// isReadOnly are then instantiated implicitly through getset's `new GetImpl`.
// NEEDS-DECL: template<class Getter> static std::auto_ptr<TypedPropertyDescriptor<std::string>::GetSet> getset(Getter getter, int dummy);

template std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<std::string>::GetSet> RBX::Reflection::PropDescriptor<
    RBX::Instance, std::string>::getset<std::string (RBX::Instance::*)() const>(std::string (RBX::Instance::*)() const,
    int);

template std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<int>::GetSet> RBX::Reflection::
    PropDescriptor<class RBX::Network::Server, int>::getset<int (__thiscall RBX::Network::Server::*)(void) const>(
        int (__thiscall RBX::Network::Server::*)(void) const, int);

namespace RBX
{
	namespace Network
	{
		bool Server::ClientProxy::replicates(const Instance* instance) const
		{
			if (const Script* script = dynamic_cast<const Script*>(instance))
			{
				if (script->getScriptId().isNull())
					return server->names.find(script->getEmbeddedCode()) != server->names.end();
				else
					return server->names.find(script->getScriptId().toString()) != server->names.end();
			}
			if (dynamic_cast<const Message*>(instance))
				return false;
			return true;
		}

		// INFERRED: name from the slot; the body returns remotePlayer's stored pointer.
		Player* Server::ClientProxy::findTargetPlayer()
		{
			return remotePlayer.get();
		}

		// INFERRED: name from the slot; the inherited Replicator::sendPhysicsEnabled flag is set.
		void Server::ClientProxy::onSentMarker(long id)
		{
			sendPhysicsEnabled = true;
		}
	}
}

namespace RBX
{
	namespace Network
	{
		bool Peer::askAddChild(const Instance* instance) const // 0049ee20
		{
			return dynamic_cast<const Replicator*>(instance) != NULL;
		}

		bool Server::askAddChild(const Instance* instance) const // 004a3640
		{
			return dynamic_cast<const ClientProxy*>(instance) != NULL;
		}
	}
}
