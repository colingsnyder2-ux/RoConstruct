// =============================================================================
// BrowserViewExternalGetApp.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/BrowserViewExternalGetApp.cpp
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
#include "CBrowserViewExternal.h"

extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);
extern const CLSID browserAppClass = {0xeec6b245, 0x01be, 0x4a51, {0x92, 0xba, 0x2a, 0xfd, 0xaf, 0x97, 0x58, 0x1b}};
extern const IID browserAppInterface = {0x54f58168, 0x734e, 0x4379, {0xb1, 0x98, 0x64, 0xb0, 0x82, 0x6a, 0x00, 0x2e}};
extern const CLSID browserExternalErrorContext = {0x70ebd57e, 0xfd0d, 0x4032, {0xb0, 0x90, 0x92, 0x44, 0xaa, 0x7d, 0xed, 0x6e}};

STDMETHODIMP CBrowserViewExternal::GetApp(IDispatch** result)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    CComPtr<IDispatch> app;
    HRESULT hr = CoCreateInstance(browserAppClass, NULL, CLSCTX_ALL, browserAppInterface, reinterpret_cast<void**>(&app));
    if (hr != S_OK) {
        CString message;
        message.Format("IBrowserViewExternal::GetApp-0x%X", hr);
        return reportWorkspaceSiteError(browserExternalErrorContext, static_cast<LPCSTR>(message), hr);
    }
    CComPtr<IDispatch> copy(app);
    return copy.CopyTo(result);
}
