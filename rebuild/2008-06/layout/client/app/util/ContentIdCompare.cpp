// =============================================================================
// ContentIdCompare.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/ContentIdCompare.cpp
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

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "util/ContentProvider.h"

namespace RBX
{

	bool operator!=(const ContentId& a, const ContentId& b)
	{
		return a.toString() != b.toString();
	}

	// INFERRED: no exe function exists for ContentId operator== (the neighbours < 0055bd50 and != 0055bd60 are the only out-of-line
	bool operator==(const ContentId& a, const ContentId& b)
	{
		return a.toString() == b.toString();
	}
}
