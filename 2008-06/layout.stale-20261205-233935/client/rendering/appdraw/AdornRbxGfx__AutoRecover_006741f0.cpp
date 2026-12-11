// =============================================================================
// AdornRbxGfx__AutoRecover_006741f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/appdraw/AdornRbxGfx__AutoRecover_006741f0.cpp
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

namespace RBX
{
    class AdornRbxGfx;
}

// INFERRED: no header for AdornRbxGfx was provided, so the destructor body at 0x00673a90
extern "C" void __fastcall fn_00673a90(RBX::AdornRbxGfx* self, int unusedEdx);

// INFERRED: this is the compiler-generated scalar deleting destructor of RBX::AdornRbxGfx,
// so it is written as a plain function with the flags dword (bit 0 = also delete).
extern "C" RBX::AdornRbxGfx* __fastcall fn_006741f0(RBX::AdornRbxGfx* self, int unusedEdx, unsigned int flags)
{
    fn_00673a90(self, 0);
    if (flags & 1) {
        ::operator delete((void*)self);
    }
    return self;
}
