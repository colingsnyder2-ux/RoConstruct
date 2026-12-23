// =============================================================================
// Name_doDeclare_sStats.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Name_doDeclare_sStats.cpp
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

#include "util/Name.h"

namespace RBX
{
    struct Stats {
        static char* sStats; // INFERRED: template argument from the mangled name
    };

    // INFERRED: Name::doDeclare is a private static member template declared in Name.h as
    // template<char** K> static const Name& doDeclare();
    // The disassembly passes a constant string and -1 to Name::declare, so it is specialized here.
    template<>
    const Name& Name::doDeclare<&Stats::sStats>()
    {
        // INFERRED: the string literal at 0x950c64 is not readable here; "Stats" is a guess.
        static const Name& name = Name::declare("Stats", -1);
        return name;
    }
}
