// =============================================================================
// Math__Inferred_005dd820.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/AddrRange_005dc000-005ddfff.cpp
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

// INFERRED: sub_005dd820 (placeholder name for 005dd820 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"
#include "../../../../../../tools/rbxgs/Client/App/include/util/Math.h"

namespace RBX
{

inline bool sub_isDenormal(float value)
{
	unsigned int bits = *reinterpret_cast<unsigned int*>(&value);
	return (bits & 0x7f800000u) == 0 &&
	       (bits & 0x007fffffu) != 0;
}

#pragma float_control(precise, off, push)

int __cdecl sub_005dd820(float value)
{
	if (Math::isNanInfDenorm(value) || sub_isDenormal(value))
		return 1;
	return 0;
}

#pragma float_control(pop)

}
