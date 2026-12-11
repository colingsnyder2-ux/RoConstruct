// =============================================================================
// G3DVector3Subtract.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/G3DVector3Subtract.cpp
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

namespace G3D
{
class Vector3 {
public:
    float x, y, z;
    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    __declspec(noinline) Vector3 operator-(const Vector3&) const;
};

Vector3 Vector3::operator-(const Vector3& rkVector) const
{
    return Vector3(x - rkVector.x, y - rkVector.y, z - rkVector.z);
}

typedef Vector3 (Vector3::*VectorSubtract)(const Vector3&) const;
VectorSubtract keepVectorSubtract = &Vector3::operator-;
}
