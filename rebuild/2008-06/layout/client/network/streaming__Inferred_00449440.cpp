// =============================================================================
// streaming__Inferred_00449440.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/network/streaming__Inferred_00449440.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: sub_00449440 (placeholder name for 00449440 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"

extern int nativeStartupMode; // defined in NativeAppStartupState.cpp (odrdiff: duplicate definition)

int __fastcall sub_00449440(const char* source)
{
    if (!nativeStartupMode)
        nativeStartupMode = *reinterpret_cast<const int*>(source + 0x130);
    return nativeStartupMode;
}
