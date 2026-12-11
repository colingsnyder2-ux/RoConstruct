// =============================================================================
// Workspace__CWorkspaceSave.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/Workspace__CWorkspaceSave.cpp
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
#include <fstream>
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "v8xml/XmlElement.h"

extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);
extern const CLSID workspaceSiteErrorContext;

HRESULT __stdcall CWorkspace::SaveToFile(BSTR path) {
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    try {
        std::ofstream stream;
        stream.open(CStringA(path), std::ios::out | std::ios::binary);
        RBX::DataModel::Lock lock(dataModel);
        return write(writeXmlModel().get(), stream);
    } catch (const std::exception& e) {
        return reportWorkspaceSiteError(workspaceSiteErrorContext, e.what(), 0);
    }
}

HRESULT __stdcall CWorkspace::SaveSelectionToFile(BSTR path) {
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    std::ofstream stream;
    stream.open(CStringA(path), std::ios::out | std::ios::binary);
    RBX::DataModel::Lock lock(dataModel);
    write(writeXmlSelection().get(), stream);
    return S_OK;
}
