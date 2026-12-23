// =============================================================================
// ClassStaticsHumanoid.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/ClassStaticsHumanoid.cpp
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

// (the 12th row there is other data). INFERRED row count: rows 0..10 are state transitions, row 11 ends with a float.
#include "humanoid/HumanoidState.h"

namespace RBX
{
	namespace HUMAN
	{
		const int HumanoidState::transitionTable[][18] = {
			{11, 13, 13, 13, 10, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 1, 13, 1},
			{11, 13, 13, 13, 10, 13, 13, 6, 13, 13, 13, 13, 13, 13, 13, 13, 13, 2},
			{11, 13, 13, 13, 10, 13, 0, 13, 13, 13, 3, 13, 13, 13, 3, 3, 13, 3},
			{11, 13, 13, 13, 10, 13, 0, 13, 13, 13, 13, 5, 13, 13, 13, 13, 13, 4},
			{11, 13, 13, 13, 10, 13, 0, 13, 9, 13, 13, 6, 13, 13, 13, 13, 13, 5},
			{11, 13, 13, 13, 10, 13, 0, 13, 9, 13, 3, 13, 13, 13, 13, 6, 13, 6},
			{11, 2, 13, 13, 10, 13, 0, 13, 9, 13, 3, 13, 13, 13, 13, 7, 13, 7},
			{11, 2, 8, 13, 10, 13, 13, 13, 9, 13, 3, 13, 6, 13, 13, 13, 6, 8},
			{11, 2, 13, 6, 10, 13, 13, 13, 9, 13, 3, 13, 6, 13, 13, 13, 6, 9},
			{11, 2, 13, 13, 10, 13, 0, 13, 13, 6, 9, 9, 13, 13, 13, 13, 13, 10},
			{11, 2, 13, 13, 13, 6, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 11}};
	}
}
