// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/dxinput /I{headers}/variants/uievent-native
// 2008-06 00577460 (75 B, ret 4): real owner is RBX::DataModel (registry/DxUserInput.h mislabel it DxUserInput).
// While renderEnabled (+0x259): forward a non-empty event to processEvent (00575ba0), then unless the RunService
// state (+0x1b4) is 1 raise Notifier<Workspace, DrawChanged> (+0x344 in workspace, 00576940).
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
