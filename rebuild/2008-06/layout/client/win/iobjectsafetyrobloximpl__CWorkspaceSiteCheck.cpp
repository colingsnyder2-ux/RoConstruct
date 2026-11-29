// =============================================================================
// iobjectsafetyrobloximpl__CWorkspaceSiteCheck.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/iobjectsafetyrobloximpl__CWorkspaceSiteCheck.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <afxwin.h>
#include "CWorkspace.h"

HRESULT validateWorkspaceSiteZone(const wchar_t*, DWORD);
HRESULT reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);
extern const CLSID workspaceSiteErrorContext;

template<class T, DWORD Supported>
HRESULT IObjectSafetyRobloxImpl<T, Supported>::checkSite()
{
    T* owner = static_cast<T*>(this);
    ATL::CComPtr<IUnknown> site;
    if (owner->GetSite(IID_IUnknown, reinterpret_cast<void**>(&site)) == S_OK && site) {
        ATL::CComBSTR url;
        DWORD zone;
        HRESULT result = owner->getSiteUrl(url, zone);
        if (result) return reportWorkspaceSiteError(workspaceSiteErrorContext, "Failed to get SiteUrl", result);
        result = validateWorkspaceSiteZone(url, zone);
        if (result) {
            CString message;
            { message.Format("Untrusted Site: %s", CString(url)); }
            const char* (CString::*convert)() const = &CString::operator const char*;
            return reportWorkspaceSiteError(workspaceSiteErrorContext, (message.*convert)(), result);
        }
    }
    return S_OK;
}

template HRESULT IObjectSafetyRobloxImpl<CWorkspace, 1>::checkSite();
