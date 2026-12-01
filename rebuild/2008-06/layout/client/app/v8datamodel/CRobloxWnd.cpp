// =============================================================================
// CRobloxWnd.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/CRobloxWnd.cpp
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
#include "v8datamodel/DataModel.h"
#include <GL/gl.h>

// INFERRED: global ContentProvider pointer at 0x974d74, set only for the duration of the draw
extern RBX::ContentProvider* g_contentProvider_00974d74;

namespace {
// INFERRED: scope guard that restores the re-entrancy flag at 0x89 (saved at [esp+0xc], restored on exit)
struct FlagGuard {
    unsigned char* p;
    unsigned char saved;
    explicit FlagGuard(unsigned char* f) : p(f), saved(*f) { *f = true; }
    ~FlagGuard() { *p = saved; }
};
}

void CRobloxWnd::draw(int arg)
{
    if (flags_88_8b[1])
        return;
    FlagGuard guard(&flags_88_8b[1]);

    if (!dataModelPtr.get()) {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(0x4100);
    } else if (!slot_b0.get()) {
        if (slot_78.get())
            slot_78->runViewValid(static_cast<RBX::IRunView*>(this));
    } else {
        g_contentProvider_00974d74 = dataModelPtr->getContentProvider();
        if (mode_5c == 2)
            render(arg);
        else
            doRender(arg);
        g_contentProvider_00974d74 = 0;
    }
}
