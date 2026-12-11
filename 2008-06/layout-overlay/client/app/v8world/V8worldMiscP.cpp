// =============================================================================
// ContactManager__Inferred_00659370.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/ContactManager__Inferred_00659370.cpp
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

// INFERRED: sub_00659370 (placeholder name for 00659370 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <v8world/SpatialHash.h>
#include <utility>
#include "util/Name.h"

namespace RBX
{

std::pair<Vector3int32, Vector3int32> __cdecl sub_00659370(int fromLevel, int toLevel, const std::pair<Vector3int32, Vector3int32>& source)
{
	int shift = toLevel - fromLevel;

	Vector3int32 second;
	second.x = source.second.x >> shift;
	second.y = source.second.y >> shift;
	second.z = source.second.z >> shift;

	Vector3int32 first;
	first.x = source.first.x >> shift;
	first.y = source.first.y >> shift;
	first.z = source.first.z >> shift;

	return std::pair<Vector3int32, Vector3int32>(first, second);
}

}
