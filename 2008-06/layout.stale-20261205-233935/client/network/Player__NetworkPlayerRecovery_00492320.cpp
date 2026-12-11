// =============================================================================
// Player__NetworkPlayerRecovery_00492320.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Player__NetworkPlayerRecovery_00492320.cpp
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

#include "Network/Player.h"
#include "Network/Players.h"
#include "G3D/System.h"

namespace RBX
{
	namespace Network
	{
		// INFERRED: name from the 2007 donor declaration static void Player::onLocalPlayerNotIdle(ServiceProvider*);
		void Player::onLocalPlayerNotIdle(ServiceProvider* serviceProvider)
		{
			Players* players = serviceProvider->find<Players>();
			if (players)
			{
				Player* player = players->getLocalPlayer();
				if (player && ServiceProvider::findServiceProvider(player))
					player->lastActivityTime = G3D::System::getLocalTime();
			}
		}
	}
}
