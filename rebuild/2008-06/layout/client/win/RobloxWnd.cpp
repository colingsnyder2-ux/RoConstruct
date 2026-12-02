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

// Original shared lock lifetime: 007ef980 / 007faf20; original identifier unknown.
// External linkage: CRobloxWndRenderSettings.cpp (0045c890) shares the same lock object.
// 0096df6c: the lock's original address (exact code reads it there)
ATL::CCriticalSection throttleCriticalSection;

// 0045ba60 (IRunView vtable 008199e8 slot 1; this = IRunView subobject at CRobloxWnd+0x54).
// Blocked on CRobloxView.h: the target stores the double at [this+0x3c] = CRobloxWnd+0x90,
// which the header currently covers with unaccessed_8c[3]. Header proposal: split it into
// 'unsigned unaccessed_8c; double pendingThrottle; // 0x90, written by 0045ba60'.
// Lock is the global CRITICAL_SECTION at 0096df6c (EnterCriticalSection/LeaveCriticalSection imports).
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

// 2008-06 native CRobloxWnd::CRobloxWnd(int) 0045c730 (inactive; File->New builds one inside every CRobloxView).
// Evidence: CWnd ctor, the IRunView/IMetric vtable stores (implicit), zeroed slots 0x64..0x7c, flag 0x80 = 1, double at 0x90 from
// the constant 666.0 (008199d0), byte 0x88 = the argument, 0x89/0x8a = 0, 0x8b = 1, a 0xc048-byte CodeProfiler("Render") at
// 0x98, zeroed render-device slots 0x9c..0xb8, then the render mode: startup mode 0096d358 (taken from CRenderSettings +0x130
// when still unset) stored at 0x5c, with mode 1 mapped to 3.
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

// 2008-06 native CRobloxWnd::~CRobloxWnd 0045fbe0: the body is setDataModel(0) (0045f7b0); every member from 0x64 to 0xb4
// is then destroyed in reverse order (EH states 8..0, see the CRobloxView.h member comment), then ~CWnd.
#include "v8datamodel/DataModel.h"

CRobloxWnd::~CRobloxWnd()
{
    setDataModel(0);
}

#include <windows.h>

// INFERRED: AFX_MODULE_STATE is private to MFC sources, so it is forward-declared
// here and accessed by raw offsets to match the disassembly.
class AFX_MODULE_STATE;
AFX_MODULE_STATE* __stdcall AfxGetModuleState();

// INFERRED: layout from the disassembly:
// state+4    = m_pCurrentWinApp
// app+0x20   = m_pMainWnd (CWinThread)
// wnd+0x20   = m_hWnd (CWnd)
// wnd+0xf8   = a byte flag in the derived main window class
extern "C" void fn_0045b0d0()
{
    char* state = reinterpret_cast<char*>(AfxGetModuleState());
    char* app = *reinterpret_cast<char**>(state + 4);
    char* wnd = *reinterpret_cast<char**>(app + 0x20);

    if (*reinterpret_cast<unsigned char*>(wnd + 0xf8) != 0)
    {
        HWND hWnd = *reinterpret_cast<HWND*>(wnd + 0x20);
        PostMessageA(hWnd, WM_COMMAND, 0x80f4, 0);
    }
}
