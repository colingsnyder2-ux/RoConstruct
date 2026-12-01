// =============================================================================
// AutoRecover_0045af20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045af20.cpp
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

#include <string>
#include <windows.h>
#include <shlobj.h>

// INFERRED: hidden return slot in [esp+0x120] is a std::string NRVO result; arg 2 is the CSIDL.
extern "C" std::string fn_0045af20(int csidl)
{
    std::string result;
    LPITEMIDLIST pidl;
    char path[MAX_PATH];
    if (SUCCEEDED(SHGetSpecialFolderLocation(0, csidl, &pidl)) &&
        SHGetPathFromIDListA(pidl, path))
        result = path;
    return result;
}
