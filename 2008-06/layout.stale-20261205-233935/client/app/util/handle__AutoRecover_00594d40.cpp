// =============================================================================
// handle__AutoRecover_00594d40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/handle__AutoRecover_00594d40.cpp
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

// INFERRED: a scoped lock holder. The first member is either a CRITICAL_SECTION*
// or a mutex HANDLE, and the byte at +4 selects which one it is.
struct ScopedLockHolder {
    void* handle;      // +0: CRITICAL_SECTION* or HANDLE
    bool isCritSect;   // +4: true means critical section, false means mutex
};

extern "C" void __fastcall fn_00594d40(ScopedLockHolder* self, int unusedEdx)
{
    if (self->isCritSect)
        LeaveCriticalSection((LPCRITICAL_SECTION)self->handle);
    else
        ReleaseMutex((HANDLE)self->handle);
}
