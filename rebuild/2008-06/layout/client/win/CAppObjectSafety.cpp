// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <afx.h>
#include "CApp2008.h"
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

HRESULT validateWorkspaceSiteZone(const wchar_t*, DWORD);             // 0041dd40
HRESULT reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);     // 00429330
extern const CLSID browserAppClass;                                   // 00816508 (CLSID_App bytes)

// INFERRED: written as a member specialization following the CApp2008.h pattern for the other two slots, because
template<>
HRESULT IObjectSafetyRobloxImpl<CApp, 1>::checkSite()
{
    CApp* owner = static_cast<CApp*>(this);
    ATL::CComPtr<IUnknown> site;
    if (owner->GetSite(IID_IUnknown, reinterpret_cast<void**>(&site)) == S_OK && site) {
        ATL::CComBSTR url;
        DWORD zone;
        HRESULT result = owner->getSiteUrl(url, zone);
        if (result) return reportWorkspaceSiteError(browserAppClass, "Failed to get SiteUrl", result);
        result = validateWorkspaceSiteZone(url, zone);
        if (result) {
            CString message;
            { message.Format("Untrusted Site: %s", CString(url)); }
            const char* (CString::*convert)() const = &CString::operator const char*;
            return reportWorkspaceSiteError(browserAppClass, (message.*convert)(), result);
        }
    }
    return S_OK;
}

template<>
HRESULT __stdcall IObjectSafetyRobloxImpl<CApp, 1>::GetInterfaceSafetyOptions(
    REFIID iid, DWORD* supported, DWORD* enabled)
{
    CApp* owner = static_cast<CApp*>(this);
    if (!supported || !enabled) return E_POINTER;
    IUnknown* object;
    HRESULT result = owner->GetUnknown()->QueryInterface(iid, reinterpret_cast<void**>(&object));
    if (SUCCEEDED(result)) {
        object->Release();
        if (checkSite()) {
            *supported = 1;
            *enabled = 0;
        } else {
            *supported = 1;
            *enabled = currentSafety;
        }
    } else {
        *supported = 0;
        *enabled = 0;
    }
    return result;
}

template<>
HRESULT __stdcall IObjectSafetyRobloxImpl<CApp, 1>::SetInterfaceSafetyOptions(
    REFIID iid, DWORD mask, DWORD enabled)
{
    CApp* owner = static_cast<CApp*>(this);
    IUnknown* object;
    if (FAILED(owner->GetUnknown()->QueryInterface(iid, reinterpret_cast<void**>(&object))))
        return E_NOINTERFACE;
    object->Release();
    if (mask & ~1) return E_FAIL;
    HRESULT result = checkSite();
    if (result != S_OK) return result;
    currentSafety = (currentSafety & ~mask) | (mask & enabled);
    return S_OK;
}

template HRESULT IObjectSafetyRobloxImpl<CApp, 1>::getSiteUrl(ATL::CComBSTR&, DWORD&);
