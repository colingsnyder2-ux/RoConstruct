// =============================================================================
// AutoRecover_00401f50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00401f50.cpp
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

// INFERRED: body of ATL::CRegParser::ChToByte (atl-8.0 atl.cpp), emitted
// directly under the fixed fn_<address> C-linkage name.
extern "C" unsigned char fn_00401f50(const char ch)
{
    switch (ch) {
    case '0': case '1': case '2': case '3': case '4':
    case '5': case '6': case '7': case '8': case '9':
        return (unsigned char)(ch - '0');
    case 'A': case 'B': case 'C':
    case 'D': case 'E': case 'F':
        return (unsigned char)(10 + (ch - 'A'));
    case 'a': case 'b': case 'c':
    case 'd': case 'e': case 'f':
        return (unsigned char)(10 + (ch - 'a'));
    default:
        // ATLASSERT(FALSE) compiled out in release
        return 0;
    }
}
