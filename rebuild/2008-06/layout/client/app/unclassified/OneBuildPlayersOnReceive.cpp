// =============================================================================
// OneBuildPlayersOnReceive.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/OneBuildPlayersOnReceive.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <RakPeer.h>
#include <PluginInterface.h>
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "Network/Players.h"
#include "v8datamodel/ModelInstance.h"
#include "v8tree/PropertyChanged.h"
#include "security/SecurityContext.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/GameSettings.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "BitStream.h"
#include "util/standardout.h"

namespace RBX
{
	namespace Network
	{
		bool Players::OnReceive(RakPeerInterface* peer, Packet* packet)
		{
			switch (packet->data[0])
			{
				case 0x51: // ID_CHAT_ALL (2008 numbering)
				try
				{
					RakNet::BitStream inBitstream(packet->data, packet->length, false);
					inBitstream.IgnoreBits(8);

					std::string foo;
					inBitstream >> foo;

					Guid::Data id;
					id.scope = &Name::lookup(foo);
					inBitstream >> id.index;

					Instance* player = NULL;
					GuidItem<Instance>::sub_0049ba80(id, player);

					std::string message;
					inBitstream >> message;

					if (!player)
					{
						StandardOut::singleton()->print(MESSAGE_WARNING, "Chat message from unknown Player %s %s",
							packet->systemAddress.ToString(true), message.c_str());
					}
					else if (player->getParent() == this)
					{
						ChatMessage event(message.c_str(), shared_from_polymorphic_downcast<Player>(player));
						addChatMessage(event);

						peer->Send(reinterpret_cast<const char*>(packet->data), packet->length, HIGH_PRIORITY, RELIABLE, 2,
							packet->systemAddress, true);
					}
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Players::OnReceive packet %d: %s", packet->data[0], e.what());
				}
				return false;

				case 0x52: // abuse report (2008 numbering)
				try
				{
					if (abuseReporter)
					{
						RakNet::BitStream inBitstream(packet->data, packet->length, false);
						inBitstream.IgnoreBits(8);

						AbuseReport r;
						inBitstream >> r.submitterID;
						inBitstream >> r.allegedAbuserID;
						inBitstream >> r.comment;

						abuseReporter->add(r, chatHistory);
					}
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Players::OnReceive packet %d: %s", packet->data[0], e.what());
				}
				return false;

				default:
				return true;
			}
		}
	}
}
