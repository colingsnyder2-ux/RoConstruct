// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-string
// PARKED: 96.42 only; original loads return-slot ptr into ebx at entry, tried decl order swap, no change
// 00430bf0 struct _devicemodeA __cdecl findDisplayMode(char const *,int) as its own unit (from CMainFrameDisplay.cpp), no afx prelude; body identical to the source unit. hand-written
#include "CMainFrame.h"
#include "util/standardout.h"
#include "util/scopedassign.h"
#include <G3D/Vector2int16.h>
#include "CRenderSettings.h"

// 00430bf0 (96%: the original loads the return-slot pointer into ebx at entry): the display mode closest to the requested pixel count with the current mode's
// aspect ratio (within 10%), colour depth and refresh rate.
DEVMODEA findDisplayMode(LPCSTR deviceName, int pixels)
{
    DEVMODEA mode;
    DEVMODEA best;
    memset(&mode, 0, sizeof(mode));
    mode.dmSize = sizeof(DEVMODEA);
    if (!EnumDisplaySettingsExA(deviceName, ENUM_CURRENT_SETTINGS, &mode, 0))
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "EnumDisplaySettings failed. GetLastError() == %d", GetLastError());
    double aspect = (double)mode.dmPelsWidth / (double)mode.dmPelsHeight;
    best = mode;
    DWORD i = 0;
    while (EnumDisplaySettingsExA(deviceName, i, &mode, 0)) {
        ++i;
        if (fabs(aspect - (double)mode.dmPelsWidth / (double)mode.dmPelsHeight) * (1.0 / aspect) <= 0.1
            && best.dmBitsPerPel == mode.dmBitsPerPel && best.dmDisplayFrequency == mode.dmDisplayFrequency
            && abs(pixels - (int)(mode.dmPelsWidth * mode.dmPelsHeight)) < abs(pixels - (int)(best.dmPelsWidth * best.dmPelsHeight)))
            best = mode;
    }
    best.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
    return best;
}

