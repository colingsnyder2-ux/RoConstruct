// =============================================================================
// Vector3__AutoRecover_00518650.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__AutoRecover_00518650.cpp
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

#include <stdlib.h>
#include <math.h>

// The original object was built with /fp:fast; reproduce that at function scope.
#pragma float_control(precise, off, push)

// INFERRED: local stand-in for G3D::Vector3 (12 bytes, returned via hidden pointer).
struct FnVec3 {
    float x, y, z;
};

// G3D uniformRandom(-1, 1)
static inline float fnUniformRandom(float low, float high)
{
    return (rand() * (high - low) / (float)RAND_MAX) + low;
}

// G3D Vector3::random(): rejection-sample inside the unit sphere, then unitize.
// INFERRED: exported symbol name per the convention; hidden-pointer return written as an explicit pointer.
extern "C" FnVec3* fn_00518650(FnVec3* result)
{
    result->x = 0.0f;
    result->y = 0.0f;
    result->z = 0.0f;
    do {
        // Arguments are evaluated right to left: the first rand() call feeds z.
        float z = fnUniformRandom(-1.0f, 1.0f);
        float y = fnUniformRandom(-1.0f, 1.0f);
        float x = fnUniformRandom(-1.0f, 1.0f);
        result->x = x;
        result->y = y;
        result->z = z;
    } while (result->x * result->x + result->y * result->y + result->z * result->z >= 1.0f);

    float fMagnitude = (float)sqrt((double)(result->x * result->x + result->y * result->y + result->z * result->z));
    if (fMagnitude > 1e-06f) {
        float fInv = 1.0f / fMagnitude;
        result->x *= fInv;
        result->y *= fInv;
        result->z *= fInv;
    }
    return result;
}

#pragma float_control(pop)
