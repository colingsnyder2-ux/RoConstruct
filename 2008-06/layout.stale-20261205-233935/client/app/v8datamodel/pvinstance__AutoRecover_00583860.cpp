// =============================================================================
// pvinstance__AutoRecover_00583860.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/pvinstance__AutoRecover_00583860.cpp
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

// INFERRED: the vendor g3d-6.09 code was built with /fp:fast; the pragma below approximates it.
#pragma float_control(precise, off, push)

namespace {

struct Vector3 {
    float x, y, z;
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    // INFERRED: float-wise copy (the original copies via the FPU, not integer moves).
    Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}
    Vector3& operator=(const Vector3& v) { x = v.x; y = v.y; z = v.z; return *this; }

    // INFERRED: Vector3::zero() is inlined with its own static guard bit.
    static const Vector3& zero() {
        static const Vector3 v(0.0f, 0.0f, 0.0f);
        return v;
    }
};

struct AABB {
    Vector3 lo;
    Vector3 hi;
    AABB(const Vector3& l, const Vector3& h) : lo(l), hi(h) {}
};

}

// INFERRED: a static AABB built from two Vector3::zero() corners (24 bytes at 0x975550).
extern "C" const AABB* fn_00583860()
{
    static const AABB b(Vector3::zero(), Vector3::zero());
    return &b;
}

#pragma float_control(pop)
