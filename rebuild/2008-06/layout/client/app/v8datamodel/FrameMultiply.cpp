// =============================================================================
// FrameMultiply.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/FrameMultiply.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the original translation unit saw Matrix3::_mul (a direct call to the out-of-line static, no operator* wrapper);
#include <vector>
#include <string>
#include <map>
#include <set>
#include <list>
#include <algorithm>
#include <sstream>
#include <iostream>
#define private public
#include "v8kernel/Link.h"
#include "v8kernel/Body2008.h"
#undef private

namespace RBX
{
	void recoveredFrameMultiply(const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out) {
		G3D::Matrix3::_mul(A.rotation,B.rotation,out.rotation);
		out.translation = A.pointToWorldSpace(B.translation);
	}
}
