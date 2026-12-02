// =============================================================================
// AutoRecover_004e8550.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e8550.cpp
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

// INFERRED: layout from disassembly offsets only; no native header found.
extern "C" void __fastcall fn_005954b0(void* self, int unusedEdx); // scoped_connection::~scoped_connection
extern "C" void __fastcall fn_004e8250(void* self, int unusedEdx); // PartChunk::~PartChunk

struct ScopedConn {
    char pad[0x14];
    ~ScopedConn() { fn_005954b0(this, 0); }
};

// INFERRED: boost sp_counted_base (use count +4, weak count +8, vtbl[1]=dispose, vtbl[2]=destroy)
struct CountedBase {
    virtual void unused() {}
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long use;
    long weak;
};

struct SpPtr {
    void* px;
    CountedBase* pn;
    ~SpPtr() {
        if (pn && _InterlockedDecrement(&pn->use) == 0) {
            pn->dispose();
            if (_InterlockedDecrement(&pn->weak) == 0)
                pn->destroy();
        }
    }
};

struct PartChunkBase {
    virtual ~PartChunkBase() { fn_004e8250(this, 0); }
    char pad[0xdc - 4];
};

struct PartChunkDerived : PartChunkBase {
    SpPtr ptr;        // +0xdc
    ScopedConn connA; // +0xe0
    ScopedConn connB; // +0xf4
    virtual ~PartChunkDerived() {}
};

// Target body is the destructor above (vtable 0x826ef8); this extern "C" entry
// forwards for the fn_ naming convention.
extern "C" void __fastcall fn_004e8550(PartChunkDerived* self, int unusedEdx)
{
    self->~PartChunkDerived();
}
