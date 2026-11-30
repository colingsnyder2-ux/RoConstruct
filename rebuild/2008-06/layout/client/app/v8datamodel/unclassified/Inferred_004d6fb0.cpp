// =============================================================================
// Inferred_004d6fb0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/unclassified/Inferred_004d6fb0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: sub_004d6fb0 (placeholder name for 004d6fb0 from the identity tier): returns the translation of the camera focus frame; body byte-proved
#include "v8datamodel/Camera.h"
namespace RBX
{
G3D::Vector3 Camera::sub_004d6fb0() const
{
	return G3D::Vector3(cameraFocus.translation.x, cameraFocus.translation.y, cameraFocus.translation.z);
}
}
