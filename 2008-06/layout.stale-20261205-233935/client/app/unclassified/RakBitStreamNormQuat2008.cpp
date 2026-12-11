// =============================================================================
// RakBitStreamNormQuat2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/RakBitStreamNormQuat2008.cpp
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

#include "BitStream.h"
#include <math.h>

namespace RakNet
{
	template<>
	bool BitStream::ReadNormQuat<float>(float &w, float &x, float &y, float &z)
	{
		bool cwNeg, cxNeg, cyNeg, czNeg;
		unsigned short cx,cy,cz;
		Read(cwNeg);
		Read(cxNeg);
		Read(cyNeg);
		Read(czNeg);
		Read(cx);
		Read(cy);
		if (!Read(cz))
			return false;

		x = cxNeg ? (float)-(cx/65535.0) : (float)(cx/65535.0);
		y = cyNeg ? (float)-(cy/65535.0) : (float)(cy/65535.0);
		z = czNeg ? (float)-(cz/65535.0) : (float)(cz/65535.0);
		float difference = 1.0 - x*x - y*y - z*z;
		if (difference < 0.0f)
			difference=0.0f;
		w = (float)(sqrt(difference));
		if (cwNeg)
			w=-w;
		return true;
	}
}
