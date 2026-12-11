// =============================================================================
// color4__AutoRecover_007baf50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/color4__AutoRecover_007baf50.cpp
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

#include "G3D/g3dmath.h"

// INFERRED: G3D Vector4::operator/=(float) - multiplies by 1/k, or sets all components to (float)G3D::inf() when k == 0.
extern "C" float* __fastcall fn_007baf50(float* self, int unusedEdx, float k)
{
    if (k != 0.0f) {
        float r = 1.0f / k;
        self[0] *= r;
        self[1] *= r;
        self[2] *= r;
        self[3] *= r;
    } else {
        self[0] = (float)G3D::inf();
        self[1] = (float)G3D::inf();
        self[2] = (float)G3D::inf();
        self[3] = (float)G3D::inf();
    }
    return self;
}
