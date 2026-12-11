// =============================================================================
// quaternion__Quaternion_maxComponent_006689b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/quaternion__Quaternion_maxComponent_006689b0.cpp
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

// INFERRED: returns the largest of |x|, |y|, |z|, |w|; body derived from the 2008-06 binary.
#include "util/Quaternion.h"

#include <math.h>
#include <algorithm>

namespace RBX
{
	float Quaternion::maxComponent() const
	{
		return std::max(std::max(fabs(x), fabs(y)), std::max(fabs(z), fabs(w)));
	}
}
