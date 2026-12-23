// =============================================================================
// DxUserInputSpecialMode.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/DxUserInputSpecialMode.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
