// =============================================================================
// AutoRecover_0055f6a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0055f6a0.cpp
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

// INFERRED: boost::function-style object; vtable-like struct whose first slot is the clone/manager call.
struct FnVtable {
    void (*manager)(const void* in, void* out, int op);
};

struct FnObj {
    int tag;
    int pad4;
    const FnVtable* vtable;
    int padC;
    char buf[16];

    FnObj(const FnObj& o) {
        tag = o.tag;
        vtable = 0;
        if (o.vtable) {
            vtable = o.vtable;
            o.vtable->manager(o.buf, buf, 0);
        }
    }
};

extern "C" void fn_0055f6a0(void* dest, const FnObj* src)
{
    // INFERRED: placement-new copy construct (SEH state saves dest for unwinding)
    ::new (dest) FnObj(*src);
}
