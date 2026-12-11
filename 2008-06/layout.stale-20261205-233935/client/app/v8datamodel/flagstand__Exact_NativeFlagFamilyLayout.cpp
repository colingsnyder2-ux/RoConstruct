// =============================================================================
// flagstand__Exact_NativeFlagFamilyLayout.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/flagstand__Exact_NativeFlagFamilyLayout.cpp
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

#include <stddef.h>
#include "v8datamodel/FlagStand.h"

struct NativeFlagFamilyLayout
{
	static size_t teamColorAfterConnection()
	{
		return offsetof(RBX::FlagStand, teamColor) - offsetof(RBX::FlagStand, standTouched);
	}
	static size_t connectionSize() { return sizeof(boost::signals::scoped_connection); }
#ifdef NATIVE_FLAGSTAND_LAYOUT
	typedef char StandTouched[offsetof(RBX::FlagStand, standTouched) == 0x3e8 ? 1 : -1];
	typedef char TeamColor[offsetof(RBX::FlagStand, teamColor) == 0x3fc ? 1 : -1];
	typedef char Size[sizeof(RBX::FlagStand) == 0x41c ? 1 : -1];
#endif
};

size_t nativeFlagStandTeamColorAfterConnection() { return NativeFlagFamilyLayout::teamColorAfterConnection(); }
size_t nativeFlagStandConnectionSize() { return NativeFlagFamilyLayout::connectionSize(); }
size_t nativeFlagStandBrickColorSize() { return sizeof(RBX::BrickColor); }
