// =============================================================================
// StdPair_int_string_copy.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/libraries/crt/StdPair_int_string_copy.cpp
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

#include <string>
#include <utility>

typedef std::pair<int, std::string> Local_00550f60_Pair;

extern "C" Local_00550f60_Pair* __fastcall fn_00550f60(Local_00550f60_Pair* self, int unusedEdx, const Local_00550f60_Pair* other)
{
    Local_00550f60_Pair* volatile p = self;
    const Local_00550f60_Pair* volatile& q = *(const Local_00550f60_Pair* volatile*)&other;
    p->first = q->first;
    const std::string& s = q->second;
    p->second.std::basic_string<char>::basic_string(s);
    return p;
}
