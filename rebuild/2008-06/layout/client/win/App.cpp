// App.cpp
// COM App object exposed to web pages: ID, login, error logs, file cache and game creation.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CApp.h"
#include "CPropGrid.h"
#include "CInstanceExplorer.h"

// CRuntimeClass 0081bdac (DYNCREATE, size 0x3cc == CInstanceExplorer, create 00466b90: the implicit constructor
// inlined as CInstanceExplorer 00421940 plus the three vtables 0081bdf4/0081bde0/0081bdcc). No members and no
// destructor of its own: vtable slot 1 and both thunk slots equal CInstanceExplorer's (00421c90/004219d0/004219e0).
// RTTI vtables 0081bde0/0081bdcc replace only Listener::onEvent, both by 00466d40 (identical-COMDAT fold).
class CSettingsExplorer : public CInstanceExplorer {
    DECLARE_DYNCREATE(CSettingsExplorer)
public:
    virtual void onEvent(const RBX::Instance* source, RBX::DescendantAdded event);    // 00466d40
    virtual void onEvent(const RBX::Instance* source, RBX::DescendantRemoving event); // 00466d40
};

class CSettingsDialog : public CDialog {
    DECLARE_DYNCREATE(CSettingsDialog)
    DECLARE_MESSAGE_MAP()
public:
    CSettingsDialog(CWnd* parent = NULL);
    virtual ~CSettingsDialog();
    virtual BOOL OnInitDialog();
    afx_msg void OnResetSettings();

    CXTSplitterWnd splitter;          // +0x74
    CSettingsExplorer* explorer;      // +0x18c
    CSettingsPropGrid propGrid;       // +0x190
};

#include "util/ContentProvider.h"
#include "util/Http.h"
#include <atlutil.h>
#include "v8datamodel/DebugSettings.h"
#include "CRobloxApp.h"
#include "CRobloxView.h"

#include "CMainFrame.h"
#include <boost/thread/xtime.hpp>
#include "CRobloxDHtmlDialog.h"
#include "RobloxResource.h"
#include "VersionInfo.h"
#include <GLG3D/GLCaps.h>
#include <exdispid.h>
#include "v8tree/ServiceFind.h"
#include "CChildFrame.h"
#include "CRenderSettings.h"
#include "CChatPrompt.h"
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

// INFERRED name: 00816498-00816558 hold these twelve records in MIDL's order; MIDL names its file <idl>_i.c.

extern "C" const IID IID_IContent = {
    0xd63f927a, 0x1170, 0x4239, {0x9c, 0x1d, 0x06, 0xe8, 0xa6, 0x58, 0xf3, 0x00}};
extern "C" const IID IID_ILuaFunction = {
    0xd5ab3a9c, 0xc462, 0x48ba, {0xa4, 0x30, 0x34, 0xb2, 0x27, 0x34, 0x0e, 0x42}};
extern "C" const IID IID_IWorkspace = {
    0x0730c3c6, 0x092d, 0x4f45, {0xb8, 0xb9, 0xbd, 0xeb, 0x82, 0xde, 0x1c, 0x7b}};
extern "C" const IID IID_IApp = {
    0x54f58168, 0x734e, 0x4379, {0xb1, 0x98, 0x64, 0xb0, 0x82, 0x6a, 0x00, 0x2e}};
extern "C" const IID IID_IBrowserViewExternal = {
    0xe2ece10d, 0x9997, 0x414b, {0xb4, 0x0b, 0x09, 0x28, 0xb8, 0xf3, 0xca, 0xdb}};
extern "C" const IID LIBID_RobloxLib = {
    0x03e1c8ed, 0xc1c6, 0x47bf, {0xb9, 0xb9, 0xa3, 0x7b, 0x67, 0x73, 0x18, 0xdd}};
extern "C" const CLSID CLSID_Workspace = {
    0xabb1fabf, 0xe42e, 0x45b8, {0x81, 0xb4, 0x39, 0xb1, 0xcf, 0x16, 0x01, 0x42}};
extern "C" const CLSID CLSID_App = {
    0xeec6b245, 0x01be, 0x4a51, {0x92, 0xba, 0x2a, 0xfd, 0xaf, 0x97, 0x58, 0x1b}};
extern "C" const CLSID CLSID_Content = {
    0x19821fdd, 0x546e, 0x4284, {0xa9, 0x25, 0xb2, 0xc5, 0xd7, 0xcc, 0x30, 0x84}};
extern "C" const CLSID CLSID_LuaFunction = {
    0x7fd4f714, 0x8ba6, 0x47d0, {0xab, 0xbf, 0x0d, 0x6f, 0x11, 0x63, 0x52, 0x1a}};
extern "C" const IID DIID__IBrowserViewExternalEvents = {
    0xdd754d30, 0x321a, 0x45a2, {0xa4, 0x0c, 0x75, 0x78, 0x3a, 0xfa, 0xbf, 0xab}};
extern "C" const CLSID CLSID_BrowserViewExternal = {
    0x70ebd57e, 0xfd0d, 0x4032, {0xb0, 0x90, 0x92, 0x44, 0xaa, 0x7d, 0xed, 0x6e}};

// Fills the dialog with the version and system information.
void CAboutRobloxDialog::DoDataExchange(CDataExchange* pDX)
{
	if (!pDX->m_bSaveAndValidate)
	{
		CVersionInfo version;
		CString filename;
		AfxGetModuleShortFileName(AfxGetApp()->m_hInstance, filename);
		version.Load(filename);
		CString product = version.GetFileVersionAsString();
		DDX_DHtml_ElementText(pDX, "Version", DISPID_IHTMLELEMENT_INNERHTML, product);
		std::string info;
		G3D::System::describeSystem(info);
		DDX_DHtml_ElementText(pDX, "systemInfo", DISPID_IHTMLELEMENT_INNERHTML, CString(info.c_str()));
		if (glGetString(GL_VENDOR))
		{
			CString gl = G3D::GLCaps::glVersion().c_str();
			DDX_DHtml_ElementText(pDX, "glVersion", DISPID_IHTMLELEMENT_INNERHTML, gl);
			CString driver = G3D::GLCaps::driverVersion().c_str();
			DDX_DHtml_ElementText(pDX, "driverVersion", DISPID_IHTMLELEMENT_INNERHTML, driver);
			CString vendorText = G3D::GLCaps::vendor().c_str();
			DDX_DHtml_ElementText(pDX, "vendor", DISPID_IHTMLELEMENT_INNERHTML, vendorText);
			CString rendererText = G3D::GLCaps::renderer().c_str();
			DDX_DHtml_ElementText(pDX, "renderer", DISPID_IHTMLELEMENT_INNERHTML, rendererText);
		}
		else
		{
			CComPtr<IHTMLElement> element;
			if (GetElement("glInfo", &element) == S_OK)
			{
				CComPtr<IHTMLStyle> style;
				element->get_style(&style);
				style->put_display(CComBSTR("none"));
			}
		}
	}
}

IMPLEMENT_DYNCREATE(CAboutRobloxDialog, CRobloxDHtmlDialog)

BEGIN_MESSAGE_MAP(CAboutRobloxDialog, CRobloxDHtmlDialog)
END_MESSAGE_MAP()

BEGIN_DHTML_EVENT_MAP(CAboutRobloxDialog)
DHTML_EVENT_ONCLICK("ButtonOK", OnClickedButtonOK)
END_DHTML_EVENT_MAP()

CAboutRobloxDialog::CAboutRobloxDialog(CWnd* parent) : CRobloxDHtmlDialog(IDD_ABOUTBOX, IDR_HTML_ABOUT, parent)
{
	SetHostFlags(m_dwHostFlags | 0x01844007);
}

CAboutRobloxDialog::~CAboutRobloxDialog() {}

BOOL CAboutRobloxDialog::OnInitDialog()
{
	CRobloxDHtmlDialog::OnInitDialog();
	return TRUE;
}

void CAboutRobloxDialog::OnDocumentComplete(LPDISPATCH browser, LPCTSTR location)
{
	CDHtmlDialog::OnDocumentComplete(browser, location);
	UpdateData(FALSE);
}

HRESULT CAboutRobloxDialog::OnClickedButtonOK(IHTMLElement*)
{
	OnOK();
	return S_OK;
}

BEGIN_MESSAGE_MAP(CSaveToRobloxDialog, CRobloxDHtmlDialog)
END_MESSAGE_MAP()
BEGIN_EVENTSINK_MAP(CSaveToRobloxDialog, CRobloxDHtmlDialog)
ON_EVENT(CSaveToRobloxDialog, 102, DISPID_WINDOWCLOSING, WindowClosing, VTS_BOOL VTS_PBOOL)
END_EVENTSINK_MAP()
BEGIN_DHTML_EVENT_MAP(CSaveToRobloxDialog)
END_DHTML_EVENT_MAP()

CSaveToRobloxDialog::CSaveToRobloxDialog(IDispatch* dispatch, const char* location, CWnd* parent)
    : CRobloxDHtmlDialog(IDD_SAVETOROBLOX, location, parent)
{
	SetExternalDispatch(dispatch);
}

CSaveToRobloxDialog::~CSaveToRobloxDialog() {}

// Treats closing the page as OK or Cancel according to the page's result field.
void CSaveToRobloxDialog::WindowClosing(BOOL, VARIANT_BOOL* cancel)
{
	*cancel = -1;
	CString result;
	DDX_DHtml_ElementText("DialogResult", DISPID_A_VALUE, result, TRUE);
	if (result.Compare("") != 0 && atoi(result) == 1)
		OnOK();
	else
		OnCancel();
}

IMPLEMENT_DYNCREATE(CSettingsDialog, CDialog)
IMPLEMENT_DYNCREATE(CSettingsExplorer, CInstanceExplorer)

BEGIN_MESSAGE_MAP(CSettingsDialog, CDialog)
ON_BN_CLICKED(IDC_RESETSETTINGS, &CSettingsDialog::OnResetSettings)
END_MESSAGE_MAP()

CSettingsDialog::CSettingsDialog(CWnd* parent) : CDialog(IDD_SETTINGS, parent), explorer(NULL) {}

CSettingsDialog::~CSettingsDialog() {}

// Deletes the stored settings and closes the dialog.
void CSettingsDialog::OnResetSettings()
{
	AfxMessageBox(IDS_RESETRESTARTREQUIRED, MB_ICONINFORMATION);
	RBX::GlobalSettings::singleton()->eraseSettingsStore();
	EndDialog(IDCANCEL);
}

// Builds the split view of settings tree and properties.
BOOL CSettingsDialog::OnInitDialog()
{
	if (!CDialog::OnInitDialog())
		return FALSE;
	if (!splitter.CreateStatic(this, 1, 2))
		return FALSE;
	if (!splitter.CreateView(
	        0, 0, const_cast<CRuntimeClass*>(&CSettingsExplorer::classCSettingsExplorer), CSize(200, 200), NULL))
		return FALSE;
	explorer = (CSettingsExplorer*)splitter.GetPane(0, 0);
	explorer->setRoot(RBX::GlobalSettings::singleton().get());
	propGrid.Create(CRect(0, 0, 0, 0), &splitter, splitter.IdFromRowCol(0, 1));
	RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(RBX::GlobalSettings::singleton().get());
	propGrid.setSelection(selection);
	{
		CRect rect;
		GetDlgItem(IDC_SETTINGSFRAME)->GetWindowRect(&rect);
		ScreenToClient(&rect);
		splitter.MoveWindow(&rect);
	}
	return TRUE;
}

// Warns, shows the settings dialog and saves the settings if accepted.
void showSettingsDialog(CWnd* parent)
{
	if (AfxMessageBox(IDS_SETTINGSWARNING, MB_OKCANCEL | MB_ICONEXCLAMATION) == IDOK)
	{
		CSettingsDialog dialog(parent);
		if (dialog.DoModal() == IDOK)
		{
			AfxMessageBox(IDS_RESTARTREQUIRED, MB_ICONINFORMATION);
			RBX::GlobalSettings::singleton()->saveState();
		}
	}
}

void CSettingsPropGrid::addProperty(
    const RBX::Reflection::ClassDescriptor* descriptor, const RBX::Reflection::PropertyDescriptor* property)
{
	if (property->owner != RBX::Instance::classDescriptor())
		CPropGrid::addProperty(descriptor, property);
}

void CSettingsExplorer::onEvent(const RBX::Instance* source, RBX::DescendantAdded event)
{
	if (dynamic_cast<RBX::GlobalSettings::Item*>(event.instance.get()))
		RBX::MarshaledListener<RBX::Instance, RBX::DescendantAdded>::onEvent(source, event);
}

void CSettingsExplorer::onEvent(const RBX::Instance* source, RBX::DescendantRemoving event)
{
	if (dynamic_cast<RBX::GlobalSettings::Item*>(event.instance.get()))
		RBX::MarshaledListener<RBX::Instance, RBX::DescendantRemoving>::onEvent(source, event);
}

IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWnd)

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWnd)
ON_WM_CREATE()
END_MESSAGE_MAP()

CChildFrame::~CChildFrame() {}

// Asks for an oversized window that clips its children.
BOOL CChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.x = cs.y = 0;
	cs.cx = cs.cy = 0x7fff;
	if (!CMDIChildWnd::PreCreateWindow(cs))
		return FALSE;
	cs.style |= WS_CLIPCHILDREN;
	return TRUE;
}

void CChildFrame::ActivateFrame(int nCmdShow)
{
	CMDIChildWnd::ActivateFrame(GetParent()->GetWindow(GW_CHILD) == this ? SW_SHOWMAXIMIZED : nCmdShow);
}

// Removes the system menu items for moving, sizing and restoring.
int CChildFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIChildWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	m_hMenuShared = NULL;
	CMenu* menu = GetSystemMenu(FALSE);
	menu->RemoveMenu(SC_RESTORE, MF_BYCOMMAND);
	menu->RemoveMenu(SC_MINIMIZE, MF_BYCOMMAND);
	menu->RemoveMenu(SC_MAXIMIZE, MF_BYCOMMAND);
	menu->RemoveMenu(SC_MOVE, MF_BYCOMMAND);
	menu->RemoveMenu(SC_SIZE, MF_BYCOMMAND);
	CWnd* pane = GetDescendantWindow(AFX_IDW_PANE_FIRST, TRUE);
	pane->ModifyStyle(WS_BORDER, 0, 0);
	pane->ModifyStyleEx(WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED);
	return 0;
}

IMPLEMENT_DYNCREATE(CRbxChildFrame, CChildFrame)

BEGIN_MESSAGE_MAP(CRbxChildFrame, CChildFrame)
ON_WM_GETMINMAXINFO()
END_MESSAGE_MAP()

// Lets the frame extend past the screen edges in fullscreen mode.
void CRbxChildFrame::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
	Default();
	CMainFrame* frame = static_cast<CMainFrame*>(GetParentFrame());
	if (frame && frame->fullscreenMode && frame->GetCommandBars()->GetCount() == 0)
	{
		lpMMI->ptMaxSize.x += 40;
		lpMMI->ptMaxSize.y += 40;
		lpMMI->ptMaxTrackSize.x += 40;
		lpMMI->ptMaxTrackSize.y += 40;
	}
	if (!IsZoomed())
	{
		G3D::Vector2int16 size = CRenderSettings::singleton().getFullscreenSize();
		RECT rect = {0, 0, size.x, size.y};
		CalcWindowRect(&rect, 0);
		lpMMI->ptMaxTrackSize.x = rect.right - rect.left;
		lpMMI->ptMaxTrackSize.y = rect.bottom - rect.top;
	}
}

CMultiPlayerPane::CMultiPlayerPane() : chatPrompt(0) {}

CMultiPlayerPane::~CMultiPlayerPane() {}

IMPLEMENT_DYNAMIC(CMultiPlayerPane, CWnd)
BEGIN_MESSAGE_MAP(CMultiPlayerPane, CWnd)
ON_WM_SIZE()
ON_WM_DESTROY()
END_MESSAGE_MAP()

// Resizes the chat prompt with the pane.
void CMultiPlayerPane::OnSize(UINT type, int width, int height)
{
	if (type != SIZE_MINIMIZED && chatPrompt)
		chatPrompt->MoveWindow(0, 0, width, height, TRUE);
	Default();
}

void CMultiPlayerPane::OnDestroy()
{
	chatPrompt = 0;
	CWnd::OnDestroy();
}

// Creates the pane and binds a chat prompt to the data model.
BOOL CMultiPlayerPane::initialize(CWnd* parent, RBX::DataModel* model)
{
	if (!CWnd::Create(0, 0, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), parent, 1002, 0))
		return FALSE;
	chatPrompt = static_cast<CChatPrompt*>(RUNTIME_CLASS(CChatPrompt)->CreateObject());
	if (!chatPrompt->Create(0, 0, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 1003, 0))
		return FALSE;
	chatPrompt->bind(model, parent);
	::SendMessage(chatPrompt->m_hWnd, WM_INITIALUPDATE, 0, 0);
	return TRUE;
}
