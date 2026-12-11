// native-flags: /O2 /GS- /EHsc /MD /D_AFXDLL /D_ATL_APARTMENT_THREADED /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-string /I{headers}/../../../tools/libs/mfc-9.0-rtm/atlmfc/include
// IObjectSafetyRobloxImpl<CApp, 1> IObjectSafety slots (2008-06 native, inactive). CApp2008.h declares both members as
// explicit specializations, so they are defined here as such. Identity: vftable owner unit VCApp (native-asm), the
// same shape as the CWorkspace instance 00404d20 / 00404db0 (CWorkspaceObjectSafety.cpp) with the CApp layout:
// IObjectSafety at CApp+4 (`lea eax, [ebx - 4]`), QueryInterface through GetUnknown() (the first COM map entry,
// IApp at CApp+0x14, folded to a constant offset without a null test, as in ATL's IObjectSafetyImpl; a plain
// owner->QueryInterface goes through +0 and static_cast<IApp*> adds a null test: both rejected), and checkSite for CApp at 00407500 (registry placeholder func_00407500, the CApp instance of 00403b60).
// Replaces IObjectSafetyRobloxImplRecovery_00407690.cpp, whose bodies use nullptr (C2065 under VC9) and an invented
// FinalConstruct call.
#include <afx.h>
#include "CApp2008.h"
#include <servprov.h>
#include <exdisp.h>
#include <shlguid.h>
#include <urlmon.h>

// 00407180 (505 B): getSiteUrl for the CApp instance (placeholder func_00407180). The shared template member,
// identical to the CWorkspaceSiteUrl.cpp definition (CWorkspace instance 00403210); the CApp instance differs only
// in the base offsets (IObjectSafety at +4, IObjectWithSite at +0xc). Repeated here because the template body
// lives in a .cpp rather than CWorkspace.h, so this unit can instantiate it for CApp (see header proposal).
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

template HRESULT IObjectSafetyRobloxImpl<CApp, 1>::getSiteUrl(ATL::CComBSTR&, DWORD&);

HRESULT validateWorkspaceSiteZone(const wchar_t*, DWORD);             // 0041dd40
HRESULT reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);     // 00429330
extern const CLSID browserAppClass;                                   // 00816508 (CLSID_App bytes)

// 00407500 (399 B): checkSite for the CApp instance (registry ?checkSite@?$IObjectSafetyRobloxImpl@VCApp@@$00@@QAEJXZ
// in reference bindings; placeholder func_00407500). Instruction-for-instruction the CWorkspace instance 00403b60
// (CWorkspaceSiteCheck.cpp) with the CApp layout (IObjectSafety at +4, IObjectWithSite at +0xc), getSiteUrl 00407180
// and the error context 00816508 instead of 008164f8.
// INFERRED: written as a member specialization following the CApp2008.h pattern for the other two slots, because
// the per-class error GUID differs while the shared template body lives in CWorkspaceSiteCheck.cpp.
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

// 00407690 (137 B): GetInterfaceSafetyOptions.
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

// 00407720 (119 B): SetInterfaceSafetyOptions.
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
