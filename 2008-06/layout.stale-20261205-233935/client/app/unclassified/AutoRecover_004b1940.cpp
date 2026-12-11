// =============================================================================
// AutoRecover_004b1940.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004b1940.cpp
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

#include <new>

// INFERRED: the layout below is reconstructed from the disassembly only.
// The source object starts with a pointer to a manager whose first dword is a
// cdecl function pointer. The clone op is guessed to be 0.
struct FnManager {
    void (__cdecl *manage)(void* in, void* out, int op);
};

struct FnSource {
    FnManager* mgr;   // +0
    int pad;          // +4
    char buf[1];      // +8 (inline functor storage)
};

// INFERRED: a boost::function-like copy constructor with a vtable at +0.
struct FnHolder {
    virtual ~FnHolder() {}
    int unused;          // +4 (left uninitialised)
    FnManager* mgr;      // +8
    int pad;             // +0xc
    char buf[16];        // +0x10

    explicit FnHolder(FnSource* src) {
        mgr = 0;
        if (src->mgr != 0) {
            mgr = src->mgr;
            src->mgr->manage(src->buf, buf, 0);
        }
    }
};

extern "C" FnHolder* __fastcall fn_004b1940(FnHolder* self, int unusedEdx, FnSource* src)
{
    return new (self) FnHolder(src);
}
