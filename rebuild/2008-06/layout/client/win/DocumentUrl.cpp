// =============================================================================
// DHTMLWindow__DocumentUrl.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/DHTMLWindow__DocumentUrl.cpp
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

#include <afxwin.h>
#include <atlbase.h>
#include <stdexcept>
#include "CRobloxDoc.h"
#include "CWorkspace.h"
#include "util/FileSystem.h"

static CString copyDocument(CRobloxDoc* doc, const char* suffix)
{
    CString result;
    GetShortPathNameA(RBX::FileSystem::getUserAppDataDirectory(true, "Test").c_str(), result.GetBuffer(MAX_PATH), MAX_PATH);
    result.ReleaseBuffer();
    result += suffix;
    result += ".rbxl";
    if (doc->workspace->SaveToFile(ATL::CComBSTR(result)) != S_OK)
        throw std::runtime_error("Failed to copy document");
    return result;
}

// Linkage bridge only. The original static helper is emitted once authentic callers join it.
CString documentUrl(CRobloxDoc* doc, const char* suffix)
{
    return copyDocument(doc, suffix);
}
