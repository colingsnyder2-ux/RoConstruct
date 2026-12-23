// =============================================================================
// LDrawStringCompare.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/LDrawStringCompare.cpp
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
#include <cctype>

int stringCompareNoCase(const std::string& left, const std::string& right)
{
    std::string::const_iterator a = left.begin();
    std::string::const_iterator b = right.begin();
    while (a != left.end() && b != right.end()) {
        if (::toupper(*a) != ::toupper(*b))
            return ::toupper(*a) < ::toupper(*b) ? -1 : 1;
        ++a;
        ++b;
    }
    unsigned int leftSize = left.size(), rightSize = right.size();
    if (leftSize == rightSize) return 0;
    return leftSize < rightSize ? -1 : 1;
}
