// =============================================================================
// RobloxWnd.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/RobloxWnd.cpp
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

#include "CRobloxView.h"
#include <atlsync.h>

ATL::CCriticalSection throttleCriticalSection;

void CRobloxWnd::AdjustThrottle(double value)
{
	throttleCriticalSection.Enter();
	pendingThrottle = value;
	throttleCriticalSection.Leave();
}

void CRobloxWnd::InvalidateRunView()
{
	::InvalidateRgn(m_hWnd, NULL, FALSE);
}

#include "CRenderSettings.h"
#include "util/Profiling.h"
#include "util/DxUserInput.h"
#include "GLG3D/GWindow.h"
#include "GLG3D/RenderDevice.h"
#include "RenderLib/ViewBase2008.h"
#include "RbxGraphics/Adorn.h"

extern int nativeStartupMode;   // 0096d358

// PARKED at 94.8% (308 = 308 B, EH states 5/6/0xa and every other store now match): only the order of the byte-flag stores against
// the pendingThrottle fstp / state-5 store differs (target: fstp 0x90, push 0xc048, state 5, flags, new; here flags come first).
// Rejected: /Oi /Ot /fp:fast flags (no change), flags assigned in the body (extra zero store of 0x98 etc.), per-member flags.
CRobloxWnd::CRobloxWnd(int arg)
	: flag_80(true), // INFERRED: member-initializer list in declaration order (ctor 0045c730 store order and EH states)
	  flags_88_8b(static_cast<unsigned char>(arg)),
	  pendingThrottle(666.0),
	  source_98(new RBX::Profiling::CodeProfiler("Render")),
	  flag_9c(false),
	  slot_a0(0),
	  adorn(0),
	  flag_a8(false),
	  visualEngine(0)
{
	retries_60 = 0;
	CRenderSettings& settings = CRenderSettings::singleton();
	if (!nativeStartupMode)
		nativeStartupMode = settings.graphicsMode;
	mode_5c = nativeStartupMode;
	if (mode_5c == 1)
		mode_5c = 3;
}

#include "v8datamodel/DataModel.h"

CRobloxWnd::~CRobloxWnd()
{
	setDataModel(0);
}
