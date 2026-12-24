// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <guiddef.h>

// C linkage names the exe's BrowserViewExternalApp code uses (_IID_IApp, _CLSID_App)
extern "C" const IID IID_IApp = {0x54f58168, 0x734e, 0x4379, {0xb1, 0x98, 0x64, 0xb0, 0x82, 0x6a, 0x00, 0x2e}};
extern "C" const CLSID CLSID_App = {0xeec6b245, 0x01be, 0x4a51, {0x92, 0xba, 0x2a, 0xfd, 0xaf, 0x97, 0x58, 0x1b}};

// ILuaFunction: __declspec(uuid("D5AB3A9C-C462-48BA-A430-34B227340E42")) in LuaFunctionCom2008.h; same record at exe VA 0x8164a8
extern const IID IID_ILuaFunction = {0xd5ab3a9c, 0xc462, 0x48ba, {0xa4, 0x30, 0x34, 0xb2, 0x27, 0x34, 0x0e, 0x42}};

// INFERRED: some layout objects reference the C++ name IID_App; it is the IApp interface id (same record as IID_IApp).
extern const IID IID_App = {0x54f58168, 0x734e, 0x4379, {0xb1, 0x98, 0x64, 0xb0, 0x82, 0x6a, 0x00, 0x2e}};

extern const CLSID CLSID_LuaFunction = {0x7fd4f714, 0x8ba6, 0x47d0, {0xab, 0xbf, 0x0d, 0x6f, 0x11, 0x63, 0x52, 0x1a}};

extern "C" const IID IID_IBrowserViewExternal = {
    0xe2ece10d, 0x9997, 0x414b, {0xb4, 0x0b, 0x09, 0x28, 0xb8, 0xf3, 0xca, 0xdb}};
extern "C" const CLSID CLSID_BrowserViewExternal = {
    0x70ebd57e, 0xfd0d, 0x4032, {0xb0, 0x90, 0x92, 0x44, 0xaa, 0x7d, 0xed, 0x6e}};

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
	if (!supported || !enabled)
		return E_POINTER;
	IUnknown* object;
	HRESULT result = static_cast<IWorkspace*>(owner)->QueryInterface(iid, reinterpret_cast<void**>(&object));
	if (SUCCEEDED(result))
	{
		object->Release();
		if (checkSite())
		{
			*supported = Supported;
			*enabled = 0;
		}
		else
		{
			*supported = Supported;
			*enabled = currentSafety;
		}
	}
	else
	{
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
	if (mask & ~Supported)
		return E_FAIL;
	HRESULT result = checkSite();
	if (result != S_OK)
		return result;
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
	if (owner->GetSite(IID_IUnknown, reinterpret_cast<void**>(&site)) == S_OK && site)
	{
		ATL::CComBSTR url;
		DWORD zone;
		HRESULT result = owner->getSiteUrl(url, zone);
		if (result)
			return reportWorkspaceSiteError(workspaceSiteErrorContext, "Failed to get SiteUrl", result);
		result = validateWorkspaceSiteZone(url, zone);
		if (result)
		{
			CString message;
			{
				message.Format("Untrusted Site: %s", CString(url));
			}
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
	if (FAILED(result))
		return result;
	ATL::CComPtr<IWebBrowser2> browser;
	result = provider->QueryService(SID_SWebBrowserApp, IID_IWebBrowser2, reinterpret_cast<void**>(&browser));
	if (FAILED(result))
		return result;
	if (FAILED(browser->get_LocationURL(&url)))
		return result;
	ATL::CComPtr<IInternetSecurityManager> security;
	result = provider->QueryService(
	    SID_SInternetSecurityManager, IID_IInternetSecurityManager, reinterpret_cast<void**>(&security));
	if (FAILED(result))
		return result;
	result = security->MapUrlToZone(url, &zone, 0);
	if (FAILED(result))
		return result;
	return S_OK;
}

// Explicit specialization for CApp, Supported=1

template class IObjectSafetyRobloxImpl<CWorkspace, 1>;
template HRESULT IObjectSafetyRobloxImpl<CWorkspace, 1>::checkSite();
template HRESULT IObjectSafetyRobloxImpl<CWorkspace, 1>::getSiteUrl(ATL::CComBSTR&, DWORD&);
template class ATL::CComPtrBase<IInternetSecurityManager>;
template class ATL::CComPtrBase<IServiceProvider>;
template class ATL::CComPtrBase<IWebBrowser2>;
