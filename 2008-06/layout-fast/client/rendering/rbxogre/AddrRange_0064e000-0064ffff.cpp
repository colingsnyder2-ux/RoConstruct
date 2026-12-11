// =============================================================================
// AutoRecover_0064fa80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/AddrRange_0064e000-0064ffff.cpp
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

#include <locale>

// INFERRED: use_facet<ctype<char>> instance, cdecl, locale ref in, facet out.
extern "C" const std::ctype<char>& fn_0064f910(const std::locale& loc);

extern "C" char* fn_0064fa80(const char* first, const char* last, char* dest, const std::locale& loc)
{
    if (first != last) {
        do {
            char c = *first;
            *dest = fn_0064f910(loc).tolower(c);
            ++first;
            ++dest;
        } while (first != last);
        return dest;
    }
    return dest;
}
