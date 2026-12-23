// =============================================================================
// G3DSkySetNumStars.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/G3DSkySetNumStars.cpp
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

// G3D::Sky::setNumStars(int) 007b45e0: not in the 6.09 source (exe G3D is later). INFERRED from the asm: resize star (+0x38) and
#include <GLG3D/Sky.h>
#include <G3D/g3dmath.h>
#include <G3D/Vector3.h>
#include <G3D/Vector4.h>

namespace G3D
{
	void Sky::setNumStars(int n)
	{
		if (n != star.size())
		{
			star.resize(n);
			starIntensity.resize(n);
			for (int i = star.size() - 1; i >= 0; --i)
			{
				star[i] = Vector4(Vector3::random(), 0.0f);
				float u = uniformRandom();
				starIntensity[i] = square(u) + .1f;
			}
		}
	}
}
