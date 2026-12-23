// =============================================================================
// ReplicatorOnReceive.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/ReplicatorOnReceive.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
								(*iter)->setGuid(id); // INFERRED: Instance::setGuid, placeholder name from GuidItem.h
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
					StandardOut::singleton()->print(
						MESSAGE_ERROR,
						"Replicator::OnReceive packet %d: %s",
						packet->data[0],
						what ? what : "empty error string");
					return RR_STOP_PROCESSING_AND_DEALLOCATE;
				}
			}
			return RR_CONTINUE_PROCESSING;
		}
	}
}
