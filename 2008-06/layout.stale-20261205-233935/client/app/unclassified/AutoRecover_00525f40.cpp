// =============================================================================
// AutoRecover_00525f40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00525f40.cpp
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

#include <math.h>

// INFERRED: the original was built with /fp:fast semantics (inline fsqrt, no float spills),
// but the fixed flag line has no /fp:fast, so request it for this translation unit.
#pragma float_control(precise, off)

// INFERRED: minimal local G3D::Vector3 / G3D::Line layout (no native header available).
namespace G3D
{

class Vector3 {
public:
    float x, y, z;
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    Vector3& operator=(const Vector3& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    float squaredMagnitude() const {
        return x * x + y * y + z * z;
    }

    Vector3 direction() const {
        const float lenSquared = squaredMagnitude();
        const float invSqrt = 1.0f / (float)sqrt((double)lenSquared);
        return Vector3(x * invSqrt, y * invSqrt, z * invSqrt);
    }
};

class Line {
protected:
    Vector3 _point;
    Vector3 _direction;

    Line(const Vector3& point, const Vector3& direction);

public:
    virtual ~Line();
};

Line::Line(const Vector3& point, const Vector3& direction) {
    _point = point;
    _direction = direction.direction();
}

}
