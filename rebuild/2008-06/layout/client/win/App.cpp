// App.cpp
// COM App object exposed to web pages: ID, login, error logs, file cache and game creation.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CApp.h"
#include "util/ContentProvider.h"
#include "util/Http.h"
#include <atlutil.h>
#include "v8datamodel/DebugSettings.h"
#include "ErrorUploaderState.h"
#include "CRobloxDoc.h"
#include "CRobloxView.h"

// Returns a machine ID hashed from the network adapter names.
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

// INFERRED: free function at 0x004060d0, cdecl, returns CString by hidden pointer (global namespace).
CString applicationBaseUrl();

// Reports whether Windows is Vista or newer.
static bool isVistaOrLater()
{
	OSVERSIONINFOA v = {0};
	v.dwOSVersionInfoSize = sizeof(v);
	GetVersionExA(&v);
	if (v.dwMajorVersion >= 6)
		return true;
	return false;
}

struct HttpNegotiation
{
	std::string token;
	__declspec(noinline) HttpNegotiation(const char* host) : token(host) {}
	__declspec(noinline) ~HttpNegotiation() {}
	std::string negotiate(const char* address, const char* suggestion);
};

// On Vista, negotiates an authentication ticket for a URL and returns it.
std::string HttpNegotiation::negotiate(const char* address, const char* suggestion)
{
	try
	{
		static bool vista = isVistaOrLater();
		if (!vista)
			return "";
		std::string result;
		{
			std::string url(address);
			if (suggestion)
			{
				url += "?suggest=";
				url += suggestion;
			}
			RBX::Http http(url.c_str());
			http.additionalHeaders = "RBXAuthenticationNegotiation:";
			http.additionalHeaders += token;
			http.additionalHeaders += "\r\n";
			http.get(result);
		}
		return result;
	}
	catch (...)
	{
		return "";
	}
}

// Logs the web view into the site using an authentication URL and ticket.
STDMETHODIMP CApp::RobloxAuthenticate(BSTR url, BSTR ticket)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());

	RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "CApp::RobloxAuthenticate %s %s",
	    static_cast<LPCSTR>(CString(url)), static_cast<LPCSTR>(CString(ticket)));

	try
	{
		CUrl crackedUrl;
		crackedUrl.CrackUrl(applicationBaseUrl(), 0);

		HttpNegotiation authenticator(crackedUrl.GetHostName());
		authenticator.negotiate(static_cast<LPCSTR>(CString(url)), static_cast<LPCSTR>(CString(ticket)));
	}
	catch (std::exception& e)
	{
		return LogManager::ReportExceptionAsCOMError(CLSID_App, e);
	}

	return S_OK;
}

extern CRobloxApp theApp;

STDMETHODIMP CApp::LaunchIDE()
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	return static_cast<CRobloxApp*>(AfxGetApp())->initializeFramework(false) ? S_OK : E_FAIL;
}

// Returns the error reporting setting.
STDMETHODIMP CApp::get_ErrorReporting(ERROR_REPORTING* value)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	*value = static_cast<ERROR_REPORTING>(RBX::DebugSettings::singleton().errorReporting);
	return S_OK;
}

// Reports whether there are crash logs.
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

// Archives the crash logs.
STDMETHODIMP CApp::DeleteErrorFiles()
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	theApp.logManager.archiveCrashLogs();
	return S_OK;
}

// Reports whether crash logs are being uploaded.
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

// Uploads the error files to the given URL.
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

// Clears the content file cache.
STDMETHODIMP CApp::ClearFileCache()
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	RBX::clearFileCache();
	return S_OK;
}

OBJECT_ENTRY_AUTO(CLSID_App, CApp)

OBJECT_ENTRY_AUTO(CLSID_Workspace, CWorkspace)

// Creates a workspace COM object; sets the result to NULL when that fails.
HRESULT createWorkspaceObject(ATL::CComObject<CWorkspace>** result, IUnknown*)
{
	HRESULT hr = E_OUTOFMEMORY;
	ATL::CComObject<CWorkspace>* object = NULL;
	ATLTRY(object = new ATL::CComObject<CWorkspace>())
	if (object != NULL)
	{
		object->SetVoid(NULL);
		object->InternalFinalConstructAddRef();
		hr = object->FinalConstruct();
		object->InternalFinalConstructRelease();
		if (hr != S_OK)
		{
			delete object;
			object = NULL;
		}
	}
	*result = object;
	return hr;
}

struct PlayApp : CRobloxApp
{
	CRobloxDoc* getPlay();
}; // INFERRED: thiscall, declaration only (defined in CRobloxApp.cpp)

// Returns the first view of a document, or NULL.
static inline CView* getFirstView(CDocument* doc)
{
	POSITION pos = doc->GetFirstViewPosition();
	if (!pos)
		return NULL;
	return doc->GetNextView(pos);
}

// Creates a new game document and returns its workspace, after checking the calling site.
STDMETHODIMP CApp::CreateGame(WINDOW_TYPE type, IWorkspace** result)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	CRobloxDoc* doc = NULL;
	try
	{
		if (HRESULT hr = checkSite())
			return hr;
		CWorkspace* workspace;
		CRobloxApp* app = static_cast<CRobloxApp*>(AfxGetApp());
		CView* view = NULL;
		switch (type)
		{
			case NoWindowType:
			{
				ATL::CComObject<CWorkspace>* object;
				HRESULT hr = createWorkspaceObject(&object, 0);
				if (hr)
					return LogManager::ReportCOMError(CLSID_App, "Couldn't create workspace", hr);
				workspace = object;
				break;
			}
			case PlayWindowType:
			{
				doc = static_cast<PlayApp*>(app)->getPlay();

				workspace = doc->workspace;
				view = getFirstView(doc);
				if (view)
				{
					if (CRobloxView* robloxView = dynamic_cast<CRobloxView*>(view))
						robloxView->showToolbox(false, true);
				}
				break;
			}
			default:
				return LogManager::ReportCOMError(
				    CLSID_App, "requested WindowType is invalid", ERROR_INVALID_PARAMETER);
		}
		if (view)
		{
			view->GetParentFrame()->ShowWindow(SW_SHOW);
			::SetForegroundWindow(view->m_hWnd);
		}
		ATL::CComPtr<IWorkspace> iworkspace(workspace);
		HRESULT hr = iworkspace.CopyTo(result);
		if (FAILED(hr))
			return LogManager::ReportCOMError(CLSID_App, "iworkspace.CopyTo failed", hr);
		return S_OK;
	}
	catch (std::exception& e)
	{
		if (doc)
			doc->OnCloseDocument();
		return LogManager::ReportExceptionAsCOMError(CLSID_App, e);
	}
}

// Gets the URL and security zone of the page hosting the control.
template <class T, DWORD Supported>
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

HRESULT validateWorkspaceSiteZone(const wchar_t*, DWORD);

// Checks that the hosting web page is from a trusted site before the control is allowed to run.
// INFERRED: written as a member specialization following the CApp2008.h pattern for the other two slots, because
template <>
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
			return LogManager::ReportCOMError(CLSID_App, "Failed to get SiteUrl", result);
		result = validateWorkspaceSiteZone(url, zone);
		if (result)
		{
			CString message;
			message.Format("Untrusted Site: %s", CString(url));
			return LogManager::ReportCOMError(CLSID_App, message, result);
		}
	}
	return S_OK;
}

// Reports scripting safety options, offered only to trusted sites.
template <>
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

// Accepts safety options only from trusted sites.
template <>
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

// Returns the application version string.
STDMETHODIMP CApp::get_Version(BSTR* value)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	CComBSTR version(static_cast<CRobloxApp*>(AfxGetApp())->version.c_str());
	return version.CopyTo(value);
}

extern CString applicationBaseUrlText;

// The base URL the application was started with.
CString applicationBaseUrl()
{
	return applicationBaseUrlText;
}

#include "LoginRenewer.h"
#include <boost/bind.hpp>
#include <boost/thread/xtime.hpp>
#include <G3D/format.h>
#include "util/standardout.h"

CString applicationBaseUrl();

// Returns the keep-alive page URL.
static std::string loginRenewalUrl()
{
	std::string url(applicationBaseUrl());
	url += "/Game/KeepAlivePinger.ashx";
	return url;
}

RBX::worker_thread::work_result renewLogin(std::string);

LoginRenewer::~LoginRenewer() {}

LoginRenewer::LoginRenewer() : RBX::worker_thread(boost::bind(renewLogin, loginRenewalUrl()), "LoginRenewer") {}

// Pings the page and waits the number of minutes it replies with before repeating.
RBX::worker_thread::work_result renewLogin(std::string url)
{
	int minutes = 5;
	try
	{
		std::string response;
		RBX::Http(url).get(response);
		minutes = atoi(response.c_str());
	}
	catch (std::exception& e)
	{
		std::string message = G3D::format("renewLogin %s failed: %s", url.c_str(), e.what());
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, message.c_str());
	}

	if (minutes <= 0)
		minutes = 1;
	else
		minutes = (std::min)(minutes, 30); // parenthesized: <afxwin.h> defines the min macro

	boost::xtime xt;
	boost::xtime_get(&xt, boost::TIME_UTC);
	xt.sec += minutes * 60;
	boost::thread::sleep(xt);

	return RBX::worker_thread::more;
}
