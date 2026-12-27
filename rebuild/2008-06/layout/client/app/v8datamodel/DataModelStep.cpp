// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// 2008-06 DataModel::step(float) 00578e50, doStep(float) 00578ca0, buildClientRegion(Region2&) 00578c20, renderPass3dAdorn(Adorn*) 0057a6c0.
#define RBX_PROFILING_MARK_NOINLINE // 2008 calls Mark::Mark 005c3f80 / ~Mark 005c42d0 out of line here
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/JointsService.h"
#include "v8datamodel/MouseCommand.h"
#include "Network/Players.h"
#include "util/Region2.h"

namespace RBX
{
	extern bool distributedPhysics;
}

extern bool g_flag_00974e62; // INFERRED: draw simulation regions

struct Fn00578ca0WsStep
{
	double stepWith(float dt, RBX::Region2* s);
}; // 005a2580 (INFERRED signature)

struct Fn00578e50Backpack
{
	void onHeartbeat();
};

struct Fn00578ca0Run
{
	void stepped(float dt);
	void heartbeat(float dt);
}; // 005571b0 / 00557150 (INFERRED names)

namespace RBX
{
	void DataModel::buildClientRegion(Region2& region)
	{
		switch (Network::Players::getGameMode(this))
		{
		case 3:
		case 4:
			region = Region2::getInfinite();
			break;
		case 0:
			if (this)
			{
				if (Network::Players* players = find<Network::Players>())
					players->buildClientRegion(region);
			}
			break;
		case 1:
		case 2:
			if (Network::Player* player = Network::Players::findLocalPlayer(this))
				player->buildClientRegion(region);
			break;
		}
	}

	void DataModel::step(float dt)
	{
		if (renderEnabled)
		{
			Profiling::Mark mark(*workspace->profileWorkspaceStep, true);
			doStep(dt);
			workspace->getCamera()->onHeartbeat();
			((Fn00578e50Backpack*)localBackpack.get())->onHeartbeat();
		}
	}

	void DataModel::doStep(float dt)
	{
		int mode = Network::Players::getGameMode(this);
		bool simulate = false;
		switch (mode)
		{
		case 0:
		case 3:
		case 4:
			simulate = runService->getRunState() == RS_RUNNING;
			break;
		case 1:
		case 2:
			simulate = RBX::distributedPhysics;
			break;
		}
		Region2 state(Region2::getInfinite());
		if (RBX::distributedPhysics)
			buildClientRegion(state);
		if (simulate)
		{
			{
				Profiling::Mark mark(*workspace->profileWorkspaceStepInner, true);
				((Fn00578ca0WsStep*)workspace.get())->stepWith(dt, &state);
			}
			{
				Profiling::Mark mark(*workspace->profileRunServiceStepped, true);
				((Fn00578ca0Run*)runService.get())->stepped(dt);
			}
		}
		else
		{
			Profiling::Mark mark(*workspace->profileWorkspaceAssemble, true);
			workspace->update();
		}
		{
			Profiling::Mark mark(*workspace->profileRunServiceHeartbeat, true);
			((Fn00578ca0Run*)runService.get())->heartbeat(dt);
		}
	}

	void DataModel::renderPass3dAdorn(Adorn* adorn)
	{
		if (renderEnabled)
		{
			++drawId;
			if (adorn)
			{
				workspace->render3dAdorn(adorn);
				if (JointsService* joints = find<JointsService>())
					joints->render3dAdornItems(adorn);
				if (!forceArrowCursor)
					workspace->peekMouseCommand()->render3dAdorn(adorn);
				if (RBX::distributedPhysics && g_flag_00974e62)
				{
					Region2 region;
					buildClientRegion(region);
					region.render3dAdorn(adorn);
				}
			}
		}
	}
}
