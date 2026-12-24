// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CRobloxApp.h"
#include <atlbase.h>
#include "util/standardout.h"
#include "security/SecurityContext.h"
#include "Network/API.h"
#include "CAboutRobloxDialog.h"
#include "CRobloxDHtmlDialog.h"
#include "CIDEDocManager.h"
#include "CRobloxDoc.h"
#include "CApp2008.h"
#include "v8datamodel/DebugSettings.h"
#include <afxpriv.h>
#include <afxole.h>
#include <afxdisp.h>
#include <stdexcept>
#include "CMainFrame.h"
#include "CRenderSettings.h"
#include "VersionInfo.h" // PJ Naughter CVersionInfo
#include <atlpath.h>
#include "AuthoringSettings.h"
#include "AppLeaves2008/RobloxCrashReporter2008.h"
#include "util/ContentProvider.h"
#include "v8datamodel/GameSettings.h"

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

class CRobloxCommandLineInfo : public CCommandLineInfo
{
public:
	bool flag28, flag29, flag2a, flag2b, flag2c, flag2d, embeddedIde, noStartPage; // +28..+2f
	std::vector<std::string> files;                                                // +30
	CRobloxCommandLineInfo();                                                      // 0044c1b0 (sizeof 72)
	virtual ~CRobloxCommandLineInfo();                                             // 0044c360
};

class CBrowserDocManager : public CDocManager
{
	CDocTemplate* browserTemplate; // +20
public:
	CBrowserDocManager(); // 00449650 (sizeof 36)
};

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
