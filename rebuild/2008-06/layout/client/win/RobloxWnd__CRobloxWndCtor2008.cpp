// =============================================================================
// RobloxWnd__CRobloxWndCtor2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/RobloxWnd__CRobloxWndCtor2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CRobloxView.h"
#include "CRenderSettings.h"
#include "util/Profiling.h"

extern int nativeStartupMode;   // 0096d358

CRobloxWnd::CRobloxWnd(int arg)
{
	slots_64_6b[0] = 0;
	slots_64_6b[1] = 0;
	dataModel = 0;
	slot_78 = 0;
	slot_7c = 0;
	flag_80 = true;
	userInput = 0;
	pendingThrottle = 666.0;
	flags_88_8b[0] = static_cast<unsigned char>(arg);
	flags_88_8b[1] = false;
	flags_88_8b[2] = false;
	flags_88_8b[3] = true;
	source_98 = new RBX::Profiling::CodeProfiler("Render");
	flag_9c = false;
	slot_a0 = 0;
	adorn = 0;
	flag_a8 = false;
	renderDevice = 0;
	slot_b0 = 0;
	slot_b4 = 0;
	visualEngine = 0;
	retries_60 = 0;
	CRenderSettings& settings = CRenderSettings::singleton();
	if (!nativeStartupMode)
		nativeStartupMode = settings.graphicsMode;
	mode_5c = nativeStartupMode;
	if (mode_5c == 1)
		mode_5c = 3;
}
