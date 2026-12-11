// =============================================================================
// Surface__AutoRecover_005f1dd0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Surface__AutoRecover_005f1dd0.cpp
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

// INFERRED: semaphore-guarded object; handle at +0, counter at +0x10
struct SemaphoreGuard {
    HANDLE handle;
    int pad[3];
    int count;
};

extern "C" void __fastcall fn_005f1dd0(SemaphoreGuard* self, int unusedEdx)
{
    WaitForSingleObject(self->handle, INFINITE);
    self->count++;
    ReleaseSemaphore(self->handle, 1, 0);
}
