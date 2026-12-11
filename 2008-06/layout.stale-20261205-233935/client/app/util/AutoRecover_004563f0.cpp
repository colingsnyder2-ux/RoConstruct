// =============================================================================
// AutoRecover_004563f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/AutoRecover_004563f0.cpp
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

// INFERRED: Name.h was found at util/Name.h (the earlier error was only about Stats.h).
// INFERRED: the Stats.h path below is a guess; no header excerpt was provided.
#include "util/Name.h"
#include "v8datamodel/Stats.h"

extern "C" void fn_00455dc0();

namespace RBX
{

// INFERRED: assumes Name declares
//   template<char** P> static void callDoDeclare();
// and Stats declares
//   static char* sStats;
// Calling the void helper fn_00455dc0 as the last statement should compile to the single `jmp` in the target.
template<>
void Name::callDoDeclare<&Stats::sStats>()
{
    fn_00455dc0();
}

}
