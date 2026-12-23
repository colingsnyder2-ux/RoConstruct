// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: CMainFrame.h is not included (its XTP/MarshaledListener chain does not compile here); the +0x104 flag is
#include "util/DxUserInput.h"
#include "v8datamodel/DataModel.h"
#include "v8tree/Verb.h"

struct MainFrameFlagView
{
	char pad[0x104];
	bool state104;   // CMainFrame::state104
	bool isFlag() const { return state104; }
};

bool sub_00467d50()
{
	MainFrameFlagView* frame = reinterpret_cast<MainFrameFlagView*>(AfxGetApp()->m_pMainWnd);
	if (frame->isFlag())
	{
		if (getActiveDocDataModel())
		{
			RBX::DataModel::Lock lock(getActiveDocDataModel());
			RBX::Verb* verb = getActiveDocDataModel()->getVerb("ToggleToolbox");
			if (verb)
				return verb->isChecked();
		}
	}
	return true;
}
