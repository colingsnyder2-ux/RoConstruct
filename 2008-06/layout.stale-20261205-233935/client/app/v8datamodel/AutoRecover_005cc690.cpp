// =============================================================================
// AutoRecover_005cc690.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AutoRecover_005cc690.cpp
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

#include "v8datamodel/Camera.h"
#include "util/Math.h"

// INFERRED: Camera::setHeadingElevationDistance(float heading, float elevation, float distance).
// Members of RBX::Camera accessed by verified offset (+0x174 cameraGoal, +0x1a4 cameraFocus.rotation,
// +0x1c8 cameraFocus.translation, +0x1e4 cameraExternallyAdjusted).
extern "C" void __fastcall fn_005cc690(char* self, int unusedEdx, float heading, float elevation, float distance)
{
    RBX::Math::setHeadingElevation(*reinterpret_cast<G3D::CoordinateFrame*>(self + 0x174), heading, elevation);
    *reinterpret_cast<G3D::Matrix3*>(self + 0x1a4) = reinterpret_cast<G3D::CoordinateFrame*>(self + 0x174)->rotation;

    reinterpret_cast<G3D::CoordinateFrame*>(self + 0x174)->translation =
        *reinterpret_cast<G3D::Vector3*>(self + 0x1c8) -
        (reinterpret_cast<G3D::CoordinateFrame*>(self + 0x174)->rotation.getColumn(2) * G3D::CoordinateFrame::zLookDirection) * distance;
    *reinterpret_cast<bool*>(self + 0x1e4) = true;
}
