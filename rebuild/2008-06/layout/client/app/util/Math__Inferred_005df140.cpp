// =============================================================================
// Math__Inferred_005df140.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/Math__Inferred_005df140.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "G3D/Matrix3.h"
#include "AppUnit49C_2008/Streaming2008.h"
#include "util/Name.h"

struct Matrix3;

void __cdecl rotate(::Matrix3& matrix, float angle)
{
	G3D::Matrix3& m = reinterpret_cast<G3D::Matrix3&>(matrix);
	G3D::Matrix3 r = G3D::Matrix3::fromAxisAngle(G3D::Vector3::unitY(), angle);
	m = r * m;
}
