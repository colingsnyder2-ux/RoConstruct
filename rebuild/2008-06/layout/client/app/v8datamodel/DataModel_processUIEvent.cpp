// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: member name/declaration (scratch DataModel.h copy adds it); the DrawChanged notifier choice from +0x344.
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "util/RunStateOwner.h"
#include "util/UIEvent2008.h"

namespace RBX
{
	void DataModel::func_00577460(const UIEvent& event)
	{
		if (renderEnabled)
		{
			if (event.eventType != UIEvent::NO_EVENT)
				processEvent(event);
			switch (runService->getRunState())   // INFERRED: switch form gives the mov/sub 1/je shape
			{
				case RS_RUNNING:
				break;
				default:
				workspace->raise(DrawChanged());
			}
		}
	}
}
