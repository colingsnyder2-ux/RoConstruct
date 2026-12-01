// =============================================================================
// AutoRecover_007f2640.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f2640.cpp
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

#include <limits>

// INFERRED: g3d's G3D::nan() returns a reference to a function-local static.
// Because every call yields the same address, the compiler can run all three
// guard checks first and then load the value once.
static inline const double& g3dNan()
{
    static double n = std::numeric_limits<double>::quiet_NaN();
    return n;
}

// INFERRED: Vector3 layout (three floats) with a float constructor.
struct NanVec3 {
    float x, y, z;
    NanVec3() {}
    NanVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

static NanVec3 g_nanVec;

// Compiler-generated dynamic initializer for the g3d static
// Vector3 nan constant: Vector3(nan(), nan(), nan()).
extern "C" void fn_007f2640()
{
    const double& a = g3dNan();
    const double& b = g3dNan();
    const double& c = g3dNan();
    g_nanVec.x = (float)a;
    g_nanVec.y = (float)b;
    g_nanVec.z = (float)c;
}
