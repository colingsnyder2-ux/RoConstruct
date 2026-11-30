// =============================================================================
// StringConverterRecovery_005be040.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/unclassified/StringConverterRecovery_005be040.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <limits>
#include <stdio.h>
#include "util/Utilities.h"
namespace RBX
{
template<> std::string StringConverter<float>::convertToString(const float& value) {
 volatile int state = 0;
 char buffer[32];
 if (std::numeric_limits<float>::infinity() == value) return "INF";
 if (-std::numeric_limits<float>::infinity() == value) return "-INF";
 if (!(value < 0.0f || value >= 0.0f)) return "NAN";
 _snprintf(buffer, 32, "%.9g", value);
 return buffer;
}
}
