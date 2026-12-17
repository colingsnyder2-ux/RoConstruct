// =============================================================================
// IObjectSafetyRobloxImpl.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/IObjectSafetyRobloxImpl.cpp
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

#include <afx.h>
#include "CApp2008.h"

#ifdef NATIVE_CAPP_CREATEGAME_PENDING
#include "CRobloxApp.h"
#include "CRobloxDoc.h"
#include "CRobloxView.h"
#include <exception>

extern const CLSID browserAppClass;                                                  // 00816508
extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);     // 00429330
extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const std::exception&);    // 00429360
// INFERRED: 00406da0, name provisional (placeholder func_00406da0).
HRESULT __cdecl createWorkspaceObject(ATL::CComObject<CWorkspace>** result, IUnknown* outer);

STDMETHODIMP CApp::CreateGame(WINDOW_TYPE type, IWorkspace** result)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	CRobloxDoc* doc = NULL;
	try {
		HRESULT hr = checkSite();
		if (hr) return hr;
		CWorkspace* workspace;
		CRobloxApp* app = static_cast<CRobloxApp*>(AfxGetApp());
		switch (type) {
			case NoWindowType: {
				ATL::CComObject<CWorkspace>* object;
				hr = createWorkspaceObject(&object, 0);
				if (hr) return reportWorkspaceSiteError(browserAppClass, "Couldn't create workspace", hr);
				workspace = object;
				break;
			}
			case PlayWindowType: {
				doc = app->getPlayDocument();   // 0044bbf0: needs a CRobloxApp.h declaration (proposal)
				workspace = doc->workspace;
				POSITION pos = doc->GetFirstViewPosition();
				if (pos) {
					CView* view = doc->GetNextView(pos);
					if (view) {
						if (CRobloxView* robloxView = dynamic_cast<CRobloxView*>(view))
							robloxView->showToolbox(false, true);
						view->GetParentFrame()->ShowWindow(SW_SHOW);
						::SetForegroundWindow(view->m_hWnd);
					}
				}
				break;
			}
			default:
			return reportWorkspaceSiteError(browserAppClass, "requested WindowType is invalid", ERROR_INVALID_PARAMETER);
		}
		ATL::CComPtr<IWorkspace> iworkspace(workspace);
		hr = iworkspace.CopyTo(result);
		if (FAILED(hr)) return reportWorkspaceSiteError(browserAppClass, "iworkspace.CopyTo failed", hr);
		return S_OK;
	} catch (std::exception& e) {
		if (doc) doc->OnCloseDocument();
		return reportWorkspaceSiteError(browserAppClass, e);
	}
}
#endif

#include "CWorkspace.h"

template<class T, DWORD Supported>
HRESULT __stdcall IObjectSafetyRobloxImpl<T, Supported>::GetInterfaceSafetyOptions(
	REFIID iid, DWORD* supported, DWORD* enabled)
{
	T* owner = static_cast<T*>(this);
	if (!supported || !enabled) return E_POINTER;
	IUnknown* object;
	HRESULT result = static_cast<IWorkspace*>(owner)->QueryInterface(iid, reinterpret_cast<void**>(&object));
	if (SUCCEEDED(result)) {
		object->Release();
		if (checkSite()) {
			*supported = Supported;
			*enabled = 0;
		} else {
			*supported = Supported;
			*enabled = currentSafety;
		}
	} else {
		*supported = 0;
		*enabled = 0;
	}
	return result;
}

template<class T, DWORD Supported>
HRESULT __stdcall IObjectSafetyRobloxImpl<T, Supported>::SetInterfaceSafetyOptions(
	REFIID iid, DWORD mask, DWORD enabled)
{
	T* owner = static_cast<T*>(this);
	IUnknown* object;
	if (FAILED(static_cast<IWorkspace*>(owner)->QueryInterface(iid, reinterpret_cast<void**>(&object))))
		return E_NOINTERFACE;
	object->Release();
	if (mask & ~Supported) return E_FAIL;
	HRESULT result = checkSite();
	if (result != S_OK) return result;
	currentSafety = (currentSafety & ~mask) | (mask & enabled);
	return S_OK;
}

#include <afxwin.h>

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

#include <servprov.h>
#include <exdisp.h>
#include <shlguid.h>
#include <urlmon.h>

template<class T, DWORD Supported>
HRESULT IObjectSafetyRobloxImpl<T, Supported>::getSiteUrl(ATL::CComBSTR& url, DWORD& zone)
{
	ATL::CComPtr<IServiceProvider> provider;
	T* owner = static_cast<T*>(this);
	HRESULT result = owner->GetSite(IID_IServiceProvider, reinterpret_cast<void**>(&provider));
	if (FAILED(result)) return result;
	ATL::CComPtr<IWebBrowser2> browser;
	result = provider->QueryService(SID_SWebBrowserApp, IID_IWebBrowser2, reinterpret_cast<void**>(&browser));
	if (FAILED(result)) return result;
	if (FAILED(browser->get_LocationURL(&url))) return result;
	ATL::CComPtr<IInternetSecurityManager> security;
	result = provider->QueryService(SID_SInternetSecurityManager, IID_IInternetSecurityManager, reinterpret_cast<void**>(&security));
	if (FAILED(result)) return result;
	result = security->MapUrlToZone(url, &zone, 0);
	if (FAILED(result)) return result;
	return S_OK;
}

#include <objsafe.h>

// Explicit specialization for CApp, Supported=1

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class IObjectSafetyRobloxImpl<CWorkspace, 1>;
template HRESULT IObjectSafetyRobloxImpl<CWorkspace, 1>::checkSite();
template HRESULT IObjectSafetyRobloxImpl<CWorkspace, 1>::getSiteUrl(ATL::CComBSTR&, DWORD&);
template class ATL::CComPtrBase<IInternetSecurityManager>;
template class ATL::CComPtrBase<IServiceProvider>;
template class ATL::CComPtrBase<IWebBrowser2>;
