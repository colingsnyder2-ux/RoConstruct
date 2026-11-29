// =============================================================================
// glcaps__LDrawStringCompare.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/glcaps__LDrawStringCompare.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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
