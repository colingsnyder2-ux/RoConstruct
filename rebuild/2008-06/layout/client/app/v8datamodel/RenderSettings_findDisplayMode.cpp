// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD (bare cl, no forced includes)
// findDisplayMode (2008-06 00430bf0): exact against the shipped binary.
// The signature (pointer return, volatile out-param) and the roc* StandardOut helpers are stand-ins bridged to the
// canonical names at link time.
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <boost/shared_ptr.hpp>
namespace RBX { struct StandardOut; }
boost::shared_ptr<RBX::StandardOut> rocStandardOutSingleton();
void rocStandardOutPrint(RBX::StandardOut* out, int type, const char* format, ...);
DEVMODEA* findDisplayMode(DEVMODEA* volatile result, const char* deviceName, int pixels)
{
    DEVMODEA* const pbest = result;
    DEVMODEA mode;
    memset(&mode, 0, sizeof(mode));
    mode.dmSize = sizeof(DEVMODEA);
    if (!EnumDisplaySettingsExA(deviceName, ((DWORD)-1), &mode, 0))
        rocStandardOutPrint(rocStandardOutSingleton().get(), 3, "EnumDisplaySettings failed. GetLastError() == %d", GetLastError());
    double aspect = (double)mode.dmPelsWidth / (double)mode.dmPelsHeight;
    (*pbest) = mode;
    DWORD i = 0;
    while (EnumDisplaySettingsExA(deviceName, i, &mode, 0)) {
        ++i;
        if (fabs(aspect - (double)mode.dmPelsWidth / (double)mode.dmPelsHeight) * (1.0 / aspect) <= 0.1
            && (*pbest).dmBitsPerPel == mode.dmBitsPerPel && (*pbest).dmDisplayFrequency == mode.dmDisplayFrequency
            && abs(pixels - (int)(mode.dmPelsWidth * mode.dmPelsHeight)) < abs(pixels - (int)((*pbest).dmPelsWidth * (*pbest).dmPelsHeight)))
            (*pbest) = mode;
    }
    (*pbest).dmFields = 0x00080000L | 0x00100000L;
    return pbest;
}
