// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/dxinput /I{headers}/variants/std-noinline-string /I{headers}/variants/mfc-noinline-pcxstr
// 2008-06 00467d50 (443 B, cdecl bool, free-function spelling ?sub_00467d50@@YA_NXZ; DxUserInput.h also names it
// isToolboxEnabled). When the main frame's flag (+0x104) is set and a DataModel exists: under a DataModel lock, look up
// the "ToggleToolbox" verb (VerbContainer at DataModel +0x1c8, 00583380) and return verb->isChecked() (vtable +0xc);
// otherwise true.
// INFERRED: CMainFrame.h is not included (its XTP/MarshaledListener chain does not compile here); the +0x104 flag is
// read through a layout view with a bool accessor (the target loads it into al and tests al).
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
		if (sub_004306c0())
		{
			RBX::DataModel::Lock lock(sub_004306c0());
			RBX::Verb* verb = sub_004306c0()->getVerb("ToggleToolbox");
			if (verb)
				return verb->isChecked();
		}
	}
	return true;
}
