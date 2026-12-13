// =============================================================================
// AutoRecover_00469fa0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/AddrRange_00468000-00469fff.cpp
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

// INFERRED: G3D/Vector2.h already defines Vector2::clamp inline, which caused C2084.
// So this file uses a minimal local layout-compatible Vector2 (float x, y) in
// namespace G3D, and defines the out-of-line member with the same mangled name.
// INFERRED: the original was built with /fp:fast (no temporary float stores), so the
// pragma below reproduces that under the given flags.

#pragma float_control(precise, off)

namespace G3D
{

class Vector2 {
public:
    float x;
    float y;

    Vector2() {}
    Vector2(float _x, float _y) : x(_x), y(_y) {}

    Vector2 clamp(const Vector2& lo, const Vector2& hi) const;
};

static inline float clampf(float val, float low, float hi) {
    if (val <= low) {
        return low;
    } else if (val >= hi) {
        return hi;
    } else {
        return val;
    }
}

Vector2 Vector2::clamp(const Vector2& lo, const Vector2& hi) const {
    return Vector2(clampf(x, lo.x, hi.x), clampf(y, lo.y, hi.y));
}

}
