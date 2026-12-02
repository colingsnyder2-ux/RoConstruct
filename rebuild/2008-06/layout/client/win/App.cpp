// =============================================================================
// App.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/App.cpp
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

// App COM registration and recovered methods, inactive pending ABI and provider proof.
#include <afx.h>
#include "CApp2008.h"
#include "CRobloxApp.h"
#include "ErrorUploaderState.h"
#include "v8datamodel/DebugSettings.h"

extern CRobloxApp theApp;

STDMETHODIMP CApp::LaunchIDE()
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    return static_cast<CRobloxApp*>(AfxGetApp())->initializeFramework(false) ? S_OK : E_FAIL;
}

STDMETHODIMP CApp::get_ErrorReporting(ERROR_REPORTING* value)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    *value = static_cast<ERROR_REPORTING>(RBX::DebugSettings::singleton().errorReporting);
    return S_OK;
}

STDMETHODIMP CApp::get_HasErrorFiles(VARIANT_BOOL* value)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    *value = theApp.logManager.hasCrashLogs() ? VARIANT_TRUE : VARIANT_FALSE;
    return S_OK;
}

// 004061e0 (registry placeholder func_004061e0, 120 B): openrbx FUN_00407300 shape.
bool CApp::hasErrorFiles()
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    return theApp.logManager.hasCrashLogs();
}

STDMETHODIMP CApp::DeleteErrorFiles()
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    theApp.logManager.archiveCrashLogs();
    return S_OK;
}

STDMETHODIMP CApp::get_IsUploadingErrorFiles(VARIANT_BOOL* value)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    *value = theApp.errorUploader->IsUploading() ? VARIANT_TRUE : VARIANT_FALSE;
    return S_OK;
}

STDMETHODIMP CApp::get_Version(BSTR* value)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    CComBSTR version(static_cast<CRobloxApp*>(AfxGetApp())->version.c_str());
    return version.CopyTo(value);
}

void CApp::uploadErrorFiles(const char* url)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    theApp.errorUploader->Upload(url, false);
}

STDMETHODIMP CApp::SendErrorFiles(BSTR url)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    uploadErrorFiles(CString(url));
    return S_OK;
}

namespace RBX
{
    // INFERRED: defined in ImageContentRegistration.cpp (0055fa70, free function in namespace RBX, cdecl); no native
    // header declares it.
    void clearFileCache();
}

// 00406260 (registry placeholder func_00406260, 64 B, ret 4): openrbx CApp::ClearFileCache shape; the 2008 client
// calls the free function RBX::clearFileCache 0055fa70 instead of ContentProvider::singleton().clearFileCache().
STDMETHODIMP CApp::ClearFileCache()
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    RBX::clearFileCache();
    return S_OK;
}

OBJECT_ENTRY_AUTO(CLSID_App, CApp)

// Workspace COM object map entry, inactive pending object-map and provider selection proof.
#include "CWorkspace.h"

OBJECT_ENTRY_AUTO(CLSID_Workspace, CWorkspace)
