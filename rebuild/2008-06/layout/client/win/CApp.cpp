// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CApp2008.h"
#include "util/ContentProvider.h"
#include <atlutil.h>
#include "v8datamodel/DebugSettings.h"
#include "ErrorUploaderState.h"
#include "CRobloxDoc.h"
#include "CRobloxView.h"
#include <guiddef.h>
#include <shlguid.h>

STDMETHODIMP CApp::get_ID(BSTR* pVal)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());

	IP_ADAPTER_INFO adapterInfo[100];
	DWORD bufferLength = sizeof(adapterInfo);
	DWORD result = GetAdaptersInfo(adapterInfo, &bufferLength);
	if (result != ERROR_SUCCESS)
		return E_FAIL;

	CComBSTR id;
	if (bufferLength > 0)
	{
		boost::scoped_ptr<RBX::MD5Hasher> hasher(RBX::MD5Hasher::create());
		for (unsigned int i = 0; i < bufferLength / sizeof(IP_ADAPTER_INFO); i++)
			hasher->addData(adapterInfo[i].AdapterName);
		id = CString(hasher->c_str());
	}

	return id.CopyTo(pVal);
}

// ---- merged from CApp_RobloxAuthenticate.cpp ----
// INFERRED: free function at 0x00429360, cdecl, defined elsewhere.
long reportWorkspaceSiteError(const _GUID& guid, const std::exception& e);

// INFERRED: free function at 0x004060d0, cdecl, returns CString by hidden pointer (global namespace).
CString applicationBaseUrl();

// INFERRED: constructor at 0x004097a0 (the disassembly names it with an unrelated mangled name).
extern "C" int __fastcall fn_004097a0(void* self, int unusedEdx, const char* host);
// INFERRED: 0x004097c0 takes 3 stack args (std::string* result, url, ticket); the declared
extern "C" int __fastcall fn_004097c0(
    void* self, int unusedEdx, void* resultString, const char* url, const char* ticket);
// INFERRED: destructor of the object built by fn_004097a0; no stack arg is pushed in the disassembly.
extern "C" int __fastcall fn_0068b7e0(void* self, int unusedEdx);

STDMETHODIMP CApp::RobloxAuthenticate(BSTR url, BSTR ticket)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());

	RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "CApp::RobloxAuthenticate %s %s",
	    static_cast<LPCSTR>(CString(url)), static_cast<LPCSTR>(CString(ticket)));

	try
	{
		CUrl crackedUrl;
		crackedUrl.CrackUrl(applicationBaseUrl(), 0);

		// INFERRED: 0x1c-byte authenticator object, opaque.
		char authenticator[0x1c];
		fn_004097a0(authenticator, 0, crackedUrl.GetHostName());

		// INFERRED: result string storage written by the callee, destroyed afterwards.
		union {
			char raw[sizeof(std::string)];
			double align;
		} result;

		fn_004097c0(
		    authenticator, 0, result.raw, static_cast<LPCSTR>(CString(url)), static_cast<LPCSTR>(CString(ticket)));
		reinterpret_cast<std::string*>(result.raw)->~basic_string();

		fn_0068b7e0(authenticator, 0);
	}
	catch (std::exception& e)
	{
		return reportWorkspaceSiteError(CLSID_App, e);
	}

	return S_OK;
}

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
	void clearFileCache();
}

STDMETHODIMP CApp::ClearFileCache()
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	RBX::clearFileCache();
	return S_OK;
}

OBJECT_ENTRY_AUTO(CLSID_App, CApp)

// Workspace COM object map entry, pending object-map and provider selection proof.

OBJECT_ENTRY_AUTO(CLSID_Workspace, CWorkspace)

extern const CLSID browserAppClass; // 00816508

extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT); // 00429330

HRESULT __cdecl createWorkspaceObject(ATL::CComObject<CWorkspace>** result, IUnknown* outer);

struct PlayApp : CRobloxApp
{
	CRobloxDoc* getPlay();
}; // 0044bbf0 INFERRED thiscall (declaration only)

STDMETHODIMP CApp::CreateGame(WINDOW_TYPE type, IWorkspace** result)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	CRobloxDoc* doc = NULL;
	try
	{
		HRESULT hr = checkSite();
		if (hr)
			return hr;
		CWorkspace* workspace;
		CRobloxApp* app = static_cast<CRobloxApp*>(AfxGetApp());
		switch (type)
		{
		case NoWindowType: {
			ATL::CComObject<CWorkspace>* object = NULL;
			hr = createWorkspaceObject(&object, 0);
			if (hr)
				return reportWorkspaceSiteError(browserAppClass, "Couldn't create workspace", hr);
			workspace = object;
			break;
		}
		case PlayWindowType: {
			doc = static_cast<PlayApp*>(app)->getPlay(); // 0044bbf0: needs a CRobloxApp.h declaration (proposal)
			workspace = doc->workspace;
			POSITION pos = doc->GetFirstViewPosition();
			if (pos)
			{
				CView* view = doc->GetNextView(pos);
				if (view)
				{
					if (CRobloxView* robloxView = dynamic_cast<CRobloxView*>(view))
						robloxView->showToolbox(false, true);
					view->GetParentFrame()->ShowWindow(SW_SHOW);
					::SetForegroundWindow(view->m_hWnd);
				}
			}
			break;
		}
		default:
			return reportWorkspaceSiteError(
			    browserAppClass, "requested WindowType is invalid", ERROR_INVALID_PARAMETER);
		}
		ATL::CComPtr<IWorkspace> iworkspace(workspace);
		hr = iworkspace.CopyTo(result);
		if (FAILED(hr))
			return reportWorkspaceSiteError(browserAppClass, "iworkspace.CopyTo failed", hr);
		return S_OK;
	}
	catch (std::exception& e)
	{
		if (doc)
			doc->OnCloseDocument();
		return reportWorkspaceSiteError(browserAppClass, e);
	}
}

// ---- merged from CAppGuids.cpp ----
extern const IID IID_IApp = {0x54f58168, 0x734e, 0x4379, {0xb1, 0x98, 0x64, 0xb0, 0x82, 0x6a, 0x00, 0x2e}};
extern const CLSID CLSID_App = {0xeec6b245, 0x01be, 0x4a51, {0x92, 0xba, 0x2a, 0xfd, 0xaf, 0x97, 0x58, 0x1b}};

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

HRESULT validateWorkspaceSiteZone(const wchar_t*, DWORD);         // 0041dd40
HRESULT reportWorkspaceSiteError(REFCLSID, const char*, HRESULT); // 00429330

// INFERRED: written as a member specialization following the CApp2008.h pattern for the other two slots, because
template<>
HRESULT IObjectSafetyRobloxImpl<CApp, 1>::checkSite()
{
	CApp* owner = static_cast<CApp*>(this);
	ATL::CComPtr<IUnknown> site;
	if (owner->GetSite(IID_IUnknown, reinterpret_cast<void**>(&site)) == S_OK && site)
	{
		ATL::CComBSTR url;
		DWORD zone;
		HRESULT result = owner->getSiteUrl(url, zone);
		if (result)
			return reportWorkspaceSiteError(browserAppClass, "Failed to get SiteUrl", result);
		result = validateWorkspaceSiteZone(url, zone);
		if (result)
		{
			CString message;
			{
				message.Format("Untrusted Site: %s", CString(url));
			}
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
	if (!supported || !enabled)
		return E_POINTER;
	IUnknown* object;
	HRESULT result = owner->GetUnknown()->QueryInterface(iid, reinterpret_cast<void**>(&object));
	if (SUCCEEDED(result))
	{
		object->Release();
		if (checkSite())
		{
			*supported = 1;
			*enabled = 0;
		}
		else
		{
			*supported = 1;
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

template<>
HRESULT __stdcall IObjectSafetyRobloxImpl<CApp, 1>::SetInterfaceSafetyOptions(REFIID iid, DWORD mask, DWORD enabled)
{
	CApp* owner = static_cast<CApp*>(this);
	IUnknown* object;
	if (FAILED(owner->GetUnknown()->QueryInterface(iid, reinterpret_cast<void**>(&object))))
		return E_NOINTERFACE;
	object->Release();
	if (mask & ~1)
		return E_FAIL;
	HRESULT result = checkSite();
	if (result != S_OK)
		return result;
	currentSafety = (currentSafety & ~mask) | (mask & enabled);
	return S_OK;
}

template HRESULT IObjectSafetyRobloxImpl<CApp, 1>::getSiteUrl(ATL::CComBSTR&, DWORD&);

// ---- merged from App.cpp ----
STDMETHODIMP CApp::get_Version(BSTR* value)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	CComBSTR version(static_cast<CRobloxApp*>(AfxGetApp())->version.c_str());
	return version.CopyTo(value);
}
