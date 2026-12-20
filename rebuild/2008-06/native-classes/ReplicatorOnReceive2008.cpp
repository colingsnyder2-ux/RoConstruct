// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mark-outofline /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 native RBX::Network::Replicator::OnReceive 004b8c20 (inactive). Replaces the mined analog src/2008-06/004b8c20.cpp
// (stand-in classes) so the pending marker item is the real Replicator::MarkerItem. Shape after the donor tools/rbxgs
// Client/Network/Replicator.cpp OnReceive. Branches (jump table 004b90f8/004b90d4, ids 0x0d..0x4f): 0x18 ID_TIMESTAMP 004abc00,
// 0x0d/0x10 connection accepted/new incoming -> send dictionaries (ID 0x4d), 0x4d ID_DICTIONARIES receive, 0x13 lost, 0x12
// disconnect notification, 0x4e ID_DATA 004b8b60, 0x4f ID_REQUEST_MARKER, 0x4b ID_SET_GLOBALS.
// Uses Network/Replicator2008.h (OnReceive_ID_TIMESTAMP 004abc00, receiveData 004b8b60, DescriptorDictionary::send /
// ::Receiver::receive) and reflection/signal.h (arity-3 fire), folded in from _scratch_onrecv (lane dr, 2026-12-13).
#include "Network/Replicator2008.h"
#include "Network/Players.h"
#include "util/standardout.h"
#include "util/Guid.h"
#include "util/Profiling.h"
#include "RakPeerInterface.h"
#include "MessageIdentifiers.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "BitStream.h"
#include <stdexcept>

namespace RBX
{
	namespace Network
	{
		enum
		{
			ID_SET_GLOBALS = 0x4b,
			ID_DATA = 0x4e,
			ID_DICTIONARIES = 0x4d,
			ID_REQUEST_MARKER = 0x4f
		};

		PluginReceiveResult Replicator::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			if (packet->systemAddress == remotePlayerId)
			{
				Profiling::Mark mark(*profileReplication, false);

				try
				{
					switch (packet->data[0])
					{
					case ID_TIMESTAMP:
						return OnReceive_ID_TIMESTAMP(packet);
					case ID_CONNECTION_REQUEST_ACCEPTED:
					case ID_NEW_INCOMING_CONNECTION:
						{
							RakNet::BitStream bitStream;
							bitStream << (unsigned char)ID_DICTIONARIES;
							classNames.send(bitStream);
							propNames.send(bitStream);
							peer->Send(&bitStream, MEDIUM_PRIORITY, RELIABLE_ORDERED, 0, remotePlayerId, false);
						}
						break;
					case ID_DICTIONARIES:
						{
							RakNet::BitStream bitStream(packet->data, packet->length, false);
							bitStream.IgnoreBits(8);
							classNames.receiver.receive(bitStream);
							propNames.receiver.receive(bitStream);
						}
						return RR_STOP_PROCESSING_AND_DEALLOCATE;
					case ID_CONNECTION_LOST:
						StandardOut::singleton()->print(MESSAGE_WARNING, "Lost connection to %s\n", packet->systemAddress.ToString());
						event_Disconnection.fire(this, packet->systemAddress.ToString(), true);
						disconnected = true;
						break;
					case ID_DISCONNECTION_NOTIFICATION:
						StandardOut::singleton()->print(MESSAGE_INFO, "Disconnect from %s", packet->systemAddress.ToString());
						event_Disconnection.fire(this, packet->systemAddress.ToString(), false);
						disconnected = true;
						break;
					case ID_DATA:
						receiveData(packet);
						return RR_STOP_PROCESSING_AND_DEALLOCATE;
					case ID_REQUEST_MARKER:
						{
							RakNet::BitStream inBitstream(packet->data, packet->length, false);
							inBitstream.IgnoreBits(8);
							int id;
							inBitstream >> id;
							pendingItems.push_back(boost::shared_ptr<Item>(new MarkerItem(*this, id)));
						}
						return RR_STOP_PROCESSING_AND_DEALLOCATE;
					case ID_SET_GLOBALS:
						{
							RakNet::BitStream inBitstream(packet->data, packet->length, false);
							inBitstream.IgnoreBits(8);
							std::string scope;
							inBitstream >> scope;
							if (Name::lookup(scope) == Guid::getLocalScope())
								throw std::exception("Remote peer is running in the same process");
							std::vector<Instance*>::iterator end = replicationContainers.end();
							for (std::vector<Instance*>::iterator iter = replicationContainers.begin(); iter != end; ++iter)
							{
								Guid::Data id;
								deserializeId(inBitstream, id);
								(*iter)->sub_004b3dd0(id); // INFERRED: Instance::setGuid, placeholder name from GuidItem.h
								resolvePendingBindings(*iter, id);
							}
							readProperties(inBitstream, replicationContainers[0]);
						}
						receivedGlobals = true;
						return RR_STOP_PROCESSING_AND_DEALLOCATE;
					}
				}
				catch (std::exception& e)
				{
					disconnected = true;
					const char* what = e.what();
					StandardOut::singleton()->print(MESSAGE_ERROR, "Replicator::OnReceive packet %d: %s", packet->data[0], what ? what : "empty error string");
					return RR_STOP_PROCESSING_AND_DEALLOCATE;
				}
			}
			return RR_CONTINUE_PROCESSING;
		}
	}
}
