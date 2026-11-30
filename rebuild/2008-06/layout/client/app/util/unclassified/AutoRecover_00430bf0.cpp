// =============================================================================
// AutoRecover_00430bf0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/unclassified/AutoRecover_00430bf0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <windows.h>
#include <math.h>
#include <string.h>
#include "util/StandardOut.h"

// INFERRED: header path and MESSAGE_ERROR enum name
DEVMODEA findDisplayMode(const char* deviceName, int targetPixels)
{
    DEVMODEA dm;
    memset(&dm, 0, sizeof(dm));
    dm.dmSize = sizeof(DEVMODEA);

    if (!EnumDisplaySettingsExA(deviceName, ENUM_CURRENT_SETTINGS, &dm, 0))
    {
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR,
            "EnumDisplaySettings failed. GetLastError() == %d", GetLastError());
    }

    double aspect = (double)dm.dmPelsWidth / (double)dm.dmPelsHeight;

    DEVMODEA best = dm;

    int i = 0;
    while (EnumDisplaySettingsExA(deviceName, i, &dm, 0))
    {
        double inv = 1.0 / aspect;
        ++i;
        // INFERRED: tolerance constant (value at 0x811230)
        if (fabs(aspect - (double)dm.dmPelsWidth / (double)dm.dmPelsHeight) * inv <= 0.01
            && best.dmBitsPerPel == dm.dmBitsPerPel
            && best.dmDisplayFrequency == dm.dmDisplayFrequency)
        {
            int bestDiff = abs(targetPixels - (int)(best.dmPelsHeight * best.dmPelsWidth));
            int curDiff = abs(targetPixels - (int)(dm.dmPelsHeight * dm.dmPelsWidth));
            if (curDiff < bestDiff)
                best = dm;
        }
    }

    best.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
    return best;
}
