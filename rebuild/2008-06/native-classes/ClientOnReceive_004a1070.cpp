// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/onrecv /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source /I{headers}/variants/boost-noinline-shared-destructor
// 2008-06 native RBX::Network::Client::OnReceive 004a1070 (inactive). Shape after the donor tools/rbxgs
// Client/Network/Client.cpp; the original's catch handlers all resume at one label (each catch ends with
// `return RR_CONTINUE_PROCESSING;`). Scratch headers: Client2008.h + event_ConnectionFailed (00970bb4),
// signal.h + out-of-line arity-3 fire (004a0f00, body in LiveASignalFire.cpp).
#include "Network/Client2008.h"
#include "Network/Replicator2008.h"
#include "AppLeaves2008/Exposer2008.h"
#include "util/standardout.h"
#include <MessageIdentifiers.h>
#include <stdexcept>

namespace RBX
{
	namespace Network
	{
		// INFERRED: the ID_INVALID_PASSWORD case keeps &packet->systemAddress in the dead `peer` slot ([ebp+8]) and reloads it
		// once after the print; this helper reproduces that store (004a131a). Exact 1026 bytes.
		static __forceinline const SystemAddress* stash(const SystemAddress* volatile& slot, const SystemAddress* v)
		{
			slot = v;
			return v;
		}

		PluginReceiveResult Client::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			PluginReceiveResult result = PluginInterface::OnReceive(peer, packet);
			if (result != RR_CONTINUE_PROCESSING)
				return result;

			switch (packet->data[0])
			{
			case ID_CONNECTION_REQUEST_ACCEPTED:
				try
				{
					StandardOut::singleton()->print(MESSAGE_INFO, "Connection accepted from %s\n", packet->systemAddress.ToString());
					serverId = packet->systemAddress;

					boost::shared_ptr<Replicator> proxy = Creatable<Instance>::create<Replicator>(packet->systemAddress, rakPeer.get());
					proxy->setParent(this);

					event_ConnectionAccepted.fire(this, packet->systemAddress.ToString(), proxy);
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Client::OnReceive packet %d: %s", packet->data[0], e.what());
					return RR_CONTINUE_PROCESSING;
				}
				break;

			case ID_CONNECTION_ATTEMPT_FAILED:
			case ID_NO_FREE_INCOMING_CONNECTIONS:
			case ID_CONNECTION_BANNED:
				try
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Failed to connect to %s. %s\n", packet->systemAddress.ToString(), Exposer::IDTOString(packet->data[0]));
					event_ConnectionFailed.fire(this, packet->systemAddress.ToString(), packet->data[0], Exposer::IDTOString(packet->data[0]));
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Client::OnReceive packet %d: %s", packet->data[0], e.what());
					return RR_CONTINUE_PROCESSING;
				}
				break;

			case ID_INVALID_PASSWORD:
				try
				{
					const SystemAddress* volatile paddress;
					StandardOut::singleton()->print(MESSAGE_ERROR, "Invalid version from %s", stash(paddress, &packet->systemAddress)->ToString());
					const SystemAddress& address = *paddress;
					event_ConnectionFailed.fire(this, address.ToString(), packet->data[0], Exposer::IDTOString(packet->data[0]));
					event_ConnectionRejected.fire(this, address.ToString());
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Client::OnReceive packet %d: %s", packet->data[0], e.what());
					return RR_CONTINUE_PROCESSING;
				}
				break;

			case ID_DISCONNECTION_NOTIFICATION:
			case ID_CONNECTION_LOST:
				serverId = UNASSIGNED_SYSTEM_ADDRESS;
				break;
			}

			return RR_CONTINUE_PROCESSING;
		}
	}
}
