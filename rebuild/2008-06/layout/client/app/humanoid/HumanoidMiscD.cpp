// =============================================================================
// AutoRecover_005dc2f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/AutoRecover_005dc2f0.cpp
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

// INFERRED: header choice follows the 2008 sibling (Humanoid2008.h, sizeof 0x22c); targetPoint at +0x1dc.
// INFERRED: PartInstance lives in v8datamodel (v8tree/PartInstance.h does not exist).
// INFERRED: Humanoid2008.h does not declare propTargetPoint; the code pushes the static descriptor at 0x97a4b0.
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/PartInstance.h"
#include <algorithm>
#include <cmath>

extern "C" char g_0097a4b0[];

namespace RBX
{
	// INFERRED: local stand-in for Math::taxiCabMagnitude (|x|+|y|+|z|), matches the fabs/faddp sequence.
	static inline float taxiCab(const G3D::Vector3& v)
	{
		return fabsf(v.x) + fabsf(v.y) + fabsf(v.z);
	}

	void Humanoid::setTargetPoint(const G3D::Vector3& value)
	{
		float tolerance = 1.0f;
		if (getTorso())
		{
			float torsoToTarget = taxiCab(getTorso()->getCoordinateFrame().translation - value);
			tolerance = std::max(2.0f, torsoToTarget) * 0.01f;
		}

		if (taxiCab(value - targetPoint) > tolerance)
		{
			targetPoint = value;
			raisePropertyChanged(*reinterpret_cast<const Reflection::PropertyDescriptor*>(g_0097a4b0));
		}
	}
}
