// =============================================================================
// AutoRecover_0053f9e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0053f9e0.cpp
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

#include "G3D/Vector3.h"

// INFERRED: cdecl helper taking Vector3*; threshold double at 0x82cef8 is unknown, 1e-5 guessed.
extern "C" bool fn_0053f9e0(const G3D::Vector3* v)
{
    if (!v->isFinite())
        return false;
    for (int i = 0; i < 3; ++i) {
        if (!(G3D::abs((double)(*v)[i]) > 1e-5))
            return false;
    }
    return true;
}
