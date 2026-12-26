#include <afxwin.h>
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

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

#include "CApp2008.h"
#include <shlguid.h>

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

// ---- CRobloxApp.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CRobloxApp.h"
#include "security/SecurityContext.h"
#include "Network/API.h"
#include "CAboutRobloxDialog.h"
#include "CIDEDocManager.h"
#include "CScriptDoc.h"
#include "script/Script.h"
#include "CRobloxDoc.h"
#include "CApp2008.h"
#include "v8datamodel/DebugSettings.h"
#include "CMainFrame.h"
#include "CRenderSettings.h"
#include "VersionInfo.h" // PJ Naughter CVersionInfo
#include "AuthoringSettings.h"
#include "AppLeaves2008/RobloxCrashReporter2008.h"
#include "util/ContentProvider.h"
#include "v8datamodel/GameSettings.h"
#include "CRobloxCommandLineInfo.h"
#include "CBrowserDocManager.h"
#include "AppLeaves2008/RbxDocTemplates2008.h"
#include <afxpriv.h>
#include <afxwin.h>
#include <algorithm>
#include <sstream>
#include <boost/bind.hpp>
#include "util/Http.h"
#include "reflection/reflection.h"
#include "AppLeaves2008/EventHandler2008.h"
#include <shlwapi.h>
#include <atlpath.h>
#include <direct.h>
#include <string>
#include "CBrowserDoc.h"
#include "CBrowserFrameWnd.h"
#include "CBrowserView.h"
#include <boost/thread/once.hpp>
#include <boost/thread/tss.hpp>
#include <afxtempl.h>
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/BodyColors.h"
#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/Explosion.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Message.h"
#include "humanoid/Humanoid2008.h"
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Seat.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Feature.h"
#include "util/Sound.h"

CString applicationBaseUrl();

BEGIN_MESSAGE_MAP(CRobloxApp, CWinApp)
ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
ON_COMMAND(ID_HELP, OnHelp)
ON_UPDATE_COMMAND_UI(ID_HELP, OnUpdateAlwaysEnable)
ON_COMMAND(0x80de, OnObjectBrowser)
ON_UPDATE_COMMAND_UI(0x80de, OnUpdateAlwaysEnable)
ON_THREAD_MESSAGE(WM_USER + 2, OnQuitMessage)
ON_COMMAND(0x80f1, OnNewPlayDocument)
ON_UPDATE_COMMAND_UI(0x80f1, OnUpdateReportErrors)
ON_COMMAND(0x8101, OnReportErrors)
END_MESSAGE_MAP()

CRobloxApp::CRobloxApp() : CWinApp(NULL), logManager("Roblox") {}

CRobloxApp::~CRobloxApp() {}

void CRobloxApp::OnAppAbout()
{
	CAboutRobloxDialog dlg(NULL);
	dlg.DoModal();
}

void CRobloxApp::OnHelp()
{
	CString parameters;
	parameters.Format("url.dll,FileProtocolHandler %s", "http://wiki.roblox.com");
	ShellExecute(AfxGetMainWnd()->m_hWnd, "open", "rundll32.exe", parameters, NULL, SW_SHOWDEFAULT);
}

void CRobloxApp::OnUpdateAlwaysEnable(CCmdUI* ui)
{
	ui->Enable(TRUE);
}

void CRobloxApp::OnObjectBrowser()
{
	static_cast<CIDEDocManager*>(m_pDocManager)->templates[3]->OpenDocumentFile(NULL, TRUE);
}

void CRobloxApp::OnQuitMessage(WPARAM, LPARAM)
{
	if (AfxGetMainWnd())
	{
		FlashWindow(AfxGetMainWnd()->m_hWnd, FALSE);
		AfxMessageBox(0xc4, 0, (UINT)-1);
	}
	AfxPostQuitMessage(0);
}

void CRobloxApp::OnNewPlayDocument()
{
	static_cast<CRobloxDoc*>(static_cast<CIDEDocManager*>(m_pDocManager)->templates[1]->OpenDocumentFile(NULL, TRUE))
	    ->handle_455c30();
}

void CRobloxApp::OnUpdateReportErrors(CCmdUI* ui)
{
	switch (RBX::DebugSettings::singleton().errorReporting)
	{
	case RBX::DebugSettings::Prompt:
		if (CApp::hasErrorFiles())
			ui->Enable(TRUE);
		break;
	case RBX::DebugSettings::Report:
		ui->Enable(TRUE);
		break;
	}
}

void CRobloxApp::OnReportErrors()
{
	if (CApp::hasErrorFiles())
	{
		switch (RBX::DebugSettings::singleton().errorReporting)
		{
		case RBX::DebugSettings::Prompt: {
			CRobloxDHtmlDialog dialog(0x7c, applicationBaseUrl() + "/Error/ReportDialog.aspx", 0);
			dialog.DoModal();
			break;
		}
		case RBX::DebugSettings::Report:
			CApp::uploadErrorFiles(applicationBaseUrl() + "/Error/Dmp.ashx");
			break;
		}
	}
}

int CRobloxApp::Run()
{
	RBX::Security::Impersonator impersonator(RBX::Security::LocalGUI);
	return CWinApp::Run();
}

class NativeAtlModule
{
public:
	HRESULT RegisterServer(BOOL, const CLSID*);
}; // 0044bea0

class NativeClassRegistration
{
public:
	NativeClassRegistration();
}; // 005c3ca0

extern CString nativeCrashReportText;                    // 0096dcf0
extern NativeAtlModule nativeAtlModule;                  // 0096dbb4
extern HRESULT(__stdcall* nativeRegistrationCallback)(); // 0096dd00
extern int nativeStartupMode;                            // 0096d358

namespace RBX
{
	void setHttpTransportMode(int);
} // 00569910 (util/HttpTransportState.cpp)

void nativeProfilerEnable(bool);                // 005c3f00
void nativeInitializeTypes();                   // 004448f0
void nativeInitializeCom();                     // 004495a0
void nativeRegisterNames1();                    // 0041b8a0
void nativeRegisterNames2();                    // 0041bb70
void nativeRegisterNames3();                    // 0041bc40
void nativeInitializeCallbacks();               // 0044cbb0
void __stdcall nativeSetRegistrationMode(bool); // 0044d150

BOOL CRobloxApp::InitInstance()
{
	try
	{
		RBX::setHttpTransportMode(0);
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "ROBLOX InitInstance");
		RBX::Security::Impersonator impersonator(RBX::Security::LocalGUI);
		errorUploader.reset(new ErrorUploader);
		InitCommonControls();
		if (!CWinApp::InitInstance())
			return FALSE;
		{
			CVersionInfo versionInfo;
			CString fileName;
			AfxGetModuleShortFileName(m_hInstance, fileName);
			versionInfo.Load(fileName);
			version = versionInfo.GetFileVersionAsString();
		}
		{
			ATL::CRegKey key;
			if (key.Open(HKEY_CURRENT_USER, "Software\\ROBLOX Corporation\\Roblox", KEY_READ) == ERROR_SUCCESS)
			{
				DWORD crashReport = 1;
				key.QueryDWORDValue("CrashReport", crashReport);
				const DWORD enabled = crashReport;
				nativeCrashReportText.ReleaseBuffer();
				if (enabled)
					logManager.startCrashReporter();
			}
			else
				logManager.startCrashReporter();
		}
		if (!AfxOleInit())
		{
			AfxMessageBox(100, 0, (UINT)-1);
			return FALSE;
		}
		nativeInitializeCom();
		CRobloxCommandLineInfo cmdInfo;
		ParseCommandLine(cmdInfo);
		if (cmdInfo.m_nShellCommand == CCommandLineInfo::AppUnregister)
		{
			nativeSetRegistrationMode(false);
			if (!nativeRegistrationCallback || SUCCEEDED(nativeRegistrationCallback()))
				ATL::AtlComModuleUnregisterServer(&ATL::_AtlComModule, TRUE, NULL);
			return FALSE;
		}
		if (cmdInfo.m_nShellCommand == CCommandLineInfo::AppRegister)
		{
			nativeSetRegistrationMode(true);
			nativeAtlModule.RegisterServer(TRUE, NULL);
			return FALSE;
		}
		nativeProfilerEnable(true);
		nativeInitializeTypes();
		static NativeClassRegistration classes;
		nativeRegisterNames1();
		nativeRegisterNames2();
		RBX::Network::API::init(version.c_str());
		AfxEnableControlContainer(NULL);
		initializeSettings();
		nativeInitializeCallbacks();
		CRenderSettings& renderSettings = CRenderSettings::singleton();
		if (!nativeStartupMode)
			nativeStartupMode = renderSettings.graphicsMode;
		if (nativeStartupMode == CRenderSettings::NoGraphics)
			cmdInfo.noStartPage = true;
		nativeRegisterNames3();
		if (cmdInfo.m_bRunEmbedded || cmdInfo.m_bRunAutomated)
		{
			m_pDocManager = new CIDEDocManager(cmdInfo.noStartPage);
			if (FAILED(ATL::AtlComModuleRegisterClassObjects(
			        &ATL::_AtlComModule, CLSCTX_LOCAL_SERVER, REGCLS_MULTIPLEUSE)))
				return FALSE;
			return TRUE;
		}
		if (cmdInfo.embeddedIde)
		{
			m_pDocManager = new CBrowserDocManager;
			return ProcessShellCommand(cmdInfo);
		}
		m_pDocManager = new CIDEDocManager(cmdInfo.noStartPage);
		if (!initializeFramework(false) ||
		    FAILED(ATL::AtlComModuleRegisterClassObjects(&ATL::_AtlComModule, CLSCTX_LOCAL_SERVER, REGCLS_MULTIPLEUSE)))
			return FALSE;
		if (cmdInfo.m_nShellCommand == CCommandLineInfo::FileNew)
		{
			if (cmdInfo.files.size())
			{
				ProcessShellCommand(cmdInfo);
				return openFiles(cmdInfo.files.begin(), cmdInfo.files.end());
			}
			if (!cmdInfo.noStartPage)
				initializeEmptyDocument();
			return TRUE;
		}
		if (cmdInfo.m_nShellCommand == CCommandLineInfo::FileOpen)
			return ProcessShellCommand(cmdInfo) && openFiles(cmdInfo.files.begin(), cmdInfo.files.end());
		return ProcessShellCommand(cmdInfo);
	}
	catch (const std::runtime_error& error)
	{
		LogManager::ReportException(error);
		AfxMessageBox(error.what(), MB_ICONSTOP, 0);
		return FALSE;
	}
}

int CRobloxApp::ExitInstance()
{
	RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "ROBLOX ExitInstance");
	ATL::AtlComModuleRevokeClassObjects(&ATL::_AtlComModule);
	return CWinApp::ExitInstance();
}

namespace RBX
{
	const char* get_thread_name();
}

void CRobloxApp::initializeEmptyDocument()
{
	static_cast<CIDEDocManager*>(m_pDocManager)->templates[0]->OpenDocumentFile(NULL, TRUE);
}

void CScriptDoc::setScript(boost::shared_ptr<RBX::Script> value) // 0044a9c0
{
	script = value;
	SetTitle(value->getName().c_str());
	UpdateAllViews(NULL, 1, NULL);
}

void CRobloxApp::openScript(boost::shared_ptr<RBX::Script> script) // 0044ae00
{
	CIDEDocManager* manager = static_cast<CIDEDocManager*>(m_pDocManager);
	CScriptDoc* document = static_cast<CScriptDoc*>(manager->templates[2]->OpenDocumentFile(NULL, TRUE));
	document->setScript(script);
}

BOOL CRobloxApp::openFile(std::string file)
{
	CIDEDocManager* manager = static_cast<CIDEDocManager*>(m_pDocManager);
	CDocTemplate* documents = manager->templates[1];
	for (POSITION position = documents->GetFirstDocPosition(); position;)
	{
		CRobloxDoc* document = static_cast<CRobloxDoc*>(documents->GetNextDoc(position));
		if (!document->loadFromString(file))
			return FALSE;
	}
	return TRUE;
}

namespace RBX
{
	const char* get_thread_name();
}

BOOL CRobloxApp::initializeFramework(bool fullscreen)
{
	if (m_pMainWnd)
	{
		if (!m_pMainWnd->IsWindowVisible())
			static_cast<CMainFrame*>(m_pMainWnd)->showFrame(m_nCmdShow);
		return m_pMainWnd->m_hWnd != NULL;
	}
	CMainFrame* frame = new CMainFrame;
	if (!frame)
		return FALSE;
	if (!frame->LoadFrame(0x80, WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, NULL, NULL))
		return FALSE;
	if (fullscreen)
		frame->hideEditorChrome();
	else
		frame->showEditorChrome(false);
	frame->DragAcceptFiles();
	frame->showFrame(m_nCmdShow);
	m_pMainWnd = frame;
	if (!m_atomApp && !m_atomSystemTopic)
		EnableShellOpen();
	return TRUE;
}

void nativeLogGlobalSettings();       // 0044c620

void CRobloxApp::initializeSettings()
{
	SetRegistryKey("ROBLOX Corporation");
	LoadStdProfileSettings(6);

	CXTPPropExchangeXMLNode px(TRUE, NULL, "Settings");
	px.SetCompactMode(FALSE);

	CString moduleFileName;
	AfxGetModuleShortFileName(AfxGetApp()->m_hInstance, moduleFileName);
	ATL::CPath path(moduleFileName);
	path.RemoveFileSpec();
	px.LoadFromFile(path.m_strPath + "\\AppSettings.xml");

	{
		BOOL silent = TRUE;
		if (!PX_Bool(&px, "SilentCrashReport", silent) || silent)
		{
			silent = FALSE;
			ATL::CRegKey key;
			if (key.Open(HKEY_CURRENT_USER, "Software\\ROBLOX Corporation\\Roblox", KEY_READ) == ERROR_SUCCESS)
			{
				DWORD value = 0;
				key.QueryDWORDValue("SilentCrashReport", value);
				silent = value;
				nativeCrashReportText.ReleaseBuffer();
			}
		}
		silentCrashReport = silent != FALSE;
	}

	PX_String(&px, "BaseUrl", nativeCrashReportText);
	if (nativeCrashReportText.IsEmpty())
	{
		ATL::CRegKey key;
		if (key.Open(HKEY_LOCAL_MACHINE, "Software\\Roblox", KEY_READ) == ERROR_SUCCESS)
		{
			ULONG length = 1024;
			key.QueryStringValue("BaseUrl", nativeCrashReportText.GetBuffer(1024), &length);
			nativeCrashReportText.ReleaseBuffer();
		}
	}

	CString contentFolder;
	PX_String(&px, "ContentFolder", contentFolder);
	if (!contentFolder.IsEmpty())
	{
		ATL::CPath assetFolder;
		assetFolder.Combine(path, contentFolder);
		RBX::ContentProvider::setAssetFolder(assetFolder); // static 00560590: no singleton() call in 0044c760
	}

	CRenderSettings::singleton();
	AuthoringSettings::singleton();
	RBX::DebugSettings::singleton();
	RBX::GameSettings::singleton();
	RBX::GlobalSettings::singleton()->loadState();
	nativeLogGlobalSettings();
}

CRobloxApp theApp;

#pragma comment(linker, "/alternatename:?nativeAtlModule@@3VNativeAtlModule@@A=?_AtlModule@@3VCRobloxModule@@A")
#pragma comment(linker, "/alternatename:?RegisterServer@NativeAtlModule@@QAEJHPBU_GUID@@@Z=?RegisterServer@?$CAtlModuleT@VCAtlMfcModule@ATL@@@ATL@@QAEJHPBU_GUID@@@Z")

typedef unsigned int size_t;
void* __cdecl operator new(size_t);
void __cdecl operator delete(void*);

extern void(__thiscall* stringConstruct)(void*, const char*);
extern void(__thiscall* stringDestroy)(void*);

struct String
{
	char storage[28];

	String(const char* text) { stringConstruct(this, text); }

	~String() { stringDestroy(this); }
};

struct Source
{
	virtual void slot0() = 0;
	virtual const char* text() = 0;
};

struct Product
{
	virtual ~Product();
	char storage[36];

	Product(const String&);
};

struct Holder
{
	Product* value;

	void replace(Product* p)
	{
		Product* old = value;
		value = p;
		if (old)
			delete old;
	}
};

extern Holder current;

void __cdecl update(Source* source)
{
	current.replace(new Product(String(source->text())));
}

extern CRobloxDoc* activeRobloxDoc;                        // 0096c238 (ActiveDocumentData.cpp)
void setActiveDocument(bool active, CRobloxDoc* document); // 00405aa0 (ActiveDocument.cpp)

boost::scoped_ptr<std::exception> pendingPlayError; // 0096dcf4

void setPendingPlayError(const std::exception& e)
{
	pendingPlayError.reset(new std::runtime_error(e.what()));
}

void throwPendingPlayError()
{
	if (pendingPlayError)
	{
		std::runtime_error error(pendingPlayError->what());
		pendingPlayError.reset();
		throw error;
	}
}

CDocument* CRbxPlayDocTemplate::getPlayDocument()
{
	if (playDocument == NULL)
	{
		pendingPlayError.reset();
		CDocument* document = openDocumentFile(NULL, TRUE);
		try
		{
			throwPendingPlayError();
		}
		catch (...)
		{
			AfxMessageBox(AFX_IDP_FAILED_TO_CREATE_DOC);
			if (document)
				document->OnCloseDocument();
			throw;
		}
		if (document == NULL)
		{
			if (!lastError.IsEmpty())
				throw std::runtime_error((LPCTSTR)lastError);
			throw std::runtime_error("OpenDocumentFile returned NULL");
		}
		playDocument = document;
		return document;
	}
	else
	{
		if (!playDocument->SaveModified())
			throw std::runtime_error("User cancelled");
		SetDefaultTitle(playDocument);
		if (!playDocument->OnNewDocument())
			throw std::runtime_error("CDocument::OnNewDocument returned FALSE");
		if (activeRobloxDoc == playDocument)
			setActiveDocument(true, activeRobloxDoc);
		POSITION pos = playDocument->GetFirstViewPosition();
		while (pos)
		{
			CView* view = playDocument->GetNextView(pos);
			pendingPlayError.reset();
			::SendMessage(view->m_hWnd, WM_INITIALUPDATE, 0, 0);
		}
		return playDocument;
	}
}

// 0044bbf0: the app forwards to its play template (CIDEDocManager +0x24, INFERRED from src/2008-06/0044bbf0.cpp).
struct PlayApp : CWinApp
{
	CRobloxDoc* getPlay();
};

CRobloxDoc* PlayApp::getPlay()
{
	CRbxPlayDocTemplate* playTemplate =
	    *reinterpret_cast<CRbxPlayDocTemplate**>(reinterpret_cast<char*>(m_pDocManager) + 0x24);
	return static_cast<CRobloxDoc*>(playTemplate->getPlayDocument());
}

#undef _RELEASEASSERT // 0044bff0 builds each Property without RBXASSERT(isMemberOf) (as NetworkReplicator2008StatsItem.cpp)

CString applicationBaseUrl();

template<>
inline RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator& RBX::Reflection::
    MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator::operator++()
{
	++iter;
	return *this;
}

namespace
{
	void writeCategory(const char* category, std::stringstream* stream, const RBX::Reflection::ConstProperty& property)
	{
		if (property.getDescriptor().category == category)
		{
			*stream << property.getDescriptor().name.c_str();
			*stream << ':';
			*stream << property.getStringValue();
			*stream << ';';
		}
	}
}

// INFERRED: in this unit the Http temporary's destructor is inline (0044cda2: additionalHeaders then url destroyed in place,
struct HttpInlineTwin
{
	const std::string url;
	std::string additionalHeaders;

	explicit HttpInlineTwin(const std::string& u) : url(u) {}
};

void nativeInitializeCallbacks()
{
	std::string urlText(applicationBaseUrl() + "/Game/MachineConfiguration.ashx");
	std::string response;
	try
	{
		std::stringstream stream;
		RBX::DebugSettings& debugSettings = RBX::DebugSettings::singleton();
		std::for_each(debugSettings.properties_begin(), debugSettings.properties_end(),
		    boost::bind(writeCategory, "Profile", &stream, _1));
		CRenderSettings& renderSettings = CRenderSettings::singleton();
		std::for_each(renderSettings.properties_begin(), renderSettings.properties_end(),
		    boost::bind(writeCategory, "General", &stream, _1));
		stream.flush();
		HttpInlineTwin http(urlText);
		reinterpret_cast<RBX::Http*>(&http)->post(stream, false, response);
	}
	catch (std::exception&)
	{
	}
}

struct RbxPlayDocTemplateLayout : CRbxPlayDocTemplate
{
	static void check();
};

void RbxPlayDocTemplateLayout::check()
{
	typedef char DocSize[sizeof(CRbxDocTemplate) == 0x90 ? 1 : -1];
	typedef char MultiSize[sizeof(CMultiDocTemplate) == 0x90 ? 1 : -1];
	typedef char PlaySize[sizeof(CRbxPlayDocTemplate) == 0x98 ? 1 : -1];
	typedef char PlayDocument[offsetof(RbxPlayDocTemplateLayout, playDocument) == 0x90 ? 1 : -1];
	typedef char LastError[offsetof(RbxPlayDocTemplateLayout, lastError) == 0x94 ? 1 : -1];
	typedef char Untitled[offsetof(RbxPlayDocTemplateLayout, m_nUntitledCount) == 0x8c ? 1 : -1];
}

CDocTemplate* NativeAppLeaves2008MakeDocTemplate(UINT id, CRuntimeClass* doc, CRuntimeClass* frame, CRuntimeClass* view)
{
	return new CRbxDocTemplate(id, doc, frame, view);
}

CDocTemplate* NativeAppLeaves2008MakePlayDocTemplate(
    UINT id, CRuntimeClass* doc, CRuntimeClass* frame, CRuntimeClass* view)
{
	return new CRbxPlayDocTemplate(id, doc, frame, view);
}

struct EventHandlerLayout : EventHandler
{
	static void check();
};

void EventHandlerLayout::check()
{
	typedef char Size[sizeof(EventHandler) == 0x30 ? 1 : -1];
	typedef char Handler[offsetof(EventHandlerLayout, handler) == 0x08 ? 1 : -1];
	typedef char RefCount[offsetof(EventHandlerLayout, refCount) == 0x28 ? 1 : -1];
}

struct RobloxCrashReporterLayout : RobloxCrashReporter
{
	static void check();
};

void RobloxCrashReporterLayout::check()
{
	typedef char Size[sizeof(RobloxCrashReporter) == 0x7d0 ? 1 : -1];
	typedef char Controls[offsetof(RobloxCrashReporterLayout, controls) == 0x04 ? 1 : -1];
	typedef char AppName[offsetof(RobloxCrashReporterLayout, controls.appName) == 0x08 ? 1 : -1];
	typedef char AppVersion[offsetof(RobloxCrashReporterLayout, controls.appVersion) == 0x88 ? 1 : -1];
	typedef char Path[offsetof(RobloxCrashReporterLayout, controls.pathToMinidump) == 0x108 ? 1 : -1];
	typedef char Type[offsetof(RobloxCrashReporterLayout, controls.minidumpType) == 0x7cc ? 1 : -1];
}

extern CRobloxApp theApp;

CFrameWnd* CRbxDocTemplate::CreateNewFrame(CDocument* document, CFrameWnd* other)
{
	theApp.initializeFramework(true);
	return CMultiDocTemplate::CreateNewFrame(document, other);
}

// ---- merged from AppStartupState.cpp ----
int nativeStartupMode;
long(__stdcall* nativeRegistrationCallback)();

// ---- merged from CrashReportState.cpp ----
CString nativeCrashReportText;

// ---- merged from DhtmlDescriptorAliases.cpp ----
#pragma comment(linker, "/alternatename:?nativeRegisterNames1@@YAXXZ=?classDescriptor@?$Described@VDHTMLWindow@@$1?sDHTMLWindow@@3PADAV?$NonFactoryProduct@VInstance@RBX@@$1?sDHTMLWindow@@3PADA@RBX@@@Reflection@RBX@@SAAAVClassDescriptor@23@XZ")
#pragma comment(linker, "/alternatename:?nativeRegisterNames2@@YAXXZ=?classDescriptor@?$Described@VDHTMLWindowService@@$1?sDHTMLWindowService@@3PADAV?$FactoryProduct@VDHTMLWindowService@@VInstance@RBX@@$1?sDHTMLWindowService@@3PADA@RBX@@@Reflection@RBX@@SAAAVClassDescriptor@23@XZ")

// ---- merged from LogArchive.cpp ----
std::string archiveFile(const char* file, std::string folder)
{
	ATL::CPath destination(file);
	destination.RemoveFileSpec();
	destination.Append(folder.c_str());
	if (!destination.FileExists())
		_mkdir(destination);
	ATL::CPath filename(file);
	filename.StripPath();
	destination.Append(filename);
	if (!MoveFileA(file, destination))
		DeleteFileA(file);
	return std::string(destination);
}

CBrowserDocManager::CBrowserDocManager()
{
	browserTemplate = new CSingleDocTemplate(
	    0xb9, RUNTIME_CLASS(CBrowserDoc), RUNTIME_CLASS(CBrowserFrameWnd), RUNTIME_CLASS(CPlayBrowserView));
	AddDocTemplate(browserTemplate);
}

const char* currentThreadName();

LogManager::LogManager(const char* label) : log(0), threadId(GetCurrentThreadId()), name(label) {}

ThreadLogManager::ThreadLogManager() : LogManager(currentThreadName()) {}

namespace
{
	boost::thread_specific_ptr<ThreadLogManager>* threadLogs;
	boost::once_flag threadLogsOnce = BOOST_ONCE_INIT;

	void initializeThreadLogs()
	{
		static boost::thread_specific_ptr<ThreadLogManager> storage;
		threadLogs = &storage;
	}
}

ThreadLogManager* currentThreadLogManager()
{
	boost::call_once(initializeThreadLogs, threadLogsOnce);
	ThreadLogManager* manager = threadLogs->get();
	if (!manager)
	{
		manager = new ThreadLogManager;
		threadLogs->reset(manager);
	}
	return manager;
}

void w5_carray_insert(CArray<int, int>& a)
{
	a.InsertAt(1, 2, 3);
}

namespace RBX
{
	void registerBodyMovers();   // 00630860
	void registerValueClasses(); // 00637ae0
}

NativeClassRegistration::NativeClassRegistration()
{
	using namespace RBX;
	Accoutrement::classDescriptor();
	Backpack::classDescriptor();
	BodyColors::classDescriptor();
	ClickDetector::classDescriptor();
	ControllerService::classDescriptor();
	Explosion::classDescriptor();
	Flag::classDescriptor();
	FlagStand::classDescriptor();
	FlagStandService::classDescriptor();
	ForceField::classDescriptor();
	GameSettings::classDescriptor();
	GeometryService::classDescriptor();
	GlobalSettings::classDescriptor();
	Hat::classDescriptor();
	Hint::classDescriptor();
	Humanoid::classDescriptor();
	Instance::classDescriptor();
	RunService::classDescriptor();
	Hopper::classDescriptor();
	LocalBackpack::classDescriptor();
	LocalBackpackItem::classDescriptor();
	LocalScript::classDescriptor();
	Message::classDescriptor();
	Selection::classDescriptor();
	ShirtGraphic::classDescriptor();
	Shirt::classDescriptor();
	Pants::classDescriptor();
	Seat::classDescriptor();
	Sparkles::classDescriptor();
	StarterPackService::classDescriptor();
	Stats::StatsService::classDescriptor();
	Visit::classDescriptor();
	DebrisService::classDescriptor();
	TimerService::classDescriptor();
	SpawnerService::classDescriptor();
	ContentProvider::classDescriptor();
	ChangeHistoryService::classDescriptor();
	Glue::classDescriptor();
	Motor::classDescriptor();
	Rotate::classDescriptor();
	RotateP::classDescriptor();
	RotateV::classDescriptor();
	Snap::classDescriptor();
	Weld::classDescriptor();
	MotorFeature::classDescriptor();
	Hole::classDescriptor();
	registerSound(); // 005bbeb0 (call at 005c3d89; AppUnit5B4SoundReflection.cpp)
	registerBodyMovers();
	registerValueClasses();
}


// ---- merged from Roblox.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "CRobloxDHtmlDialog.h"
#include <exdispid.h>
#include "CRobloxControlColorSelector.h"
#include "v8datamodel/BrickColor.h"
#include <atlbase.h>
#include "ErrorUploaderState.h"
#include "util/standardout.h"

int nativeDHTMLWindowServiceSize()
{
	return sizeof(DHTMLWindowService);
}

int nativeDHTMLWindowServiceInstanceSize()
{
	return sizeof(RBX::Instance);
}





int nativeIDEDocManagerSize()
{
	return sizeof(CIDEDocManager);
}

IMPLEMENT_DYNAMIC(CRobloxDHtmlDialog, CDHtmlDialog)

BEGIN_EVENTSINK_MAP(CRobloxDHtmlDialog, CDHtmlDialog)
ON_EVENT(CRobloxDHtmlDialog, 102, DISPID_BEFORENAVIGATE2, BeforeNavigate2,
    VTS_DISPATCH VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PBOOL)
ON_EVENT(CRobloxDHtmlDialog, 102, DISPID_WINDOWCLOSING, WindowClosing, VTS_BOOL VTS_PBOOL)
END_EVENTSINK_MAP()

__declspec(noinline) HRESULT __cdecl checkDialogUrl(const char* url)
{
	return RBX::Http::trustCheck(url) ? S_OK : E_FAIL;
}

CRobloxDHtmlDialog::CRobloxDHtmlDialog(UINT dialog, UINT html, CWnd* parent) : CDHtmlDialog(dialog, html, parent)
{
	m_bUseHtmlTitle = TRUE;
	SetHostFlags(m_dwHostFlags | 0x01844013);
}

CRobloxDHtmlDialog::CRobloxDHtmlDialog(UINT dialog, const char* location, CWnd* parent)
    : CDHtmlDialog(dialog, 0x72, parent),
      url(location)
{
	m_bUseHtmlTitle = TRUE;
	SetHostFlags(m_dwHostFlags | 0x01844013);
}

int CRobloxDHtmlDialog::OnInitDialog(void)
{
	CDHtmlDialog::OnInitDialog();
	if (url.length() != 0)
	{
		const char* (std::string::*pc)() const = &std::string::c_str;
		Navigate((url.*pc)(), 0, 0, 0, 0, 0);
		return 0;
	}
	return 1;
}

BOOL CRobloxDHtmlDialog::IsExternalDispatchSafe()
{
	return TRUE;
}

void CRobloxDHtmlDialog::BeforeNavigate2(
    LPDISPATCH browser, VARIANT* location, VARIANT*, VARIANT*, VARIANT*, VARIANT*, BOOL* cancel)
{
	extern long __cdecl checkDialogUrl(const char*);
	CString address(location->bstrVal);
	const char* (ATL::CSimpleStringT<char, 1>::*text)() const = &ATL::CSimpleStringT<char, 1>::operator const char*;
	if (checkDialogUrl((address.*text)()))
		*cancel = 1;
	else
		OnBeforeNavigate(browser, (address.*text)());
}

void CRobloxDHtmlDialog::WindowClosing(BOOL, BOOL* cancel)
{
	*cancel = -1;
	CString result;
	DDX_DHtml_ElementText("DialogResult", DISPID_A_VALUE, result, TRUE);
	const char* (ATL::CSimpleStringT<char, 1>::*text)() const = &ATL::CSimpleStringT<char, 1>::operator const char*;
	if (result.Compare("") != 0 && atoi((result.*text)()) == 1)
		OnOK();
	else
		OnCancel();
}

void reportDocumentException(const std::exception& error); // 00428850 (DocumentException.cpp)

BOOL CIDEDocManager::DoPromptFileName(
    CString& fileName, UINT nIDSTitle, DWORD lFlags, BOOL bOpenFileDialog, CDocTemplate* pTemplate)
{
	if (pTemplate == NULL)
		pTemplate = playTemplate;
	return CDocManager::DoPromptFileName(fileName, nIDSTitle, lFlags, bOpenFileDialog, pTemplate);
}

void CIDEDocManager::OnFileNew()
{
	pendingPlayError.reset();
	CDocument* document = playTemplate->OpenDocumentFile(NULL, TRUE);
	try
	{
		throwPendingPlayError();
	}
	catch (std::exception& e)
	{
		reportDocumentException(e);
		AfxMessageBox(AFX_IDP_FAILED_TO_CREATE_DOC);
		if (document)
			document->OnCloseDocument();
	}
}

namespace RBX
{
	const char* get_thread_name();
}

extern CRobloxApp theApp; // 0096dbe0 (ecx of the 00449bf0 call in 0044a170)

void CRbxPlayDocTemplate::RemoveDocument(CDocument* pDoc)
{
	CMultiDocTemplate::RemoveDocument(pDoc);
	if (pDoc == playDocument)
		playDocument = 0;
}

CDocument* CRbxPlayDocTemplate::openDocumentFile(LPCTSTR lpszPathName, BOOL bMakeVisible)
{
	lastError = "";
	CDocument* pDocument = CreateNewDocument();
	if (pDocument == NULL)
	{
		lastError = "CDocTemplate::CreateNewDocument returned NULL";
		AfxMessageBox(AFX_IDP_FAILED_TO_CREATE_DOC);
		return NULL;
	}

	BOOL bAutoDelete = pDocument->m_bAutoDelete;
	pDocument->m_bAutoDelete = FALSE;
	CFrameWnd* pFrame = CreateNewFrame(pDocument, NULL);
	pDocument->m_bAutoDelete = bAutoDelete;
	if (pFrame == NULL)
	{
		lastError = "CreateNewFrame returned NULL";
		AfxMessageBox(AFX_IDP_FAILED_TO_CREATE_DOC);
		delete pDocument;
		return NULL;
	}

	if (lpszPathName == NULL)
	{
		SetDefaultTitle(pDocument);
		if (!bMakeVisible)
			pDocument->m_bEmbedded = TRUE;
		if (!pDocument->OnNewDocument())
		{
			lastError = "CDocument::OnNewDocument returned FALSE";
			pFrame->DestroyWindow();
			return NULL;
		}
		m_nUntitledCount++;
	}
	else
	{
		CWaitCursor wait;
		if (!pDocument->OnOpenDocument(lpszPathName))
		{
			lastError = "CDocument::OnNewDocument returned FALSE (v2)";
			pFrame->DestroyWindow();
			return NULL;
		}
		pDocument->SetPathName(lpszPathName);
	}

	InitialUpdateFrame(pFrame, pDocument, bMakeVisible);
	return pDocument;
}

extern CString applicationBaseUrlText;

void nativeCommandLineBaseUrl(CString value)
{
	applicationBaseUrlText = value;
}

void CRobloxCommandLineInfo::ParseParam(const char* parameter, BOOL flag, BOOL last)
{
	if (flag28)
	{
		nativeCommandLineBaseUrl(parameter);
		flag28 = false;
		ParseLast(last);
		return;
	}
	if (flag29)
	{
		{
			std::string value(parameter);
			files.push_back(value);
		}
		flag29 = false;
		ParseLast(last);
		return;
	}
	if (flag)
	{
		if (CString("No3D").CompareNoCase(parameter) == 0)
		{
			noStartPage = true;
			ParseLast(last);
			return;
		}
		if (CString("Browser").CompareNoCase(parameter) == 0)
		{
			embeddedIde = true;
			ParseLast(last);
			return;
		}
		if (CString("BaseUrl").CompareNoCase(parameter) == 0)
		{
			flag28 = true;
			ParseLast(last);
			return;
		}
		if (CString("Script").CompareNoCase(parameter) == 0)
		{
			flag29 = true;
			ParseLast(last);
			return;
		}
	}
	CCommandLineInfo::ParseParam(parameter, flag, last);
}

CRobloxCommandLineInfo::CRobloxCommandLineInfo()
    : flag28(false),
      flag29(false),
      flag2a(false),
      flag2b(false),
      flag2c(false),
      flag2d(false),
      embeddedIde(false),
      noStartPage(false)
{
	if (__argc > 0)
	{
		std::string command;
		for (int i = 0; i < __argc; ++i)
		{
			if (i)
				command += " ";
			command += __argv[i];
		}
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, command.c_str());
	}
}

void destroyCommandLineInfo(CRobloxCommandLineInfo* info)
{
	info->CRobloxCommandLineInfo::~CRobloxCommandLineInfo();
}

IMPLEMENT_XTP_CONTROL(CRobloxControlColorSelector, CXTPControl)

int CRobloxControlColorSelector::nextColorId;
std::vector<CRobloxControlColorSelector::CColorInfo> CRobloxControlColorSelector::colors;

// Inlined into addColor and SetColor: both copy the BrickColor argument into a local first.
static COLORREF toColorRef(RBX::BrickColor color)
{
	return RGB(color.color3uint8().r, color.color3uint8().g, color.color3uint8().b);
}

void CRobloxControlColorSelector::addColor(RBX::BrickColor color)
{
	CColorInfo info(toColorRef(color), nextColorId++);
	info.strTip = color.name().c_str();
	colors.push_back(info);
}

CRobloxControlColorSelector::CRobloxControlColorSelector() : m_bColorPicked(false)
{
	if (colors.empty())
		std::for_each(RBX::BrickColor::colorPalette().begin(), RBX::BrickColor::colorPalette().end(), &addColor);
	m_nSelected = -1;
	m_clr = (COLORREF)-1;
	SetFlags(xtpFlagNoMovable);
	m_nPressed = -1;
}

COLORREF CRobloxControlColorSelector::GetColor() const
{
	return m_clr;
}

void CRobloxControlColorSelector::SetColor(COLORREF clr)
{
	m_clr = toColorRef(RBX::BrickColor::closest(G3D::Color3uint8(GetRValue(clr), GetGValue(clr), GetBValue(clr))));
	RedrawParent();
}

CSize CRobloxControlColorSelector::GetSize(CDC* /*pDC*/)
{
	return CSize(260, 132);
}

CRect CRobloxControlColorSelector::GetRect(int nIndex) const
{
	int x = nIndex % 8, y = nIndex / 8;
	return CRect(CPoint(2 + m_rcControl.left + x * 32, 2 + m_rcControl.top + y * 32), CSize(32, 32));
}

int CRobloxControlColorSelector::HitTest(CPoint point) const
{
	int nCount = (int)colors.size();
	if (!m_rcControl.PtInRect(point))
		return -1;
	for (int i = 0; i < nCount; i++)
	{
		if (GetRect(i).PtInRect(point))
			return i;
	}
	return -1;
}

void CRobloxControlColorSelector::Draw(CDC* pDC)
{
	int nCount = (int)colors.size();
	for (int i = 0; i < nCount; i++)
	{
		CRect rcButton = GetRect(i);
		if (i == m_nSelected || colors[i].clrButton == m_clr)
		{
			BOOL bPressed = GetPressed() && i == m_nSelected;
			GetPaintManager()->DrawRectangle(pDC, rcButton, i == m_nSelected, bPressed, GetEnabled(),
			    colors[i].clrButton == m_clr, FALSE, xtpBarTypeNormal, xtpBarPopup);
		}
		rcButton.DeflateRect(3, 3);
		if (GetEnabled())
			pDC->FillSolidRect(rcButton, colors[i].clrButton);
		pDC->Draw3dRect(rcButton, GetXtremeColor(COLOR_3DSHADOW), GetXtremeColor(COLOR_3DSHADOW));
	}
}

void CRobloxControlColorSelector::OnMouseMove(CPoint point)
{
	int nHit = HitTest(point);
	if (nHit != -1)
	{
		m_nSelected = nHit;
		RedrawParent();
	}
}

BOOL CRobloxControlColorSelector::OnSetSelected(int bSelected)
{
	if (!bSelected)
		m_nSelected = -1;
	return CXTPControl::OnSetSelected(bSelected);
}

void CRobloxControlColorSelector::OnExecute()
{
	if (m_nPressed != -1)
	{
		m_clr = colors[m_nPressed].clrButton;
		m_bColorPicked = true;
	}
	CXTPControl::OnExecute();
}

void CRobloxControlColorSelector::OnClick(BOOL bKeyboard, CPoint pt)
{
	if (!GetEnabled())
		return;
	int nHit = HitTest(pt);
	if (nHit == -1)
		return;
	m_nPressed = nHit;
	if (!bKeyboard)
		ClickToolBarButton();
	else
		OnExecute();
	m_nPressed = -1;
}

void CRobloxControlColorSelector::OnLButtonUp(CPoint point)
{
	if (GetEnabled() && m_pParent->GetPosition() == xtpBarPopup)
		OnClick(TRUE, point);
}

// INFERRED: standalone instance of std::basic_ostream<char>::sentry::~sentry (MSVC 2008 STL).
extern "C" void __fastcall fn_0044a3d0(std::ostream::sentry* self, int unusedEdx)
{
	self->~sentry();
}

template class std::_Vector_const_iterator<CRobloxControlColorSelector::CColorInfo,
    std::allocator<CRobloxControlColorSelector::CColorInfo> >;
template class std::_Vector_iterator<CRobloxControlColorSelector::CColorInfo,
    std::allocator<CRobloxControlColorSelector::CColorInfo> >;

template class boost::scoped_ptr<std::exception>;
template class std::_Container_base_aux_alloc_real<std::allocator<CRobloxControlColorSelector::CColorInfo> >;

#define _ATL_SINGLE_THREADED // n23 bdiff 00403f40/00402d20: target has no m_csMap lock calls

// Application registration helper called by CRobloxApp::InitInstance for AppRegister/AppUnregister.
// The target passes ATL::_pAtlModule, resource 103, and this two-entry APPID replacement map
// to CAtlModule::UpdateRegistryFromResourceS (004057f0).
void __stdcall nativeSetRegistrationMode(bool bRegister)
{
	ATL::_ATL_REGMAP_ENTRY regMapEntries[] = {{L"APPID", L"{A40F941A-3670-40DA-85B9-39A7F53511B9}"}, {NULL, NULL}};
	// INFERRED: the target forwards the full 32-bit bool argument slot without movzx.
	ATL::_pAtlModule->UpdateRegistryFromResourceS(103, *(BOOL*)&bRegister, regMapEntries);
}

ErrorUploader::ErrorUploader()
    : state(new data()),
      thread(boost::bind(&ErrorUploader::upload, state), "rbx_erroruploader")
{
}


RBX::worker_thread::work_result ErrorUploader::data::uploadNext(boost::shared_ptr<data> state)
{
	{
		std::string file;
		{
			boost::recursive_mutex::scoped_lock lock(state->sync);
			if (state->files.empty())
				return RBX::worker_thread::done;
			file = state->files.front();
		}
		try
		{
			std::string url = state->url + "?filename=" + file;
			std::fstream data(file.c_str(), std::ios_base::in | std::ios_base::binary);
			std::string response;
			RBX::Http(url).post(data, true, response);
		}
		catch (std::exception& e)
		{
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e);
		}
		{
			boost::recursive_mutex::scoped_lock lock(state->sync);
			state->files.pop();
		}
		return RBX::worker_thread::more;
	}
}
