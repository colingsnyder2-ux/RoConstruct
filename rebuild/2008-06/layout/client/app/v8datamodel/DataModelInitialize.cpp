// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8tree/Service.inl"

namespace RBX
{
	typedef DescendantAdded DescendentAdded;
	typedef DescendantRemoving DescendentRemoving;
}

#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/JointsService.h"
#include "gui/Gui.h"
#include "util/RunStateOwner.h"
#include "util/Sound.h"
#include <boost/thread/once.hpp>
#include "util/UIEvent2008.h"

namespace RBX
{
	class PhysicsService;
	template<>
	PhysicsService* ServiceProvider::create<PhysicsService>() const;

	template StarterPackService* ServiceProvider::create<StarterPackService>() const; // 004b3960

	void DataModel::initializeContents(bool start)
	{
		workspace->setParent(this);
		guiRoot->setParent(this);
		guiHooks->setParent(this);
		localBackpack = shared_from(ServiceProvider::create<LocalBackpack>());
		starterPackService = shared_from(ServiceProvider::create<StarterPackService>());
		runService = shared_from(ServiceProvider::create<RunService>());
		ServiceProvider::create<Soundscape::SoundService>();
		workspace->setDefaultMouseCommand();
		workspace->setVerbParent(this);
		if (start)
			runService->start();
		Notifier<RunService, RunTransition>::connect(runService, this);
		ServiceProvider::create<JointsService>();
		ServiceProvider::create<PhysicsService>();
	}

	void DataModel::func_00577460(const UIEvent& event)
	{
		if (renderEnabled)
		{
			if (event.eventType != UIEvent::NO_EVENT)
				processEvent(event);
			switch (runService->getRunState()) // INFERRED: switch form gives the mov/sub 1/je shape
			{
			case RS_RUNNING:
				break;
			default:
				workspace->raise(DrawChanged());
			}
		}
	}
}
