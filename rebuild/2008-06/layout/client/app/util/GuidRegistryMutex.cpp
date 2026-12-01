// =============================================================================
// GuidRegistryMutex.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/GuidRegistryMutex.cpp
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

#include <windows.h>
#include "util/GuidRegistry.h"

namespace RBX
{
void* newGuidRegistryCriticalSection();

GuidRegistryMutex::GuidRegistryMutex() : handle(0), criticalSection(false), count(0)
{
    criticalSection = true;
    handle = newGuidRegistryCriticalSection();
}

void GuidRegistryMutex::lock()
{
    if (criticalSection)
        EnterCriticalSection(static_cast<CRITICAL_SECTION*>(handle));
    else
        WaitForSingleObject(handle, INFINITE);
    ++count;
    if (count > 1) {
        if (criticalSection)
            LeaveCriticalSection(static_cast<CRITICAL_SECTION*>(handle));
        else
            ReleaseMutex(handle);
    }
}

void GuidRegistryMutex::unlock()
{
    if (--count != 0) return;
    if (criticalSection)
        LeaveCriticalSection(static_cast<CRITICAL_SECTION*>(handle));
    else
        ReleaseMutex(handle);
}
}
