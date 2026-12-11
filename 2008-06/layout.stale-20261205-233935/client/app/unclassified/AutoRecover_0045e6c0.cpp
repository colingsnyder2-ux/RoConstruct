// =============================================================================
// AutoRecover_0045e6c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045e6c0.cpp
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

#include "CRobloxView.h"
#include <GL/gl.h>

extern "C" void* __fastcall fn_0041eea0(void* serviceProvider, int unusedEdx);
extern "C" void __fastcall fn_0045bc80(CRobloxWnd* self, int unusedEdx, int arg);
extern "C" void __fastcall fn_0045e3f0(CRobloxWnd* self, int unusedEdx, int arg);
extern "C" void __fastcall fn_005555e0(void* runService, int unusedEdx, void* runView);

// INFERRED: global ContentProvider pointer at 0x974d74, set only for the duration of the draw
extern void* g_contentProvider_00974d74;

namespace {
// INFERRED: scope guard that restores the re-entrancy flag at 0x89 (saved at [esp+0xc], restored on exit)
struct FlagGuard {
    unsigned char* p;
    unsigned char saved;
    explicit FlagGuard(unsigned char* f) : p(f), saved(*f) { *f = true; }
    ~FlagGuard() { *p = saved; }
};
}

// INFERRED: CRobloxWnd::draw is not declared in CRobloxView.h, so the target is defined
// under the fn_ convention (public members only) until the header gains `void draw(void*);`.
extern "C" void __fastcall fn_0045e6c0(CRobloxWnd* self, int unusedEdx, void* arg)
{
    if (self->flags_88_8b[1])
        return;
    FlagGuard guard(&self->flags_88_8b[1]);

    if (!self->dataModelPtr.get()) {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(0x4100);
    } else if (!self->slot_b0.get()) {
        if (self->slot_78)
            fn_005555e0(self->slot_78.get(), 0, static_cast<RBX::IRunView*>(self));
    } else {
        g_contentProvider_00974d74 = fn_0041eea0(self->dataModelPtr.get(), 0);
        if (self->mode_5c == 2)
            fn_0045bc80(self, 0, (int)arg);
        else
            fn_0045e3f0(self, 0, (int)arg);
        g_contentProvider_00974d74 = 0;
    }
}
