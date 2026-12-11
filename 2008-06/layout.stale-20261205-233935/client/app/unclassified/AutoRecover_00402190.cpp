// =============================================================================
// AutoRecover_00402190.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00402190.cpp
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

#include <windows.h>

// INFERRED: table of 12 key-name strings at 0x80add8 (ATL CRegParser never-delete list)
extern "C" const char* const g_0080add8[12];

// INFERRED: ATL CRegParser::CanForceRemoveKey shape; returns 0 on match, 1 otherwise
extern "C" int __stdcall fn_00402190(const char* lpszKey)
{
    for (int i = 0; i < 12; i++)
    {
        if (!lstrcmpiA(lpszKey, g_0080add8[i]))
            return 0;
    }
    return 1;
}
