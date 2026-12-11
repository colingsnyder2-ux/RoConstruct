// =============================================================================
// ScoreHud__ScoreHud.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/gui/ScoreHud__ScoreHud.cpp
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

#include "gui/ScoreHud.h"
#include "v8tree/Service.h"
#include "v8tree/InstanceEvents.h"
#include "Network/Players.h"
#include "Network/Player.h"

namespace RBX
{
	ScoreHud::~ScoreHud()
	{
	}

#ifdef NATIVE_SCOREHUD_PENDING
	void ScoreHud::onEvent(const Instance*, ChildRemoved)
	{
	}
#endif

	void ScoreHud::onEvent(const Instance*, ChildAdded)
	{
	}

	ScoreHud::ScoreHud(const ServiceProvider* serviceProvider)
		: runService(NULL),
		  players(NULL)
	{
		runService = ServiceProvider::find<RunService>(serviceProvider);
		players = ServiceProvider::find<Network::Players>(serviceProvider);
	}

	void ScoreHud::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		runService = ServiceProvider::find<RunService>(newProvider);
		players = ServiceProvider::find<Network::Players>(newProvider);
	}

	ScoreHud::BoardType ScoreHud::DetermineBoardType()
	{
		BoardType type = PLAYER_LIST;
		bool hasStats = false;
		bool hasTeams = false;
		if (players)
		{
			{
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > list = players->getPlayers();
			for (size_t i = 0; i < list->size(); ++i)
			{
				Network::Player* player = static_cast<Network::Player*>(list->at(i).get());
				if (player->findFirstChildByName("leaderstats"))
					hasStats = true;
				if (!player->getNeutral())
					hasTeams = true;
			}
			}
			if (hasStats)
				type = FFA;
			if (hasTeams)
				type = TEAM_LIST;
			if (hasStats && hasTeams)
				type = TEAM_DEATHMATCH;
		}
		return type;
	}

	void ScoreHud::render2d(Adorn* adorn)
	{
		switch (DetermineBoardType())
		{
		case PLAYER_LIST:
			renderFFALeaderboard(adorn);
			break;
		case TEAM_DEATHMATCH:
			renderTeamDeathmatchLeaderboard(adorn, TEAM_DEATHMATCH);
			break;
		case TEAM_LIST:
			renderTeamDeathmatchLeaderboard(adorn, TEAM_LIST);
			break;
		case FFA:
			renderFFALeaderboard(adorn);
			break;
		}
	}
}
