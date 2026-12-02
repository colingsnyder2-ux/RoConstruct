// =============================================================================
// Builder__ViewNewBevelMesh.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Builder__ViewNewBevelMesh.cpp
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

#include "ViewNew/BevelMesh.h"

namespace RBX
{
	namespace ViewNew
	{
		void BevelMesh::Builder::build(Purpose purpose)
		{
			LevelBuilder::build(purpose);
			if (bevel > 0.0f)
			{
				appendQuadFromIndexArray( 0,  3,  5,  4);
				appendQuadFromIndexArray( 4,  7,  8, 11);
				appendQuadFromIndexArray(11, 10,  1,  0);
				appendQuadFromIndexArray( 7,  6, 12, 15);
				appendQuadFromIndexArray(16, 19, 10,  9);
				appendQuadFromIndexArray( 3,  2, 21, 20);
				appendQuadFromIndexArray(19, 18,  2,  1);
				appendQuadFromIndexArray( 6,  5, 20, 23);
				appendQuadFromIndexArray(15, 14,  9,  8);
				appendQuadFromIndexArray(14, 13, 17, 16);
				appendQuadFromIndexArray(18, 17, 22, 21);
				appendQuadFromIndexArray(23, 22, 13, 12);
				appendQuadFromIndexArray( 0,  4, 11);
				appendQuadFromIndexArray( 5,  3, 20);
				appendQuadFromIndexArray( 1, 10, 19);
				appendQuadFromIndexArray( 2, 18, 21);
				appendQuadFromIndexArray(15,  8,  7);
				appendQuadFromIndexArray(12,  6, 23);
				appendQuadFromIndexArray(14, 16,  9);
				appendQuadFromIndexArray(13, 22, 17);
			}
		}
	}
}
