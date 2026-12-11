// =============================================================================
// Surface__AutoRecover_005f1df0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Surface__AutoRecover_005f1df0.cpp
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

// INFERRED: Terekhov-style condition variable layout (boost::thread condition_impl), from field use.
struct CondImpl {
    HANDLE queue;      // +0
    HANDLE gate;       // +4
    HANDLE mutex;      // +8
    int blocked;       // +0xc
    int gone;          // +0x10
    int unblock;       // +0x14
};

extern "C" void __fastcall fn_005f1df0(CondImpl* self, int unusedEdx)
{
    WaitForSingleObject(self->gate, INFINITE);
    WaitForSingleObject(self->mutex, INFINITE);

    int signalsLeft = self->unblock;
    int waitersWasBlocked = self->blocked;

    if (signalsLeft != 0) {
        if (--self->unblock == 0) {
            if (self->gone != 0) {
                ReleaseSemaphore(self->queue, 1, 0);
                signalsLeft = 0;
            } else if (waitersWasBlocked != 0) {
                self->blocked = 0;
            }
        }
    } else {
        self->blocked = waitersWasBlocked + 1;
        if (self->blocked == 0x7fffffff) {
            WaitForSingleObject(self->queue, INFINITE);
            self->gone -= self->blocked;
            ReleaseSemaphore(self->queue, 1, 0);
            self->blocked = 0;
        }
    }

    ReleaseMutex(self->mutex);

    if (signalsLeft == 1) {
        if (waitersWasBlocked != 0) {
            do {
                WaitForSingleObject(self->gate, INFINITE);
            } while (--waitersWasBlocked != 0);
        }
        ReleaseSemaphore(self->queue, 1, 0);
    }
}
