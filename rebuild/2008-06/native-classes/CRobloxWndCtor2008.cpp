// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native CRobloxWnd::CRobloxWnd(int) 0045c730 (inactive; File->New builds one inside every CRobloxView).
// Evidence: CWnd ctor, the IRunView/IMetric vtable stores (implicit), zeroed slots 0x64..0x7c, flag 0x80 = 1, double at 0x90 from
// the constant 666.0 (008199d0), byte 0x88 = the argument, 0x89/0x8a = 0, 0x8b = 1, a 0xc048-byte CodeProfiler("Render") at
// 0x98, zeroed render-device slots 0x9c..0xb8, then the render mode: startup mode 0096d358 (taken from CRenderSettings +0x130
// when still unset) stored at 0x5c, with mode 1 mapped to 3.
#include "CRobloxView.h"
#include "../native-headers/CRenderSettings.h"
#include "util/Profiling.h"
#include "util/DxUserInput.h"
#include "GLG3D/GWindow.h"
#include "GLG3D/RenderDevice.h"
#include "RenderLib/ViewBase2008.h"
#include "RbxGraphics/Adorn.h"

IMPLEMENT_DYNAMIC(CRobloxWnd, CWnd)   // orig GetRuntimeClass 0045afd0, CRuntimeClass 0x819730

extern int nativeStartupMode;   // 0096d358

// PARKED at 94.8% (308 = 308 B, EH states 5/6/0xa and every other store now match): only the order of the byte-flag stores against
// the pendingThrottle fstp / state-5 store differs (target: fstp 0x90, push 0xc048, state 5, flags, new; here flags come first).
// Rejected: /Oi /Ot /fp:fast flags (no change), flags assigned in the body (extra zero store of 0x98 etc.), per-member flags.
CRobloxWnd::CRobloxWnd(int arg)
	: meshFlushPending(true), // INFERRED: member-initializer list in declaration order (ctor 0045c730 store order and EH states)
	  wantAlpha(static_cast<unsigned char>(arg)), drawing(0), swapPending(0), forceSwap(1), // INFERRED: ctor 0045c730 stores byte,0,0,1 at +0x88..+0x8b
	 
	  pendingThrottle(666.0),
	  renderProfiler(new RBX::Profiling::CodeProfiler("Render")),
	  noUserInput(false),
	  slot_a0(0),
	  adorn(0),
	  eraseBackground(false),
	  visualEngine(0)
{
	rendererRetries = 0;
	CRenderSettings& settings = CRenderSettings::singleton();
	if (!nativeStartupMode)
		nativeStartupMode = settings.graphicsMode;
	graphicsMode = nativeStartupMode;
	if (graphicsMode == 1)
		graphicsMode = 3;
}
