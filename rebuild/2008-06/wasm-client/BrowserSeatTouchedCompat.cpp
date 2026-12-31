// Browser override of native-classes/SeatTouched.cpp (Seat::onEvent_seatTouched 0063cf30).
// BROWSER DEVIATION: in the browser MP model the client simulates its own character locally
// and replicates SeatWeld + Humanoid.Sit to the server. Letting both peers fire Seat::onEvent_seatTouched
// creates two SeatWelds that collide and cancel each other in JointStage, leaving Humanoid.Sit = true
// with no weld (character tips/falls over). Only the character's owning peer seats a player character:
//   - Server (serverIsPresent && !clientIsPresent): skip player characters (client owns them); still seat NPCs.
//   - Client (clientIsPresent && !serverIsPresent): only seat LocalPlayer's own character.
//   - Play Solo: LocalPlayer owns its character, so it seats immediately as in 2008.
#include "v8datamodel/Seat.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Workspace.h"
#include "humanoid/Humanoid2008.h"
#include "Network/Players.h"
#include "Network/Player.h"
#include <G3D/System.h>
#include <boost/bind.hpp>

namespace RBX
{
	void Seat::onEvent_seatTouched(boost::shared_ptr<Instance> other)
	{
		if (G3D::System::getLocalTime() - sleepTime > 3.0 && !weld)
		{
			if (Instance* parent = other->getParent())
			{
				if (Network::Player* owner = Network::Players::getPlayerFromCharacter(parent))
				{
					const bool srv = Network::Players::serverIsPresent(this, true);
					const bool cli = Network::Players::clientIsPresent(this, true);
					if (srv && !cli)
						return;
					if (cli && !srv && owner != Network::Players::findLocalPlayer(this))
						return;
				}
				Humanoid* humanoid = Humanoid::modelIsCharacter(parent);
				if (humanoid && humanoid->getTorso() && !humanoid->getDead() && !humanoid->getSit()
					&& Workspace::contextInWorkspace(humanoid->getTorso()) && Workspace::contextInWorkspace(this))
				{
					humanoidSeated.disconnect();
					seatCharacter(humanoid);
					humanoid->setSit(true);
					humanoidSeated = Humanoid::event_Seated.connect(humanoid, boost::bind(&Seat::onEvent_humanoidSeated, this, _1), 10);
				}
			}
		}
	}
}
