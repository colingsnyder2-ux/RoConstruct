// =============================================================================
// Math__MathTiltMatrices.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/Math__MathTiltMatrices.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/Math.h"

namespace RBX
{
const G3D::Matrix3 Math::matrixTiltQuadrant(int quadrant)
{
    switch (quadrant) {
    case 0: return G3D::Matrix3(1, 0, 0, 0, 0, -1, 0, 1, 0);
    case 1: return matrixTiltZ();
    case 2: return G3D::Matrix3(1, 0, 0, 0, 0, 1, 0, -1, 0);
    case 3: return matrixTiltNegativeZ();
    default: return G3D::Matrix3::identity();
    }
}
}
