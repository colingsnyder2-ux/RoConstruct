// =============================================================================
// AutoRecover_004306c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004306c0.cpp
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

// INFERRED: the function takes no real arguments. The one stack dword is a hidden
// return slot (sret) for a shared_ptr-like value that is copied from a global.
// The two words are px and pn, and the refcount sits at pn+4 after the vptr.
struct SpCountedBase {
    void* vptr;
    volatile long use_count;
    volatile long weak_count;
};

struct SharedPtrLike {
    void* px;
    SpCountedBase* pn;

    SharedPtrLike(const SharedPtrLike& o) : px(o.px), pn(o.pn) {
        if (pn)
            _InterlockedIncrement(&pn->use_count);
    }
};

// INFERRED: global shared pointer at 0x96c25c (px) / 0x96c260 (pn)
extern "C" SharedPtrLike g_global_0096c25c;

extern "C" SharedPtrLike fn_004306c0()
{
    return g_global_0096c25c;
}
