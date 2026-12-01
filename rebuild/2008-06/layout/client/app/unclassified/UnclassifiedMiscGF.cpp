// =============================================================================
// AutoRecover_0045fd80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045fd80.cpp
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

extern "C" void __fastcall fn_006a107c(CRobloxWnd* self, int unusedEdx);

// INFERRED: protected members exposed through a derived accessor so the free function can call them
struct CRobloxWndAccess : CRobloxWnd {
    using CRobloxWnd::sub_0045beb0;
    using CRobloxWnd::shutdownGraphics;
};

// INFERRED: objects at +0xb4/+0xb8 have a virtual deleting destructor (vtable slot 0, push 1)
struct Fn45fd80Owned {
    virtual ~Fn45fd80Owned() {}
};

extern "C" void __fastcall fn_0045fd80(CRobloxWnd* self, int unusedEdx)
{
    char* p = (char*)self;
    CRobloxWndAccess* acc = static_cast<CRobloxWndAccess*>(self);
    acc->sub_0045beb0();
    self->setDataModel(0);
    if (*(int*)(p + 0x5c) == 2) {
        acc->shutdownGraphics();
        fn_006a107c(self, 0);
        return;
    }
    if (*(int*)(p + 0xb8) != 0) {
        Fn45fd80Owned* a = *(Fn45fd80Owned**)(p + 0xb4);
        if (a)
            delete a;
        *(int*)(p + 0xb4) = 0;
        Fn45fd80Owned* b = *(Fn45fd80Owned**)(p + 0xb8);
        if (b)
            delete b;
    }
    fn_006a107c(self, 0);
}
