// =============================================================================
// WorkspaceSiteError.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/WorkspaceSiteError.cpp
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

extern void __cdecl reportWorkspaceStatus(unsigned short, const char*);

namespace ATL
{
HRESULT __stdcall AtlReportError(REFCLSID, const char*, DWORD, const char*, REFIID, HRESULT);
}

extern const CLSID workspaceSiteErrorContext = {0xabb1fabf, 0xe42e, 0x45b8, {0x81, 0xb4, 0x39, 0xb1, 0xcf, 0x16, 0x01, 0x42}};

HRESULT __cdecl reportWorkspaceSiteError(REFCLSID context, const char* message, HRESULT result) {
    reportWorkspaceStatus(1, message);
    return ATL::AtlReportError(context, message, 0, NULL, IID_NULL, result);
}
