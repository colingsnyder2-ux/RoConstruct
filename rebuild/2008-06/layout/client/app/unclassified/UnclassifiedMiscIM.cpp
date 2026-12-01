// =============================================================================
// AutoRecover_004e85f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e85f0.cpp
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

#include <intrin.h>

// INFERRED: layout from the disassembly. Only the touched offsets are modeled.
struct SpCountedBase {
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long useCount;
    long weakCount;
};

struct ViewNewDerived {
    void* vtbl;
    char pad0[0xdc - 4];
    SpCountedBase* pn;
    char connB[0x14];
    char connA[0x14];
};

extern "C" void __fastcall fn_005954b0(void* self, int unusedEdx); // boost::signals::scoped_connection::~scoped_connection
extern "C" void __fastcall fn_004e8250(void* self, int unusedEdx); // RBX::ViewNew::PartChunk::~PartChunk
extern "C" char g_00826f2c[]; // INFERRED: derived-class vtable

extern "C" void __fastcall fn_004e85f0(ViewNewDerived* self, int unusedEdx)
{
    // INFERRED: SEH unwind (states 2..0) comes from member dtors in the original; modeled as plain calls.
    self->vtbl = g_00826f2c;
    fn_005954b0(self->connA, 0);
    fn_005954b0(self->connB, 0);

    SpCountedBase* p = self->pn;
    if (p) {
        if (_InterlockedDecrement(&p->useCount) == 0) {
            p->dispose();
            if (_InterlockedDecrement(&p->weakCount) == 0)
                p->destroy();
        }
    }
    fn_004e8250(self, 0);
}
