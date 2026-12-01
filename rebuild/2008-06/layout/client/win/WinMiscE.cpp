// =============================================================================
// BrowserView__AppUnit410BrowserExternal.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/BrowserView__AppUnit410BrowserExternal.cpp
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

#define _ATL_APARTMENT_THREADED
#include <afxwin.h>
#include "CBrowserViewExternal.h"
#include "AppUnit410/BrowserViewExternalApp.h"

STDMETHODIMP CBrowserViewExternal::get_IsIDE(VARIANT_BOOL* result)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    *result = isIDE;
    return S_OK;
}

STDMETHODIMP CBrowserViewExternal::GetApp(IDispatch** result)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    ATL::CComPtr<IDispatch> app;
    HRESULT hr = ::CoCreateInstance(CLSID_App, NULL, CLSCTX_ALL, IID_IApp, (void**)&app);
    if (hr != S_OK)
    {
        CString message;
        message.Format("IBrowserViewExternal::GetApp-0x%X", hr);
        return reportWorkspaceSiteError(CLSID_BrowserViewExternal, message, hr);
    }
    ATL::CComPtr<IDispatch> dispatch(app);
    return dispatch.CopyTo(result);
}

template class ATL::IConnectionPointContainerImpl<CBrowserViewExternal>;
template class ATL::IConnectionPointImpl<CBrowserViewExternal, &__uuidof(_IBrowserViewExternalEvents),
                                         ATL::CComDynamicUnkArray>;
// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class ATL::IDispatchImpl<IBrowserViewExternal, &IID_IBrowserViewExternal, &LIBID_RobloxLib, 1, 0>;
template class ATL::CComObjectNoLock<CBrowserViewExternal>;
template class ATL::CComObject<CBrowserViewExternal>;
template class ATL::CComAggObject<CBrowserViewExternal>;
template class ATL::CComContainedObject<CBrowserViewExternal>;
template HRESULT WINAPI ATL::CComCreator<ATL::CComObject<CBrowserViewExternal> >::CreateInstance(void*, REFIID, LPVOID*);
template HRESULT WINAPI ATL::CComCreator<ATL::CComAggObject<CBrowserViewExternal> >::CreateInstance(void*, REFIID,
                                                                                                  LPVOID*);
template HRESULT WINAPI ATL::CComCreator2<ATL::CComCreator<ATL::CComObject<CBrowserViewExternal> >,
                                          ATL::CComCreator<ATL::CComAggObject<CBrowserViewExternal> > >::CreateInstance(
    void*, REFIID, LPVOID*);
