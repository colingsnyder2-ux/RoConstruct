// =============================================================================
// PlayersAbuseReport.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/PlayersAbuseReport.cpp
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

#include <RakPeer.h>
#include <PluginInterface.h>
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "Network/Players.h"
#include "Network/Player.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "BitStream.h"
#include "security/SecurityContext.h"
#include <algorithm>
#include <boost/bind.hpp>

namespace RBX
{
	namespace Network
	{
		void AbuseReporter::add(AbuseReport& r, const std::list<ChatMessage>& chatHistory)
		{
			std::for_each(chatHistory.begin(), chatHistory.end(), boost::bind(&AbuseReport::addMessage, boost::ref(r), _1));

			{
				boost::mutex::scoped_lock lock(_data->requestSync);
				_data->queue.push(r);
			}

			requestProcessor->wake();
		}

		void Players::reportAbuse(Player* player, std::string comment)
		{
			if (abuseReporter)
			{
				StandardOut::singleton()->print(
					MESSAGE_INFO,
					"Submitting abuse report from %s",
					player ? player->getName().c_str() : "[[[anonymous]]]");

				AbuseReport r;
				r.submitterID = localPlayer ? localPlayer->getUserID() : 0;
				r.allegedAbuserID = player ? player->getUserID() : 0;
				r.comment = comment;
				abuseReporter->add(r, chatHistory);
			}
			else
			{
				StandardOut::singleton()->print(MESSAGE_INFO, "Sending abuse report to game server via Raknet");

				if (!peer)
					throw std::runtime_error("Can't report abuse: Not in a networked game");

				RakNet::BitStream bitStream;
				bitStream << (unsigned char)0x52; // ID_REPORT_ABUSE (2008 numbering, FilePacketLogger 004aae00)
				bitStream << (localPlayer ? localPlayer->getUserID() : 0);
				bitStream << (player ? player->getUserID() : 0);
				bitStream << comment;

				peer->Send(&bitStream, HIGH_PRIORITY, RELIABLE, 2, UNASSIGNED_SYSTEM_ADDRESS, true);
			}
		}
	}
}
