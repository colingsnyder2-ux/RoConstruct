// =============================================================================
// AppUnit650ChatOutput.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AppUnit650ChatOutput.cpp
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

#include "gui/ChatOutput.h"
#include "gui/ScoreHud.h"
#include "Network/Player.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Team.h"
#include "v8datamodel/GameSettings.h"
#include "v8tree/Service.h"
#include "util/Color.h"

namespace RBX
{
	ChatLine::ChatLine(Network::Player* player, const std::string& text, float expiry)
		: message(text),
		  dieTime(expiry),
		  profane(false)
	{
		user = player->getName();
		Teams* teams = ServiceProvider::find<Teams>(player);
		if (teams && teams->isTeamGame())
		{
			if (!player->getNeutral())
			{
				if (Team* team = teams->getTeamFromPlayer(player))
					userColor = team->getTeamColor().color3();
				else
					userColor = G3D::Color3::black();
			}
			else
				userColor = G3D::Color3::white();
		}
		else
			userColor = Color::colorFromIndex8(stringHash(user) % 8);
	}

#ifdef NATIVE_APPUNIT650_PENDING
	void ChatOutput::onEvent(const Network::Players*, Network::ChatMessage event)
	{
		while (fifo.size() > (size_t)GameSettings::singleton().chatScrollLength)
			removeOldest();

		if (event.message.size() > 0 && event.message[0] == '/')
		{
			if (ParseCommand(event) == true)   // cmp al, 1 at 00650d50 (not test al, al)
				return;
		}

		Network::Player* localPlayer = players->getLocalPlayer();
		if (localPlayer && localPlayer->getSuperSafeChat())
			return;

		bool profane = filter.ContainsProfanity(event.message);
		if (localPlayer && event.source.get() != localPlayer && profane)
			return;

		ChatLine* line = new ChatLine(event.source.get(), event.message, time + 60.0f);
		line->profane = false;
		fifo.push_back(line);
	}
#endif
}
