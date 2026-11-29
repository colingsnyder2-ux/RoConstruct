// =============================================================================
// AutoRecover_004021d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004021d0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <windows.h>

// INFERRED: no CRegParser header was available, so the ATL member
// CRegParser::HasSubKeys(HKEY) is defined as an extern "C" fastcall function
// with the object pointer first and a dummy edx argument.
extern "C" BOOL __fastcall fn_004021d0(void* self, int unusedEdx, HKEY hkey)
{
    DWORD dwSubKeys = 0;
    LONG lRes = RegQueryInfoKeyA(hkey, NULL, NULL, NULL, &dwSubKeys,
                                 NULL, NULL, NULL, NULL, NULL, NULL, NULL);
    if (lRes != ERROR_SUCCESS)
        return FALSE;
    return dwSubKeys > 0;
}
