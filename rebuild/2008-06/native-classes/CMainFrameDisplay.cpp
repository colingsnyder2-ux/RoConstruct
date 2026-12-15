// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-string
#include "CMainFrame.h"
#include "util/standardout.h"
#include "util/scopedassign.h"
#include <G3D/Vector2int16.h>

#include "CRenderSettings.h"

// 00430bf0 (96%: the original loads the return-slot pointer into ebx at entry): the display mode closest to the requested pixel count with the current mode's
// aspect ratio (within 10%), colour depth and refresh rate.
// findDisplayMode body removed: exact copy provided by FindDisplayFix2008.obj (2008-06 00430bf0)
DEVMODEA findDisplayMode(LPCSTR deviceName, int pixels);

// 004318b0: switch the frame's monitor to the configured fullscreen resolution.
void CMainFrame::configureFullscreen()
{
    if (monitor == NULL) {
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "CMainFrame::ChangeResolution hm is NULL");
        return;
    }
    RBX::ScopedAssign<bool> changing(stateFA, true);
    MONITORINFOEXA info;
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoA(monitor, &info)) {
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "GetMonitorInfo failed");
        return;
    }
    G3D::Vector2int16 resolution = CRenderSettings::singleton().getFullscreenSize();
    DEVMODEA mode;
    mode = findDisplayMode(info.szDevice, resolution.x * resolution.y);
    LONG result = ChangeDisplaySettingsExA(info.szDevice, &mode, NULL, CDS_FULLSCREEN, NULL);
    if (result == DISP_CHANGE_SUCCESSFUL) {
        ModifyStyle(WS_CAPTION | WS_THICKFRAME, 0, 0);
        CRect area = XTPMultiMonitor()->GetScreenArea(this);
        int cxBorder = GetSystemMetrics(SM_CXBORDER);
        int cyBorder = GetSystemMetrics(SM_CYBORDER);
        SetWindowPos(NULL, area.left - cxBorder, area.top - cyBorder,
                     area.right - area.left + 2 * cxBorder, area.bottom - area.top + 2 * cyBorder, SWP_NOZORDER);
    } else {
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "ChangeDisplaySettings == %d", result);
    }
}
