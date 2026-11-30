// =============================================================================
// Log__LogFormatTime.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/unclassified/Log__LogFormatTime.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/Log.h"
#include <cstdio>

std::string RBX::Log::formatTime(double time)
{
    char buffer[64];
    if (time == 0.0)
        sprintf(buffer, "0s");
    if (time < 0.0)
        sprintf(buffer, "%.3gs", time);
    else if (time >= 0.1)
        sprintf(buffer, "%.3gs", time);
    else
        sprintf(buffer, "%.3gms", time * 1000.0);
    return buffer;
}
