// =============================================================================
// HitTest__MoveHandleRadius.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/appdraw/HitTest__MoveHandleRadius.cpp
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

#include <G3D/Vector3.h>
namespace RBX
{
float moveHandleRadius(const G3D::Vector3& origin, const G3D::Vector3& point) {
    float distance = (origin - point).magnitude();
    float radius = 0.5f;
    if (distance > 0.5f / (3.14f / 180.0f)) radius = distance * (3.14f / 180.0f);
    return radius;
}
}
