// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <afx.h>
#include "CApp2008.h"
#include "CWorkspace.h"
#include <afxwin.h>
#include <servprov.h>
#include <exdisp.h>
#include <shlguid.h>
#include <urlmon.h>
#include <objsafe.h>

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

// Explicit specialization for CApp, Supported=1

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class IObjectSafetyRobloxImpl<CWorkspace, 1>;
template HRESULT IObjectSafetyRobloxImpl<CWorkspace, 1>::checkSite();
template HRESULT IObjectSafetyRobloxImpl<CWorkspace, 1>::getSiteUrl(ATL::CComBSTR&, DWORD&);
template class ATL::CComPtrBase<IInternetSecurityManager>;
template class ATL::CComPtrBase<IServiceProvider>;
template class ATL::CComPtrBase<IWebBrowser2>;
