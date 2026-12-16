// =============================================================================
// Fn_00654d20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/gui/Fn_00654d20.cpp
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
#include "v8datamodel/Value.h"
#include "Network/Players.h"
#include "Network/Player.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Team.h"
#include "v8tree/Service.h"
#include "util/Color.h"
#include <boost/lexical_cast.hpp>

namespace RBX
{
	void ScoreHud::BuildBoardData(BoardData& board)
	{
		if (!players)
			return;
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > list = players->getPlayers();
		for (size_t i = 0; i < list->size(); ++i)
		{
			Instance* player = list->at(i).get();
			Instance* stats = player->findFirstChildByName("leaderstats");
			if (stats)
			{
				board.SetSize((int)list->size(), (int)stats->numChildren() + 1);
				board.AddField("Player", 0);
				for (size_t j = 0; j < stats->numChildren(); ++j)
					board.AddField(stats->getChild(j)->getName(), (int)j + 1);
				board.data[i][0] = player->getName();
				for (size_t j = 0; j < stats->numChildren(); ++j)
				{
					dynamic_cast<IntValue*>(stats->getChild(j));
					int value = IntValue::desc_Value.getValue(stats->getChild(j));
					board.data[i][j + 1] = boost::lexical_cast<std::string>(value);
				}
			}
			else
			{
				board.SetSize((int)list->size(), 1);
				board.AddField("Player List", 0);
				board.data[i][0] = player->getName();
			}
		}
		for (size_t i = 0; i < list->size(); ++i)
		{
			if (board.data[i][0].size() > 16)
				board.data[i][0].resize(16);
		}
	}
}
