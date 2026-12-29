// RobloxApp.cpp
// The MFC application: startup, settings, document templates, commands, dialogs, and explorer tree.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CApp.h"
#include "LogReports.h"
#include "CRobloxApp.h"
#include "security/SecurityContext.h"
#include "Network/API.h"
#include "CRobloxDHtmlDialog.h"
#include "CScriptEditor.h"
#include "v8datamodel/DebugSettings.h"
#include "CMainFrame.h"
#include "CRenderSettings.h"
#include "VersionInfo.h" // PJ Naughter CVersionInfo
#include "AuthoringSettings.h"
#include "Network/CrashReporter.h"
#include "v8datamodel/GameSettings.h"
#include "util/Http.h"
#include "EventHandler.h"
#include "DHTMLWindow.h"
#include "CBrowserView.h"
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
#include "humanoid/Humanoid.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/Seat.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Feature.h"
#include "util/Sound.h"
#include <exdispid.h>
#include "CRobloxControlColorSelector.h"
#include "CChildFrame.h"
#include "CRobloxView.h"
#include "CRobloxReportView.h"
#include "CObjectBrowser.h"
#include "RobloxResource.h"
#include "v8tree/PropertyChanged.h"
#include "v8datamodel/DataModel.h"
#include "reflection/Metadata.h"
#include "CSelectionTreeCtrl.h"
#include "CRobloxDoc.h"
#include "v8datamodel/Workspace.h"
#include "util/scopedassign.h"
#include "v8tree/ServiceFind.h"
#include "v8tree/InstanceAncestry.h"
#include "CInstanceExplorer.h"

// CRbxDocTemplate (RTTI of vtable 00816684: CRbxDocTemplate : CMultiDocTemplate : CDocTemplate : CCmdTarget :
// CObject). No CRuntimeClass (no DECLARE_DYNAMIC: slot 0 is CMultiDocTemplate's GetRuntimeClass).
// sizeof 0x90 == sizeof(CMultiDocTemplate): CIDEDocManager::CIDEDocManager(bool) 00449910 news 0x90 three times,
// calls CMultiDocTemplate::CMultiDocTemplate(id, doc, frame, view) and stores only vptr 00816684, so the
// constructor is inline and adds no members. The implicit destructor is inline (??_G 0044a1a0 calls
// ~CMultiDocTemplate directly).
class CRbxDocTemplate : public CMultiDocTemplate
{
public:
    CRbxDocTemplate(UINT nIDResource, CRuntimeClass* pDocClass, CRuntimeClass* pFrameClass,
                    CRuntimeClass* pViewClass)
        : CMultiDocTemplate(nIDResource, pDocClass, pFrameClass, pViewClass)
    {
    }
    // slot 30 (0044a170): makes sure the IDE main frame exists before CDocTemplate::CreateNewFrame.
    virtual CFrameWnd* CreateNewFrame(CDocument* pDoc, CFrameWnd* pOther);
};

// CRbxPlayDocTemplate (RTTI of vtable 0081671c: CRbxPlayDocTemplate : CRbxDocTemplate). sizeof 0x98: 00449910
// news 0x98, calls CMultiDocTemplate::CMultiDocTemplate, stores vptr 0081671c, +0x90 = 0 and constructs a CString
// at +0x94 (mfc90 #316); ??_G 0044a1c0 destroys +0x94 (mfc90 #601) then ~CMultiDocTemplate.
class CRbxPlayDocTemplate : public CRbxDocTemplate
{
public:
    CRbxPlayDocTemplate(UINT nIDResource, CRuntimeClass* pDocClass, CRuntimeClass* pFrameClass,
                        CRuntimeClass* pViewClass)
        : CRbxDocTemplate(nIDResource, pDocClass, pFrameClass, pViewClass), playDocument(0)
    {
    }
    // slot 26 (004496f0): forgets playDocument when that document is removed.
    virtual void RemoveDocument(CDocument* pDoc);
    // 00449720 (non-virtual; called from 0044b9a0): CMultiDocTemplate::OpenDocumentFile that records each failure
    // text in lastError ("" on entry).
    CDocument* openDocumentFile(LPCTSTR lpszPathName, BOOL bMakeVisible);
    // 0044b9a0 (non-virtual; reached through the tail-jump 0044bbf0 via the doc manager's +0x24 template): opens the
    // play document on first use (openDocumentFile(NULL, TRUE)), otherwise reuses playDocument (SaveModified,
    // SetDefaultTitle, OnNewDocument, WM_INITIALUPDATE to each view). Name provisional.
    CDocument* getPlayDocument();

    CDocument* playDocument;   // +0x90 (compared/cleared by 004496f0; read and set by 0044b9a0)
    CString lastError;         // +0x94 (assigned by 00449720; IsEmpty-tested by 0044b9a0)
};

// Global error carried out of the play-document open (0096dcf4): a polymorphic pointer whose slot 0 is the deleting
// destructor (push 1) and slot 1 what() (0044ab30 builds a std::string from it); reset() loads the old pointer,
// stores 0, then deletes (the boost::scoped_ptr swap order); its atexit destructor 007fadf0 is `if (p) delete p`.
// The static initializer 007ef860 registers that destructor. Name provisional.
extern boost::scoped_ptr<std::exception> pendingPlayError;
// 0044aa70 (cdecl): pendingPlayError.reset(new std::runtime_error(e.what())) (operator new(0x28) ==
// sizeof(std::runtime_error)). Name provisional.
void setPendingPlayError(const std::exception& e);
// 0044ab30 (cdecl): if pendingPlayError is set, copy its what() into a std::runtime_error, reset it, throw the copy.
// Name provisional.
void throwPendingPlayError();

class CIDEDocManager : public CDocManager {
    friend class CRobloxApp;
public:
    union {
        CDocTemplate* templates[4];
        struct {
            CRbxDocTemplate* browserTemplate;
            CRbxPlayDocTemplate* playTemplate;
            CRbxDocTemplate* scriptTemplate;
            CRbxDocTemplate* objectBrowserTemplate;
        };
    };
    CIDEDocManager(bool);
    virtual BOOL DoPromptFileName(CString& fileName, UINT nIDSTitle, DWORD lFlags, BOOL bOpenFileDialog,
                                  CDocTemplate* pTemplate);
    virtual void OnFileNew();
};

// CRobloxModule (RTTI of vtable 00816a28: CRobloxModule : CAtlMfcModule : CAtlModuleT<CAtlMfcModule> : CAtlModule :
// _ATL_MODULE70 at +4). sizeof 0x2c == sizeof(CAtlMfcModule): the one instance is the global at 0096dbb4 and the
// next global (theApp) starts at 0096dbe0. Its dynamic initializer 007ef7d0 is the inline CAtlModule constructor
// (_pAtlModule = this, m_csStaticDataInitAndTypeInfo.Init() at +0x10, cbSize = 0x24 or m_bInitFailed) followed by
// the vptr store 00816a28 and atexit(007fae10), so CRobloxModule declares no constructor or members of its own.
// Vtable slots: 0 ??_G 0044be40 (inline ~CAtlModule -> Term), 1-3 CAtlMfcModule Lock/Unlock/GetLockCount
// (0044b950/0044b960/0044b970), 4 CAtlModule::GetGITPtr 0044b900, 5 CAtlModuleT::AddCommonRGSReplacements
// 0044b980 (L"APPID" with the default GetAppId() L""): no override, so no DECLARE_REGISTRY_APPID_RESOURCEID.
class CRobloxModule : public ATL::CAtlMfcModule
{
};

// 0096dbb4. The variable name is the ATL wizard convention, provisional.
extern CRobloxModule _AtlModule;

// Fields initialized by 0044c1b0; vector destroyed by 0044c360.
class CRobloxCommandLineInfo : public CCommandLineInfo {
public:
    bool expectBaseUrl, expectScript, flag2a, flag2b, flag2c, flag2d, embeddedIde, noStartPage;    // INFERRED name
    std::vector<std::string> files;
    CRobloxCommandLineInfo();
    virtual void ParseParam(const char*, BOOL, BOOL);
};

class CBrowserDocManager : public CDocManager {
    CDocTemplate* browserTemplate;
public:
    CBrowserDocManager();
};

// Reports which scripting safety options the control supports.
template <class T, DWORD Supported>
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

// Enables safety options only for a trusted site.
template <class T, DWORD Supported>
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

// Checks that the hosting page's URL is from a trusted site.
template <class T, DWORD Supported>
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
			return LogManager::ReportCOMError(CLSID_Workspace, "Failed to get SiteUrl", result);
		result = validateWorkspaceSiteZone(url, zone);
		if (result)
		{
			CString message;
			message.Format("Untrusted Site: %s", CString(url));
			return LogManager::ReportCOMError(CLSID_Workspace, message, result);
		}
	}
	return S_OK;
}

// Gets the hosting page's URL and security zone from the browser.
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

// The workspace only declares itself safe for scripting from untrusted callers.
template class IObjectSafetyRobloxImpl<CWorkspace, INTERFACESAFE_FOR_UNTRUSTED_CALLER>;

BEGIN_MESSAGE_MAP(CRobloxApp, CWinApp)
ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
ON_COMMAND(ID_HELP, OnHelp)
ON_UPDATE_COMMAND_UI(ID_HELP, OnUpdateAlwaysEnable)
ON_COMMAND(ID_HELP_OBJECTBROWSER, OnObjectBrowser)
ON_UPDATE_COMMAND_UI(ID_HELP_OBJECTBROWSER, OnUpdateAlwaysEnable)
ON_THREAD_MESSAGE(WM_USER + 2, OnQuitMessage)
ON_COMMAND(ID_TOOLS_EXECUTESCRIPT, OnNewPlayDocument)
ON_UPDATE_COMMAND_UI(ID_TOOLS_EXECUTESCRIPT, OnUpdateReportErrors)
ON_COMMAND(ID_TOOLS_REPORTCRASHES, OnReportErrors)
END_MESSAGE_MAP()

CRobloxApp::CRobloxApp() : CWinApp(NULL), logManager("Roblox") {}

CRobloxApp::~CRobloxApp() {}

void CRobloxApp::OnAppAbout()
{
	CAboutRobloxDialog dlg(NULL);
	dlg.DoModal();
}

// Opens the wiki in the default browser.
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

// Flashes the window, shows a message and quits.
void CRobloxApp::OnQuitMessage(WPARAM, LPARAM)
{
	if (AfxGetMainWnd())
	{
		FlashWindow(AfxGetMainWnd()->m_hWnd, FALSE);
		AfxMessageBox(IDS_QUITFORINSTALL, 0, (UINT)-1);
	}
	AfxPostQuitMessage(0);
}

void CRobloxApp::OnNewPlayDocument()
{
	static_cast<CRobloxDoc*>(static_cast<CIDEDocManager*>(m_pDocManager)->templates[1]->OpenDocumentFile(NULL, TRUE))
	    ->OnToolsExecuteScript();
}

// Enables the report errors command according to the error reporting setting.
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

// Prompts for or uploads crash reports, depending on the setting.
void CRobloxApp::OnReportErrors()
{
	if (CApp::hasErrorFiles())
	{
		switch (RBX::DebugSettings::singleton().errorReporting)
		{
			case RBX::DebugSettings::Prompt:
			{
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

class ClassRegistration
{
public:
	ClassRegistration();
};

extern CString applicationBaseUrlText;
extern HRESULT(__stdcall* perfUnregisterCallback)();

namespace RBX
{
	void setHttpTransportMode(int);
}

void initProfiling(bool);
void registerMetadataClasses();
void registerRobloxWindowClass();
void acquireHtmlMarshaller();
void reportMachineConfiguration();
void __stdcall updateRegistry(bool);

// Application startup: registration, settings, command line and main window.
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
				applicationBaseUrlText.ReleaseBuffer();
				if (enabled)
					logManager.startCrashReporter();
			}
			else
				logManager.startCrashReporter();
		}
		if (!AfxOleInit())
		{
			AfxMessageBox(IDP_OLE_INIT_FAILED, 0, (UINT)-1);
			return FALSE;
		}
		registerRobloxWindowClass();
		CRobloxCommandLineInfo cmdInfo;
		ParseCommandLine(cmdInfo);
		if (cmdInfo.m_nShellCommand == CCommandLineInfo::AppUnregister)
		{
			updateRegistry(false);
			if (!perfUnregisterCallback || SUCCEEDED(perfUnregisterCallback()))
				ATL::AtlComModuleUnregisterServer(&ATL::_AtlComModule, TRUE, NULL);
			return FALSE;
		}
		if (cmdInfo.m_nShellCommand == CCommandLineInfo::AppRegister)
		{
			updateRegistry(true);
			_AtlModule.RegisterServer(TRUE, NULL);
			return FALSE;
		}
		initProfiling(true);
		registerMetadataClasses();
		static ClassRegistration classes;
		DHTMLWindow::classDescriptor();
		DHTMLWindowService::classDescriptor();
		RBX::Network::API::init(version.c_str());
		AfxEnableControlContainer(NULL);
		initializeSettings();
		reportMachineConfiguration();
		CRenderSettings& renderSettings = CRenderSettings::singleton();
		if (renderSettings.getLatchedGraphicsMode() == CRenderSettings::NoGraphics)
			cmdInfo.noStartPage = true;
		acquireHtmlMarshaller();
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

// Revokes COM class objects on exit.
int CRobloxApp::ExitInstance()
{
	RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "ROBLOX ExitInstance");
	ATL::AtlComModuleRevokeClassObjects(&ATL::_AtlComModule);
	return CWinApp::ExitInstance();
}

void CRobloxApp::initializeEmptyDocument()
{
	static_cast<CIDEDocManager*>(m_pDocManager)->templates[0]->OpenDocumentFile(NULL, TRUE);
}

// Opens a new script editor document for a script.
void CRobloxApp::openScript(boost::shared_ptr<RBX::Script> script)
{
	CIDEDocManager* manager = static_cast<CIDEDocManager*>(m_pDocManager);
	CScriptDoc* document = static_cast<CScriptDoc*>(manager->templates[2]->OpenDocumentFile(NULL, TRUE));
	document->setScript(script);
}

// Loads a file's text into the open place documents.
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

namespace
{
	// Logs one property's category, name and value.
	void logProperty(RBX::Reflection::ConstProperty property)
	{
		if (property.getDescriptor().hasStringValue())
		{
			RBX::Log::current()->writeEntry(
			    RBX::Log::Information, G3D::format("\t\t%s.%s: %s", property.getDescriptor().category.c_str(),
			                               property.getDescriptor().name.c_str(), property.getStringValue().c_str())
			                               .c_str());
		}
	}
}

// Creates the main window, or shows the existing one.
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
	if (!frame->LoadFrame(IDR_MAINFRAME, WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, NULL, NULL))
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

namespace
{
	// Logs a settings object and all its properties.
	void logChild(boost::shared_ptr<RBX::Instance> instance)
	{
		RBX::Log::current()->writeEntry(
		    RBX::Log::Information, G3D::format("\t%s", instance->getName().c_str()).c_str());
		std::for_each(instance->properties_begin(), instance->properties_end(), logProperty);
	}
}

// Logs every global settings object between header and footer lines.
void logGlobalSettings()
{
	RBX::Log::current()->writeEntry(
	    RBX::Log::Information, G3D::format("GlobalSettings ---------------------------------------").c_str());
	RBX::GlobalSettings::singleton()->visitChildren(logChild);
	RBX::Log::current()->writeEntry(
	    RBX::Log::Information, G3D::format("End GlobalSettings -----------------------------------").c_str());
}

// Loads registry and XML application settings.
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
				applicationBaseUrlText.ReleaseBuffer();
			}
		}
		silentCrashReport = silent != FALSE;
	}

	PX_String(&px, "BaseUrl", applicationBaseUrlText);
	if (applicationBaseUrlText.IsEmpty())
	{
		ATL::CRegKey key;
		if (key.Open(HKEY_LOCAL_MACHINE, "Software\\Roblox", KEY_READ) == ERROR_SUCCESS)
		{
			ULONG length = 1024;
			key.QueryStringValue("BaseUrl", applicationBaseUrlText.GetBuffer(1024), &length);
			applicationBaseUrlText.ReleaseBuffer();
		}
	}

	CString contentFolder;
	PX_String(&px, "ContentFolder", contentFolder);
	if (!contentFolder.IsEmpty())
	{
		ATL::CPath assetFolder;
		assetFolder.Combine(path, contentFolder);
		RBX::ContentProvider::setAssetFolder(assetFolder);
	}

	CRenderSettings::singleton();
	AuthoringSettings::singleton();
	RBX::DebugSettings::singleton();
	RBX::GameSettings::singleton();
	RBX::GlobalSettings::singleton()->loadState();
	logGlobalSettings();
}

CRobloxModule _AtlModule;
CRobloxApp theApp;

boost::scoped_ptr<std::exception> pendingPlayError;

void reportViewException(const std::exception& e)
{
	pendingPlayError.reset(new std::runtime_error(e.what()));
}

// Rethrows and clears any error stored while opening a play document.
void throwPendingPlayError()
{
	if (pendingPlayError)
	{
		std::runtime_error error(pendingPlayError->what());
		pendingPlayError.reset();
		throw error;
	}
}

// Returns the play document, creating it on first use.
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

// INFERRED: the app forwards to the document manager's play template.
struct PlayApp : CWinApp
{
	CRobloxDoc* getPlay();
};

CRobloxDoc* PlayApp::getPlay()
{
	CIDEDocManager* manager = static_cast<CIDEDocManager*>(m_pDocManager);
	return static_cast<CRobloxDoc*>(manager->playTemplate->getPlayDocument());
}

template <>
inline RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator&
RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator::operator++()
{
	++iter;
	return *this;
}

namespace
{
	// Appends a property as name and value if it belongs to the category.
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

// Posts the debug and render settings to the machine configuration page.
void reportMachineConfiguration()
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
		RBX::Http http(urlText);
		http.post(stream, false, response);
	}
	catch (std::exception&)
	{
	}
}

CFrameWnd* CRbxDocTemplate::CreateNewFrame(CDocument* document, CFrameWnd* other)
{
	theApp.initializeFramework(true);
	return CMultiDocTemplate::CreateNewFrame(document, other);
}

long(__stdcall* perfUnregisterCallback)();

// Registers the ROBLOX window class and creates its MFC frame.
void registerRobloxWindowClass()
{
	WNDCLASS windowClass;
	windowClass.style = CS_HREDRAW | CS_VREDRAW;
	windowClass.lpfnWndProc = DefWindowProc;
	windowClass.cbClsExtra = 0;
	windowClass.cbWndExtra = 0;
	windowClass.hInstance = AfxGetModuleState()->m_hCurrentInstanceHandle;
	windowClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	windowClass.hCursor = LoadCursor(NULL, IDC_ARROW);
	windowClass.hbrBackground = NULL;
	windowClass.lpszMenuName = "Menu";
	windowClass.lpszClassName = "ROBLOX-ATOM";
	RegisterClass(&windowClass);
	CFrameWnd* frame = static_cast<CFrameWnd*>(RUNTIME_CLASS(CFrameWnd)->CreateObject());
	frame->Create(
	    windowClass.lpszClassName, "ROBLOX", WS_OVERLAPPEDWINDOW, CFrameWnd::rectDefault, NULL, NULL, 0, NULL);
}

// Registers the browser document template.
CBrowserDocManager::CBrowserDocManager()
{
	browserTemplate = new CSingleDocTemplate(
	    IDR_BROWSERTYPE, RUNTIME_CLASS(CBrowserDoc), RUNTIME_CLASS(CBrowserFrameWnd), RUNTIME_CLASS(CPlayBrowserView));
	AddDocTemplate(browserTemplate);
}

namespace RBX
{
	void registerBodyMovers();
	void registerValueClasses();
}

// Touches every class descriptor so the classes are registered at startup.
ClassRegistration::ClassRegistration()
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
	LegacyHopperService::classDescriptor();
	LocalBackpack::classDescriptor();
	LocalBackpackItem::classDescriptor();
	LocalScript::classDescriptor();
	Message::classDescriptor();
	Selection::classDescriptor();
	ShirtGraphic::classDescriptor();
	Shirt::classDescriptor();
	Pants::classDescriptor();
	Sparkles::classDescriptor();
	StarterPackService::classDescriptor();
	Stats::StatsService::classDescriptor();
	Visit::classDescriptor();
	Seat::classDescriptor();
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
	registerSound();
	registerBodyMovers();
	registerValueClasses();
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
	SetHostFlags(m_dwHostFlags | DOCHOSTUIFLAG_DIALOG | DOCHOSTUIFLAG_DISABLE_HELP_MENU |
	    DOCHOSTUIFLAG_DISABLE_SCRIPT_INACTIVE | DOCHOSTUIFLAG_ENABLE_FORMS_AUTOCOMPLETE | DOCHOSTUIFLAG_THEME |
	    DOCHOSTUIFLAG_LOCAL_MACHINE_ACCESS_CHECK | DOCHOSTUIFLAG_DISABLE_UNTRUSTEDPROTOCOL);
}

CRobloxDHtmlDialog::CRobloxDHtmlDialog(UINT dialog, const char* location, CWnd* parent)
    : CDHtmlDialog(dialog, IDR_HTML_CONTACTING, parent), url(location)
{
	m_bUseHtmlTitle = TRUE;
	SetHostFlags(m_dwHostFlags | DOCHOSTUIFLAG_DIALOG | DOCHOSTUIFLAG_DISABLE_HELP_MENU |
	    DOCHOSTUIFLAG_DISABLE_SCRIPT_INACTIVE | DOCHOSTUIFLAG_ENABLE_FORMS_AUTOCOMPLETE | DOCHOSTUIFLAG_THEME |
	    DOCHOSTUIFLAG_LOCAL_MACHINE_ACCESS_CHECK | DOCHOSTUIFLAG_DISABLE_UNTRUSTEDPROTOCOL);
}

// Navigates the dialog to its URL if one was given.
int CRobloxDHtmlDialog::OnInitDialog(void)
{
	CDHtmlDialog::OnInitDialog();
	if (url.length() != 0)
	{
		Navigate(url.c_str(), 0, 0, 0, 0, 0);
		return 0;
	}
	return 1;
}

BOOL CRobloxDHtmlDialog::IsExternalDispatchSafe()
{
	return TRUE;
}

// Cancels blocked navigations and forwards the rest.
void CRobloxDHtmlDialog::BeforeNavigate2(
    LPDISPATCH browser, VARIANT* location, VARIANT*, VARIANT*, VARIANT*, VARIANT*, BOOL* cancel)
{
	CString address(location->bstrVal);
	if (checkDialogUrl(address))
		*cancel = 1;
	else
		OnBeforeNavigate(browser, address);
}

// Closes the dialog with OK or Cancel based on the page's result.
void CRobloxDHtmlDialog::WindowClosing(BOOL, BOOL* cancel)
{
	*cancel = -1;
	CString result;
	DDX_DHtml_ElementText("DialogResult", DISPID_A_VALUE, result, TRUE);
	if (result.Compare("") != 0 && atoi(result) == 1)
		OnOK();
	else
		OnCancel();
}

// Registers the place, browser and script document templates.
CIDEDocManager::CIDEDocManager(bool noStartPage)
{
	playTemplate = new CRbxPlayDocTemplate(IDR_ROBLOXTYPE, RUNTIME_CLASS(CRobloxDoc), RUNTIME_CLASS(CRbxChildFrame),
	    noStartPage ? RUNTIME_CLASS(CRobloxReportDocView) : RUNTIME_CLASS(CRobloxView));
	AddDocTemplate(playTemplate);
	browserTemplate = new CRbxDocTemplate(
	    IDR_BROWSERTYPE, RUNTIME_CLASS(CBrowserDoc), RUNTIME_CLASS(CChildFrame), RUNTIME_CLASS(CIDEBrowserView));
	AddDocTemplate(browserTemplate);
	scriptTemplate =
	    new CRbxDocTemplate(IDR_SCRIPTTYPE, RUNTIME_CLASS(CScriptDoc), RUNTIME_CLASS(CMDIChildWnd), RUNTIME_CLASS(CScriptEditor));
	AddDocTemplate(scriptTemplate);
	objectBrowserTemplate =
	    new CRbxDocTemplate(IDR_OBJECTBROWSERTYPE, RUNTIME_CLASS(CNullDoc), RUNTIME_CLASS(CMDIChildWnd), RUNTIME_CLASS(CObjectBrowser));
	AddDocTemplate(objectBrowserTemplate);
}

// Shows the file dialog using the place template by default.
BOOL CIDEDocManager::DoPromptFileName(
    CString& fileName, UINT nIDSTitle, DWORD lFlags, BOOL bOpenFileDialog, CDocTemplate* pTemplate)
{
	if (pTemplate == NULL)
		pTemplate = playTemplate;
	return CDocManager::DoPromptFileName(fileName, nIDSTitle, lFlags, bOpenFileDialog, pTemplate);
}

// Creates a new place and reports any error from opening it.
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
		LogManager::ReportException(e);
		AfxMessageBox(AFX_IDP_FAILED_TO_CREATE_DOC);
		if (document)
			document->OnCloseDocument();
	}
}

// Forgets the play document when it is removed.
void CRbxPlayDocTemplate::RemoveDocument(CDocument* pDoc)
{
	CMultiDocTemplate::RemoveDocument(pDoc);
	if (pDoc == playDocument)
		playDocument = 0;
}

// Creates and opens a document and frame, recording why it failed.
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

void setCommandLineBaseUrl(CString value)
{
	applicationBaseUrlText = value;
}

// Handles each command line argument and its pending values.
void CRobloxCommandLineInfo::ParseParam(const char* parameter, BOOL flag, BOOL last)
{
	if (expectBaseUrl)
	{
		setCommandLineBaseUrl(parameter);
		expectBaseUrl = false;
		ParseLast(last);
		return;
	}
	if (expectScript)
	{
		{
			std::string value(parameter);
			files.push_back(value);
		}
		expectScript = false;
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
			expectBaseUrl = true;
			ParseLast(last);
			return;
		}
		if (CString("Script").CompareNoCase(parameter) == 0)
		{
			expectScript = true;
			ParseLast(last);
			return;
		}
	}
	CCommandLineInfo::ParseParam(parameter, flag, last);
}

// Joins the arguments into one command line string and initialises flags.
CRobloxCommandLineInfo::CRobloxCommandLineInfo()
    : expectBaseUrl(false),
      expectScript(false),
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

IMPLEMENT_XTP_CONTROL(CRobloxControlColorSelector, CXTPControl)

int CRobloxControlColorSelector::nextColorId;
std::vector<CRobloxControlColorSelector::CColorInfo> CRobloxControlColorSelector::colors;

// Converts a brick colour to a GDI colour.
static COLORREF toColorRef(RBX::BrickColor color)
{
	return RGB(color.color3uint8().r, color.color3uint8().g, color.color3uint8().b);
}

// Adds a brick colour swatch to the selector.
void CRobloxControlColorSelector::addColor(RBX::BrickColor color)
{
	CColorInfo info(toColorRef(color), nextColorId++);
	info.strTip = color.name().c_str();
	colors.push_back(info);
}

// Fills the palette once and resets the selection.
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

// Returns the swatch index under a point.
int CRobloxControlColorSelector::HitTest(CPoint point) const
{
	int nCount = static_cast<int>(colors.size());
	if (!m_rcControl.PtInRect(point))
		return -1;
	for (int i = 0; i < nCount; i++)
	{
		if (GetRect(i).PtInRect(point))
			return i;
	}
	return -1;
}

// Draws the colour swatches with selection highlights.
void CRobloxControlColorSelector::Draw(CDC* pDC)
{
	int nCount = static_cast<int>(colors.size());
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

// Highlights the swatch under the mouse.
void CRobloxControlColorSelector::OnMouseMove(CPoint point)
{
	int nHit = HitTest(point);
	if (nHit != -1)
	{
		m_nSelected = nHit;
		RedrawParent();
	}
}

// Clears the highlight when the control is deselected.
BOOL CRobloxControlColorSelector::OnSetSelected(int bSelected)
{
	if (!bSelected)
		m_nSelected = -1;
	return CXTPControl::OnSetSelected(bSelected);
}

// Records the picked colour and runs the command.
void CRobloxControlColorSelector::OnExecute()
{
	if (m_nPressed != -1)
	{
		m_clr = colors[m_nPressed].clrButton;
		m_bColorPicked = true;
	}
	CXTPControl::OnExecute();
}

// Presses the clicked swatch and executes it.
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

// Registers or unregisters the application (AppRegister / AppUnregister).
void __stdcall updateRegistry(bool bRegister)
{
	ATL::_ATL_REGMAP_ENTRY regMapEntries[] = {{L"APPID", L"{A40F941A-3670-40DA-85B9-39A7F53511B9}"}, {NULL, NULL}};
	// INFERRED: the bool is forwarded as a full 32-bit BOOL.
	ATL::_pAtlModule->UpdateRegistryFromResourceS(IDR_ROBLOX, *(BOOL*)&bRegister, regMapEntries);
}

ErrorUploader::ErrorUploader()
    : state(new data()), thread(boost::bind(&ErrorUploader::upload, state), "rbx_erroruploader")
{
}

ErrorUploader::~ErrorUploader() {}

// Queues the newest crash logs and uploads them now or on the worker thread.
void ErrorUploader::Upload(std::string url, bool synchronous)
{
	std::vector<std::string> files = LogManager::getMainLogManger()->archiveCrashLogs();
	{
		boost::recursive_mutex::scoped_lock lock(state->sync);
		state->url = url;
		for (unsigned int i = std::max<int>(0, files.size() - 12); i < files.size(); ++i)
			state->files.push(files[i]);
	}
	if (!synchronous)
		thread.wake();
	else
		while (upload(state) != RBX::worker_thread::done)
		{
		}
}

// Posts the next queued log file.
RBX::worker_thread::work_result ErrorUploader::upload(boost::shared_ptr<data> state)
{
	std::string filename;
	{
		boost::recursive_mutex::scoped_lock lock(state->sync);
		if (state->files.empty())
			return RBX::worker_thread::done;
		filename = state->files.front();
	}
	try
	{
		std::string url = state->url;
		url += "?filename=";
		url += filename;
		std::fstream file(filename.c_str(), std::ios::in | std::ios::binary);
		unsigned int start = file.tellg();
		file.seekg(0, std::ios::end);
		unsigned int end = static_cast<unsigned int>(file.tellg());
		if (end > start)
		{
			file.seekg(0, std::ios::beg);
			std::string response;
			RBX::Http(url).post(file, true, response);
		}
		else
		{
			std::stringstream empty("Empty!!!");
			std::string response;
			RBX::Http(url).post(empty, true, response);
		}
	}
	catch (const std::exception& error)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, error);
	}
	boost::recursive_mutex::scoped_lock lock(state->sync);
	state->files.pop();
	return RBX::worker_thread::more;
}

ErrorUploader::data::data() {}

// Uploads the next queued error file.
RBX::worker_thread::work_result ErrorUploader::data::uploadNext(boost::shared_ptr<data> state)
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
	boost::recursive_mutex::scoped_lock lock(state->sync);
	state->files.pop();
	return RBX::worker_thread::more;
}

int CRobloxApp::openFileFailed(std::string file)
{
	return !openFile(file);
}

BOOL CRobloxApp::openFiles(std::vector<std::string>::iterator first, std::vector<std::string>::iterator last)
{
	return std::find_if(first, last, boost::bind(&CRobloxApp::openFileFailed, this, _1)) == last;
}

using RBX::ScopedAssign;

// Returns the class's sort order in the explorer.
int explorerOrder(RBX::Instance* instance)
{
	boost::shared_ptr<RBX::Metadata::Reflection> reflection = RBX::Metadata::Reflection::singleton();
	RBX::Reflection::Metadata::Class* metadata = reflection->lookup(instance->getDescriptor(), true);
	return metadata ? metadata->explorerOrder() : 0;
}

// Returns the class's icon index.
int classImage(const RBX::Reflection::ClassDescriptor* descriptor)
{
	boost::shared_ptr<RBX::Metadata::Reflection> reflection = RBX::Metadata::Reflection::singleton();
	RBX::Reflection::Metadata::Class* metadata = reflection->lookup(*descriptor, true);
	return metadata ? metadata->getImageIndex() : 0;
}

IMPLEMENT_DYNAMIC(CRobloxTreeCtrl, CXTTreeCtrl)

BEGIN_MESSAGE_MAP(CRobloxTreeCtrl, CXTTreeCtrl)
ON_NOTIFY_REFLECT(TVN_GETDISPINFO, &CRobloxTreeCtrl::OnGetDispInfo)
ON_NOTIFY_REFLECT(TVN_ITEMEXPANDING, &CRobloxTreeCtrl::OnItemExpanding)
ON_NOTIFY_REFLECT(TVN_ITEMEXPANDED, &CRobloxTreeCtrl::OnItemExpanded)
ON_NOTIFY_REFLECT(TVN_DELETEITEM, &CRobloxTreeCtrl::OnDeleteItem)
ON_NOTIFY_REFLECT(TVN_BEGINLABELEDIT, &CRobloxTreeCtrl::OnBeginLabelEdit)
ON_NOTIFY_REFLECT(TVN_ENDLABELEDIT, &CRobloxTreeCtrl::OnEndLabelEdit)
ON_WM_DESTROY()
ON_WM_CREATE()
ON_WM_PAINT()
ON_WM_LBUTTONDBLCLK()
ON_WM_KEYDOWN()
END_MESSAGE_MAP()

CRobloxTreeCtrl::CRobloxTreeCtrl() : root(NULL), rebuilding(false) {}

// Sets the tree window styles.
BOOL CRobloxTreeCtrl::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.style =
	    (cs.style & ~TVS_DISABLEDRAGDROP) | TVS_HASBUTTONS | TVS_LINESATROOT | TVS_EDITLABELS | TVS_SHOWSELALWAYS;
	return CXTTreeCtrl::PreCreateWindow(cs);
}

// Deletes all items and nodes.
void CRobloxTreeCtrl::rebuild()
{
	ScopedAssign<bool> guard(rebuilding, true);
	if (m_hWnd == NULL)
		return;
	DeleteAllItems();
	if (root)
	{
		delete root;
		root = NULL;
	}
}

// Deletes all items and nodes when the window is destroyed.
void CRobloxTreeCtrl::OnDestroy()
{
	CXTTreeCtrl::OnDestroy();
	ScopedAssign<bool> guard(rebuilding, true);
	DeleteAllItems();
	if (root)
	{
		delete root;
		root = NULL;
	}
}

// Forwards a display info request to the item's node.
void CRobloxTreeCtrl::OnGetDispInfo(NMHDR* notify, LRESULT* result)
{
	NMTVDISPINFO* info = reinterpret_cast<NMTVDISPINFO*>(notify);
	reinterpret_cast<CRobloxTreeCtrlNode*>(info->item.lParam)->onGetDispInfo(info);
	*result = 0;
}

// Forwards an expand notification to the item's node.
void CRobloxTreeCtrl::OnItemExpanded(NMHDR* notify, LRESULT* result)
{
	NMTREEVIEW* view = reinterpret_cast<NMTREEVIEW*>(notify);
	reinterpret_cast<CRobloxTreeCtrlNode*>(view->itemNew.lParam)->onItemExpanded(view->action);
	*result = 0;
}

// Deletes the node object of a removed item.
void CRobloxTreeCtrl::OnDeleteItem(NMHDR* notify, LRESULT* result)
{
	ScopedAssign<bool> guard(rebuilding, true);
	NMTREEVIEW* view = reinterpret_cast<NMTREEVIEW*>(notify);
	delete reinterpret_cast<CRobloxTreeCtrlNode*>(view->itemOld.lParam);
	*result = 0;
}

void CRobloxTreeCtrl::OnBeginLabelEdit(NMHDR*, LRESULT* result)
{
	GetEditControl()->LimitText(32);
	*result = 0;
}

// Creates a node for an instance, registers it and listens for property changes.
CRobloxTreeCtrlNode::CRobloxTreeCtrlNode(
    CRobloxTreeCtrlNode* parent, boost::shared_ptr<RBX::Instance> instance, CRobloxTreeCtrl* tree)
    : instance(instance),
      textDirty(false),
      expanded(false),
      expanding(false),
      tree(tree),
      parent(parent),
      item(NULL),
      order(explorerOrder(instance.get())),
      descriptor(&instance->getDescriptor())
{
	{
		boost::recursive_mutex::scoped_lock lock(tree->mutex);
		tree->nodes[instance.get()] = this;
		if (parent)
			parent->children[instance.get()] = this;
	}
	RBX::DataModel::Lock lock(tree->getDataModel());
	instance->RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::addListener(this);
}

// Unregisters the node and stops listening.
CRobloxTreeCtrlNode::~CRobloxTreeCtrlNode()
{
	{
		boost::recursive_mutex::scoped_lock lock(tree->mutex);
		if (parent)
			parent->children.erase(instance.get());
		tree->onNodeDestroyed(this);
		tree->nodes.erase(instance.get());
	}
	RBX::DataModel::Lock lock(tree->getDataModel());
	instance->RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::removeListener(this);
	instance->RBX::Notifier<RBX::Instance, RBX::ChildAdded>::removeListener(this);
	instance->RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::removeListener(this);
}

// Flags the node's text for redraw when the instance is renamed.
void CRobloxTreeCtrlNode::onEvent(const RBX::Instance*, RBX::PropertyChanged event)
{
	bool nameChanged;
	{
		RBX::DataModel::Lock lock(tree->getDataModel());
		nameChanged = &event.getDescriptor() == &RBX::Instance::desc_Name;
	}
	if (nameChanged)
	{
		textDirty = true;
		tree->onNodeChanged(this);
	}
}

// Queues a new child for insertion if the node is expanded.
void CRobloxTreeCtrlNode::onEvent(const RBX::Instance*, RBX::ChildAdded event)
{
	if (expanded)
	{
		boost::recursive_mutex::scoped_lock lock(tree->mutex);
		addedChildren.insert(event.child);
	}
	tree->onNodeChanged(this);
}

// Inserts the tree item and starts listening for child changes.
void CRobloxTreeCtrlNode::initialize()
{
	item = insertItem();
	updateSelection();
	RBX::DataModel::Lock lock(tree->getDataModel());
	instance->RBX::Notifier<RBX::Instance, RBX::ChildAdded>::addListener(this);
	instance->RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::addListener(this);
}

// Records whether the node is expanded.
void CRobloxTreeCtrlNode::onItemExpanded(UINT)
{
	if (expanding)
	{
		expanded = false;
		return;
	}
	if (tree->GetItemState(item, TVIF_STATE) | TVIS_EXPANDED)
	{
		expanded = true;
		if (tree->GetItemState(item, TVIF_STATE) | TVIS_EXPANDPARTIAL)
			tree->SetItemState(item, TVIS_EXPANDED, TVIF_STATE);
	}
}

// Sets up icons and multiple selection, then fills the tree.
int CRobloxTreeCtrl::OnCreate(LPCREATESTRUCT cs)
{
	if (CXTTreeCtrl::OnCreate(cs) == -1)
		return -1;
	SetImageList(&images, TVSIL_NORMAL);
	EnableMultiSelect(TRUE);
	rebuild();
	return 0;
}

// Paints the tree with a softened selection color for the face color.
void CRobloxTreeCtrl::OnPaint()
{
	COLORREF face = XTPColorManager()->GetColor(COLOR_3DFACE);
	COLORREF highlight = XTPColorManager()->GetColor(COLOR_HIGHLIGHT);
	XTPColorManager()->SetColor(
	    COLOR_3DFACE, RGB((GetRValue(highlight) + GetRValue(face)) / 2, (GetGValue(face) + GetGValue(highlight)) / 2,
	                      (GetBValue(highlight) + GetBValue(face)) / 2));
	CXTTreeCtrl::OnPaint();
	XTPColorManager()->SetColor(COLOR_3DFACE, face);
}

// Starts renaming on F2.
void CRobloxTreeCtrl::OnKeyDown(UINT key, UINT repeat, UINT flags)
{
	if (key == VK_F2)
		EditLabel(GetSelectedItem());
	CXTTreeCtrl::OnKeyDown(key, repeat, flags);
}

// Populates a node's children the first time it expands.
void CRobloxTreeCtrl::OnItemExpanding(NMHDR* notify, LRESULT* result)
{
	NMTREEVIEW* view = reinterpret_cast<NMTREEVIEW*>(notify);
	CRobloxTreeCtrlNode* node = reinterpret_cast<CRobloxTreeCtrlNode*>(view->itemNew.lParam);
	if (view->action & TVE_EXPAND)
	{
		if (!node->expanding)
		{
			node->populate();
			node->addChildren();
		}
	}
	*result = 0;
}

// Renames the instance when a label edit is committed.
void CRobloxTreeCtrl::OnEndLabelEdit(NMHDR* notify, LRESULT* result)
{
	NMTVDISPINFO* info = reinterpret_cast<NMTVDISPINFO*>(notify);
	if (info->item.pszText)
	{
		CRobloxTreeCtrlNode* node = reinterpret_cast<CRobloxTreeCtrlNode*>(info->item.lParam);
		RBX::DataModel::Lock lock(getDataModel());
		node->instance->setName(info->item.pszText);
		*result = 1;
	}
	else
	{
		*result = 0;
	}
}

// Queues a removed child's node for deletion.
void CRobloxTreeCtrlNode::onEvent(const RBX::Instance*, RBX::ChildRemoved event)
{
	{
		boost::recursive_mutex::scoped_lock lock(tree->mutex);
		tree->nodes.erase(event.child.get());
		std::map<const RBX::Instance*, CRobloxTreeCtrlNode*>::iterator it = children.find(event.child.get());
		if (it != children.end())
			removedChildren.insert(it->second);
		addedChildren.erase(event.child);
	}
	tree->onNodeChanged(this);
}

// Supplies the item's name, icon and child flag on demand.
void CRobloxTreeCtrlNode::onGetDispInfo(NMTVDISPINFO* info)
{
	try
	{
		if (info->item.mask & TVIF_TEXT)
		{
			RBX::DataModel::Lock lock(tree->getDataModel());
			strncpy(info->item.pszText, instance->getName().c_str(), info->item.cchTextMax);
		}
		if (info->item.mask & TVIF_CHILDREN)
			info->item.cChildren = hasChildren() ? 1 : 0;
	}
	catch (...)
	{
		strncpy(info->item.pszText, "", info->item.cchTextMax);
	}
}

// Matches the item's highlight to the selection and expands parents of selected items.
void CRobloxTreeCtrlNode::updateSelection()
{
	if (!item)
		return;
	if (tree->getSelection() && tree->getSelection()->isSelected(instance.get()))
	{
		for (CRobloxTreeCtrlNode* node = parent; node; node = node->parent)
		{
			ScopedAssign<bool> guard(node->expanding, true);
			node->tree->Expand(node->item, TVE_EXPAND | TVE_EXPANDPARTIAL);
		}
		tree->SelectItems(item, item, FALSE);
		tree->EnsureVisible(item);
	}
	else
	{
		tree->SetItemState(item, 0, TVIS_SELECTED);
	}
}

// Queues a child to be inserted later.
void CRobloxTreeCtrlNode::queueChild(const boost::shared_ptr<RBX::Instance>& child)
{
	{
		boost::recursive_mutex::scoped_lock lock(tree->mutex);
		addedChildren.insert(child);
	}
	tree->onNodeChanged(this);
}

// Queues all current children of the instance.
void CRobloxTreeCtrlNode::populate()
{
	std::vector<boost::shared_ptr<RBX::Instance> > list;
	{
		RBX::DataModel::Lock lock(tree->getDataModel());
		if (instance->children)
			list = *instance->children;
	}
	std::for_each(list.begin(), list.end(), boost::bind(&CRobloxTreeCtrlNode::queueChild, this, _1));
}

// Inserts up to ten queued children per pass.
void CRobloxTreeCtrlNode::addChildren()
{
	for (int i = 0; i < 10; ++i)
	{
		boost::shared_ptr<RBX::Instance> child;
		{
			boost::recursive_mutex::scoped_lock lock(tree->mutex);
			std::set<boost::shared_ptr<RBX::Instance> >::iterator it = addedChildren.begin();
			if (it == addedChildren.end())
				return;
			child = *it;
			addedChildren.erase(it);
		}
		addChild(child);
	}
}

// Inserts the tree item among its siblings in explorer order.
HTREEITEM CRobloxTreeCtrlNode::insertItem()
{
	TVINSERTSTRUCT insert;
	insert.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_PARAM | TVIF_SELECTEDIMAGE | TVIF_CHILDREN;
	insert.item.pszText = LPSTR_TEXTCALLBACK;
	insert.item.cChildren = I_CHILDRENCALLBACK;
	insert.item.iImage = insert.item.iSelectedImage = classImage(descriptor);
	insert.item.lParam = reinterpret_cast<LPARAM>(this);
	insert.hParent = parent ? parent->item : TVI_ROOT;
	HTREEITEM after = TVI_FIRST;
	for (HTREEITEM child = tree->GetChildItem(insert.hParent); child; child = tree->GetNextItem(child, TVGN_NEXT))
	{
		CRobloxTreeCtrlNode* sibling = reinterpret_cast<CRobloxTreeCtrlNode*>(tree->GetItemData(child));
		if (order > sibling->order)
		{
			after = child;
			continue;
		}
		if (order != sibling->order)
			break;
		RBX::DataModel::Lock lock(tree->getDataModel());
		if (!(instance->getName() >= sibling->instance->getName()))
			break;
		after = child;
	}
	insert.hInsertAfter = after;
	return tree->InsertItem(&insert);
}

// Returns or creates the node for a child, skipping classes hidden from the explorer.
CRobloxTreeCtrlNode* CRobloxTreeCtrlNode::addChild(const boost::shared_ptr<RBX::Instance>& child)
{
	boost::shared_ptr<RBX::Metadata::Reflection> reflection = RBX::Metadata::Reflection::singleton();
	RBX::Reflection::Metadata::Class* metadata = reflection->lookup(child->getDescriptor(), true);
	if (!metadata || metadata->explorerOrder() < 0)
		return NULL;
	{
		boost::recursive_mutex::scoped_lock lock(tree->mutex);
		std::map<const RBX::Instance*, CRobloxTreeCtrlNode*>::iterator it = children.find(child.get());
		if (it != children.end())
			return it->second;
	}
	CRobloxTreeCtrlNode* node = new CRobloxTreeCtrlNode(this, child, tree);
	node->initialize();
	return node;
}

// True if any child is shown in the explorer.
bool CRobloxTreeCtrlNode::hasChildren()
{
	RBX::DataModel::Lock lock(tree->getDataModel());
	boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > > list = instance->children.read();
	if (!list)
		return false;
	std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator end = list->end();
	for (std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator it = list->begin(); it != end; ++it)
	{
		boost::shared_ptr<RBX::Metadata::Reflection> reflection = RBX::Metadata::Reflection::singleton();
		RBX::Reflection::Metadata::Class* metadata = reflection->lookup((*it)->getDescriptor(), true);
		if (metadata && metadata->explorerOrder() >= 0)
			return true;
	}
	return false;
}

typedef RBX::Notifier<RBX::Selection, RBX::SelectionChanged> SelectionNotifier;

class CEnabledCmdUI : public CCmdUI
{
public:
	CEnabledCmdUI() : enabled(FALSE) {}

	virtual void Enable(BOOL on = TRUE)
	{
		enabled = on;
		m_bEnableChanged = TRUE;
	}

	virtual void SetCheck(int) {}

	virtual void SetRadio(BOOL) {}

	virtual void SetText(LPCTSTR) {}

	BOOL enabled;
};

IMPLEMENT_DYNAMIC(CSelectionTreeCtrl, CRobloxTreeCtrl)

BEGIN_MESSAGE_MAP(CSelectionTreeCtrl, CRobloxTreeCtrl)
ON_WM_CONTEXTMENU()
ON_NOTIFY_REFLECT(TVN_SELCHANGED, &CSelectionTreeCtrl::OnSelChanged)
ON_NOTIFY_REFLECT(TVN_SELCHANGING, &CSelectionTreeCtrl::OnSelChanging)
ON_WM_RBUTTONDOWN()
ON_NOTIFY_REFLECT(TVN_BEGINDRAG, &CSelectionTreeCtrl::OnBeginDrag)
ON_WM_LBUTTONUP()
ON_WM_MOUSEMOVE()
ON_WM_CREATE()
ON_WM_TIMER()
END_MESSAGE_MAP()

CSelectionTreeCtrl::CSelectionTreeCtrl() : selecting(false), updating(false), changingSelection(false)
{
	menu.LoadMenu(IDR_SELECTIONMENU);
}

CSelectionTreeCtrl::~CSelectionTreeCtrl()
{
	setDataModel(boost::shared_ptr<RBX::DataModel>());
}

// Routes commands to the active document when the tree does not handle them.
BOOL CSelectionTreeCtrl::OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info)
{
	if (CRobloxTreeCtrl::OnCmdMsg(id, code, extra, info))
		return TRUE;
	if (activeRobloxDoc == NULL)
		return FALSE;
	return activeRobloxDoc->OnCmdMsg(id, code, extra, info);
}

RBX::Selection* CSelectionTreeCtrl::getSelection()
{
	return dataModel ? dataModel->create<RBX::Selection>() : NULL;
}

boost::shared_ptr<RBX::DataModel> CSelectionTreeCtrl::getDataModel()
{
	return dataModel;
}

// Queues the changed instance's node for refresh.
void CSelectionTreeCtrl::onInstanceChanged(const RBX::Instance* instance)
{
	boost::recursive_mutex::scoped_lock lock(mutex);
	std::map<const RBX::Instance*, CRobloxTreeCtrlNode*>::iterator it = nodes.find(instance);
	if (it != nodes.end())
		dirtyNodes.insert(it->second);
}

void CSelectionTreeCtrl::onNodeChanged(CRobloxTreeCtrlNode* node)
{
	boost::recursive_mutex::scoped_lock lock(mutex);
	dirtyNodes.insert(node);
}

void CSelectionTreeCtrl::onNodeDestroyed(CRobloxTreeCtrlNode* node)
{
	boost::recursive_mutex::scoped_lock lock(mutex);
	dirtyNodes.erase(node);
}

RootNode::RootNode(const boost::shared_ptr<RBX::Instance>& instance, CRobloxTreeCtrl* tree)
    : CRobloxTreeCtrlNode(NULL, instance, tree)
{
	expanded = true;
}

void RootNode::updateSelection() {}

void RootNode::onGetDispInfo(NMTVDISPINFO*) {}

HTREEITEM RootNode::insertItem()
{
	return TVI_ROOT;
}

// Rebuilds the tree from the data model root.
void CSelectionTreeCtrl::rebuild()
{
	CRobloxTreeCtrl::rebuild();
	if (dataModel && m_hWnd)
	{
		root = new RootNode(dataModel, this);
		root->initialize();
		root->populate();
		Expand(root->item, TVE_EXPAND);
	}
}

void CSelectionTreeCtrl::update(boost::shared_ptr<RBX::DataModel> current, boost::shared_ptr<RBX::DataModel>)
{
	setDataModel(current);
	rebuild();
}

// Switches data model, moving the selection listener.
void CSelectionTreeCtrl::setDataModel(boost::shared_ptr<RBX::DataModel> value)
{
	if (dataModel)
	{
		RBX::DataModel::Lock lock(dataModel);
		SelectionNotifier::disconnect(dataModel->find<RBX::Selection>(), this);
	}
	dataModel = value;
	if (dataModel)
	{
		RBX::DataModel::Lock lock(dataModel);
		SelectionNotifier::connect(dataModel->create<RBX::Selection>(), this);
	}
}

// Updates tree highlighting when the selection changes elsewhere.
void CSelectionTreeCtrl::onEvent(const RBX::Selection*, RBX::SelectionChanged event)
{
	if (changingSelection)
		return;
	if (event.addedItem)
	{
		boost::recursive_mutex::scoped_lock lock(mutex);
		std::map<const RBX::Instance*, CRobloxTreeCtrlNode*>::iterator it = nodes.find(event.addedItem.get());
		if (it != nodes.end())
			onNodeChanged(it->second);
		else
			selectionQueue.insert(RBX::shared_from(event.addedItem.get()));
	}
	if (event.removedItem)
	{
		boost::recursive_mutex::scoped_lock lock(mutex);
		selectionQueue.erase(event.removedItem);
		std::map<const RBX::Instance*, CRobloxTreeCtrlNode*>::iterator it = nodes.find(event.removedItem.get());
		if (it != nodes.end())
			onNodeChanged(it->second);
	}
}

BOOL CSelectionTreeCtrl::OnButtonDown(BOOL left, UINT flags, CPoint point)
{
	return CXTTreeBase::OnButtonDown(left, flags, point);
}

void CSelectionTreeCtrl::DoPreSelection(HTREEITEM item, BOOL left, UINT flags)
{
	CXTTreeBase::DoPreSelection(item, left, flags);
}

void CSelectionTreeCtrl::DoAction(HTREEITEM item, BOOL left, UINT flags, CPoint point)
{
	CXTTreeBase::DoAction(item, left, flags, point);
}

void CSelectionTreeCtrl::DoBanding(UINT flags, CPoint point)
{
	CXTTreeBase::DoBanding(flags, point);
}

void CSelectionTreeCtrl::UpdateSelectionForRect(LPCRECT rect, UINT flags, CTypedPtrList<CPtrList, HTREEITEM>& list)
{
	CXTTreeBase::UpdateSelectionForRect(rect, flags, list);
}

void CSelectionTreeCtrl::OnContextMenu(CWnd*, CPoint point)
{
	showContextMenu(point);
}

void CSelectionTreeCtrl::OnSelChanging(NMHDR*, LRESULT* result)
{
	*result = selecting ? TRUE : FALSE;
}

// Shows the context menu on right click.
void CSelectionTreeCtrl::OnRButtonDown(UINT flags, CPoint point)
{
	CXTTreeCtrl::OnRButtonDown(flags, point);
	ClientToScreen(&point);
	showContextMenu(point);
}

// Fills the tree and starts the refresh timer.
int CSelectionTreeCtrl::OnCreate(LPCREATESTRUCT cs)
{
	if (CRobloxTreeCtrl::OnCreate(cs) == -1)
		return -1;
	refresh();
	SetTimer(0, 200, NULL);
	return 0;
}

// Applies tree selection changes to the data model selection.
void CSelectionTreeCtrl::OnSelChanged(NMHDR* notify, LRESULT* result)
{
	*result = 0;
	if (!updating && !rebuilding && dataModel)
	{
		NMTREEVIEW* view = reinterpret_cast<NMTREEVIEW*>(notify);
		if (view->itemNew.hItem)
			select(&view->itemNew, true);
		if (view->itemOld.hItem && view->action)
			select(&view->itemOld, false);
	}
}

// Adds or removes one item's instance from the selection.
void CSelectionTreeCtrl::select(TVITEM* item, bool selected)
{
	if (item->hItem && item->lParam)
	{
		boost::shared_ptr<RBX::Instance> instance = reinterpret_cast<CRobloxTreeCtrlNode*>(item->lParam)->instance;
		if (instance)
		{
			RBX::DataModel::Lock lock(getDataModel());
			RBX::Selection* selection = getSelection();
			ScopedAssign<bool> guard(changingSelection, true);
			if (selected)
				selection->addToSelection(instance.get());
			else
				selection->removeFromSelection(instance.get());
		}
	}
}

// Shows the right-click menu with each command's enabled state updated.
void CSelectionTreeCtrl::showContextMenu(CPoint point)
{
	CMenu* popup = menu.GetSubMenu(0);
	if (!popup)
		return;
	for (UINT i = 0; i < popup->GetMenuItemCount(); ++i)
	{
		CEnabledCmdUI state;
		state.m_nID = popup->GetMenuItemID(i);
		if (state.m_nID == 0)
			continue;
		if (state.m_nID == (UINT)-1)
		{
			state.m_pSubMenu = popup->GetSubMenu(i);
			continue;
		}
		AfxGetMainWnd()->OnCmdMsg(state.m_nID, CN_UPDATE_COMMAND_UI, &state, NULL);
		popup->EnableMenuItem(i, MF_BYPOSITION | (state.enabled ? MF_ENABLED : MF_DISABLED));
	}
	if (point.x == -1 && point.y == -1)
	{
		CRect rect;
		GetClientRect(&rect);
		point = rect.CenterPoint();
		ClientToScreen(&point);
		CXTPCommandBars::TrackPopupMenu(popup, TPM_CENTERALIGN | TPM_VCENTERALIGN, point.x, point.y, GetParentFrame());
	}
	else
	{
		CXTPCommandBars::TrackPopupMenu(popup, 0, point.x, point.y, GetParentFrame());
	}
}

// Starts dragging with a drag image.
void CSelectionTreeCtrl::OnBeginDrag(NMHDR* notify, LRESULT* result)
{
	NMTREEVIEW* view = reinterpret_cast<NMTREEVIEW*>(notify);
	dragImage.reset(CreateDragImage(view->itemNew.hItem));
	if (dragImage.get())
	{
		CRect rect;
		GetItemRect(view->itemNew.hItem, &rect, TRUE);
		UINT indent = GetIndent();
		CPoint point = view->ptDrag;
		dragImage->BeginDrag(0, point - rect.TopLeft() + CPoint(indent, 0));
		ClientToScreen(&point);
		CImageList::DragEnter(NULL, point);
		SetCapture();
	}
	*result = 0;
}

// Moves the drag image and highlights the drop target.
void CSelectionTreeCtrl::OnMouseMove(UINT flags, CPoint point)
{
	if (dragImage.get())
	{
		CPoint screen = point;
		ClientToScreen(&screen);
		CImageList::DragMove(screen);
		UINT hit;
		HTREEITEM target = HitTest(point, &hit);
		if (target)
			target = (hit & TVHT_ONITEM) ? dropTarget(target) : NULL;
		CImageList::DragShowNolock(FALSE);
		SelectDropTarget(target);
		CImageList::DragShowNolock(TRUE);
	}
	CXTTreeCtrl::OnMouseMove(flags, point);
}

// Finds an instance's node, creating ancestor nodes as needed.
CRobloxTreeCtrlNode* CSelectionTreeCtrl::findNode(const boost::shared_ptr<RBX::Instance>& instance)
{
	if (!instance)
		return NULL;
	{
		boost::recursive_mutex::scoped_lock lock(mutex);
		std::map<const RBX::Instance*, CRobloxTreeCtrlNode*>::iterator it = nodes.find(instance.get());
		if (it != nodes.end())
			return it->second;
	}
	CRobloxTreeCtrlNode* parent = findNode(RBX::shared_from(instance->getParent()));
	if (!parent)
		return NULL;
	return parent->addChild(instance);
}

// Processes up to ten queued selection updates.
void CSelectionTreeCtrl::processSelectionQueue()
{
	for (int i = 0; i < 10; ++i)
	{
		boost::shared_ptr<RBX::Instance> instance;
		{
			boost::recursive_mutex::scoped_lock lock(mutex);
			std::set<boost::shared_ptr<RBX::Instance> >::iterator it = selectionQueue.begin();
			if (it == selectionQueue.end())
				return;
			instance = *it;
			selectionQueue.erase(it);
		}
		findNode(instance);
	}
}

// Refreshes one dirty node per timer tick and processes pending work.
void CSelectionTreeCtrl::OnTimer(UINT_PTR id)
{
	CRobloxTreeCtrlNode* node = NULL;
	{
		boost::recursive_mutex::scoped_lock lock(mutex);
		if (dirtyNodes.size() > 0)
			node = *dirtyNodes.begin();
	}
	if (node)
	{
		ScopedAssign<bool> guard(updating, true);
		node->refreshText();
		node->updateSelection();
		{
			ScopedAssign<bool> selectGuard(selecting, true);
			node->removeChildren();
		}
		node->addChildren();
		boost::recursive_mutex::scoped_lock lock(mutex);
		if (node->addedChildren.empty())
			onNodeDestroyed(node);
	}
	processSelectionQueue();
	CXTTreeCtrl::OnTimer(id);
}

// Deselects everything except the given item.
void CSelectionTreeCtrl::SelectAllIgnore(BOOL select, HTREEITEM ignore)
{
	if (!select)
	{
		CRobloxTreeCtrlNode* node = reinterpret_cast<CRobloxTreeCtrlNode*>(GetItemData(ignore));
		boost::shared_ptr<RBX::Instance> instance;
		if (node)
			instance = node->instance;
		{
			RBX::DataModel::Lock lock(getDataModel());
			RBX::Selection* selection = getSelection();
			ScopedAssign<bool> guard(changingSelection, true);
			selection->setSelection(instance.get());
		}
		{
			ScopedAssign<bool> guard(updating, true);
			CXTTreeBase::SelectAllIgnore(FALSE, ignore);
		}
	}
	else
	{
		CXTTreeBase::SelectAllIgnore(select, ignore);
	}
}

// Reparents a dropped instance, inserting properly when it enters the workspace.
void dropInstance(RBX::Instance* parent, boost::shared_ptr<RBX::Instance> child)
{
	if (child->getParent() == parent)
		return;
	RBX::Workspace* workspace = RBX::Workspace::findWorkspace(parent);
	if (workspace && !child->isDescendentOf(workspace))
	{
		std::vector<boost::shared_ptr<RBX::Instance> > instances;
		instances.push_back(child);
		workspace->insertInstances(instances, workspace, RBX::INSERT_TO_TREE, RBX::SUPPRESS_PROMPTS);
	}
	child->setParent(parent);
}

// Returns the item if it can accept the selected instances as children.
HTREEITEM CSelectionTreeCtrl::dropTarget(HTREEITEM item)
{
	if (!item)
		return NULL;
	CRobloxTreeCtrlNode* node = reinterpret_cast<CRobloxTreeCtrlNode*>(GetItemData(item));
	if (node)
	{
		boost::shared_ptr<RBX::Instance> instance = node->instance;
		if (instance && instance->canAcceptChildren(getSelection()->begin(), getSelection()->end()))
			return item;
	}
	return NULL;
}

// Completes a drag by reparenting the selection onto the drop target.
void CSelectionTreeCtrl::OnLButtonUp(UINT flags, CPoint point)
{
	CRobloxTreeCtrl::OnLButtonUp(flags, point);
	if (dragImage.get())
	{
		CImageList::DragLeave(this);
		CImageList::EndDrag();
		ReleaseCapture();
		dragImage.reset();
		HTREEITEM drop = GetDropHilightItem();
		if (drop)
		{
			CRobloxTreeCtrlNode* node = reinterpret_cast<CRobloxTreeCtrlNode*>(GetItemData(drop));
			if (node)
			{
				boost::shared_ptr<RBX::Instance> target = node->instance;
				RBX::DataModel::Lock lock(dataModel);
				if (target)
					std::for_each(
					    getSelection()->begin(), getSelection()->end(), boost::bind(&dropInstance, target.get(), _1));
				RBX::recordCameraHistory("Drop", dataModel.get());
				dataModel->setDirty(true);
			}
		}
		SelectDropTarget(NULL);
	}
}

// Repaints the item if its text changed.
void CRobloxTreeCtrlNode::refreshText()
{
	if (textDirty)
	{
		if (item && item != TVI_ROOT)
		{
			CRect rect;
			if (tree->GetItemRect(item, &rect, FALSE))
				tree->InvalidateRect(&rect, TRUE);
		}
		textDirty = false;
	}
}

// Handles double click on an item that was hit directly.
void CRobloxTreeCtrl::OnLButtonDblClk(UINT flags, CPoint point)
{
	Default();
	if (flags & (MK_SHIFT | MK_CONTROL))
		return;
	HTREEITEM hitItem = HitTest(point, &flags);
	if (!hitItem || !(flags & TVHT_ONITEM))
		return;
	CRobloxTreeCtrlNode* node = reinterpret_cast<CRobloxTreeCtrlNode*>(GetItemData(hitItem));
	if (!node)
		return;
	boost::shared_ptr<RBX::Script> script = boost::dynamic_pointer_cast<RBX::Script>(node->instance);
	if (script)
	{
		RBX::DataModel::Lock lock(getDataModel());
		static_cast<CRobloxApp*>(AfxGetApp())->openScript(script);
	}
}

typedef std::vector<CRobloxTreeCtrlNode*> NodeVector;

struct CollectRemovedNode
{
	typedef void (NodeVector::*Callback)(CRobloxTreeCtrlNode* const&);
	Callback callback;
	NodeVector* values;

	CollectRemovedNode(Callback method, NodeVector* target) : callback(method), values(target) {}

	void operator()(CRobloxTreeCtrlNode* const& node) const { (values->*callback)(node); }
};

// Deletes the tree items of removed children.
void CRobloxTreeCtrlNode::removeChildren()
{
	NodeVector values;
	{
		boost::recursive_mutex::scoped_lock lock(tree->mutex);
		std::for_each(
		    removedChildren.begin(), removedChildren.end(), CollectRemovedNode(&NodeVector::push_back, &values));
		removedChildren.clear();
	}
	for (NodeVector::iterator it = values.begin(); it != values.end(); ++it)
		tree->DeleteItem((*it)->item);
}

// True if every instance in the range can become a child without creating a cycle.
bool RBX::Instance::canAcceptChildren(std::vector<boost::shared_ptr<Instance> >::const_iterator first,
    std::vector<boost::shared_ptr<Instance> >::const_iterator last)
{
	for (; first != last; ++first)
	{
		Instance* child = first->get();
		if (!child || child->contains(this) || child->getParent() == this ||
		    (!askAddChild(child) && !child->askSetParent(this)))
			return false;
	}
	return true;
}

namespace RBX
{
	bool Selection::isSelected(const Instance* instance) const
	{
		return std::find(selection->begin(), selection->end(), shared_from(instance)) != selection->end();
	}
}

IMPLEMENT_DYNCREATE(CInstanceExplorer, CXTPReportView)

BEGIN_MESSAGE_MAP(CInstanceExplorer, CXTPReportView)
ON_WM_CREATE()
ON_NOTIFY(XTP_NM_REPORT_SELCHANGED, XTP_ID_REPORT_CONTROL, OnReportSelChanged)
END_MESSAGE_MAP()

CInstanceExplorer::CInstanceExplorer() : populating(false) {}

CInstanceExplorer::~CInstanceExplorer()
{
	setRoot(NULL);
}

// Sets up the report control with a single tree column of names.
int CInstanceExplorer::OnCreate(LPCREATESTRUCT cs)
{
	if (CXTPReportView::OnCreate(cs) == -1)
		return -1;
	CXTPReportControl& control = GetReportCtrl();
	control.GetReportHeader()->AllowColumnSort(TRUE);
	control.GetReportHeader()->AllowColumnRemove(FALSE);
	control.GetReportHeader()->SetAutoColumnSizing(TRUE);
	CXTPReportColumn* name = control.AddColumn(new CXTPReportColumn(0, _T("Name"), 300));
	name->SetTreeColumn(TRUE);
	name->SetEditable(FALSE);
	return 0;
}

// Switches the displayed root instance and reconnects the change listeners.
void CInstanceExplorer::setRoot(RBX::Instance* instance)
{
	ScopedAssign<bool> assign(populating, true);
	RBX::Notifier<RBX::Instance, RBX::DescendantAdded>::disconnect(
	    root, static_cast<RBX::Listener<RBX::Instance, RBX::DescendantAdded>*>(this));
	RBX::Notifier<RBX::Instance, RBX::DescendantRemoving>::disconnect(
	    root, static_cast<RBX::Listener<RBX::Instance, RBX::DescendantRemoving>*>(this));
	GetReportCtrl().GetRecords()->RemoveAll();
	root = RBX::shared_from(instance);
	RBX::Notifier<RBX::Instance, RBX::DescendantAdded>::connect(
	    root, static_cast<RBX::Listener<RBX::Instance, RBX::DescendantAdded>*>(this));
	RBX::Notifier<RBX::Instance, RBX::DescendantRemoving>::connect(
	    root, static_cast<RBX::Listener<RBX::Instance, RBX::DescendantRemoving>*>(this));
	GetReportCtrl().Populate();
}

void CInstanceExplorer::onMarshaledEvent(const RBX::Instance*, RBX::DescendantAdded event)
{
	GetReportCtrl().AddRecord(new CInstanceRecord(RBX::shared_from(event.instance.get())));
	populate();
}

// Removes the row for an instance that left the tree.
void CInstanceExplorer::onMarshaledEvent(const RBX::Instance*, RBX::DescendantRemoving event)
{
	CXTPReportRecords* records = GetReportCtrl().GetRecords();
	for (int i = records->GetCount() - 1; i >= 0; --i)
	{
		CInstanceRecord* record = static_cast<CInstanceRecord*>(records->GetAt(i));
		if (record->instance.get() == event.instance.get())
		{
			records->RemoveAt(i);
			break;
		}
	}
	populate();
}

// Mirrors the rows selected in the view into the game selection.
void CInstanceExplorer::OnReportSelChanged(NMHDR*, LRESULT*)
{
	RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(root.get());
	std::vector<RBX::Instance*> instances;
	CXTPReportSelectedRows* rows = GetReportCtrl().GetSelectedRows();
	POSITION position = rows->GetFirstSelectedRowPosition();
	while (position)
	{
		CInstanceRecord* record = static_cast<CInstanceRecord*>(rows->GetNextSelectedRow(position)->GetRecord());
		instances.push_back(record->instance.get());
	}
	selection->setSelection(instances.begin(), instances.end());
}

CInstanceRecord::CInstanceRecord(boost::shared_ptr<RBX::Instance> instance) : instance(instance)
{
	AddItem(new CNameItem(instance.get()));
	AddItem(new CXTPReportRecordItemText(instance->getClassName().c_str()));
}

CInstanceRecord::~CInstanceRecord() {}

CString CInstanceRecord::CNameItem::GetCaption(CXTPReportColumn*)
{
	return instance->getName().c_str();
}

void ActiveDocView::refresh()
{
	update(activeDocDataModel, boost::shared_ptr<RBX::DataModel>());
}
