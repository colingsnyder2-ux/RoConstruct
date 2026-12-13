// =============================================================================
// CRobloxApp.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/CRobloxApp.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /D_AFXDLL /D_DLL /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-string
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

// dedup anchors: InitInstance (cut; defined in 0044d810.s.obj) was this TU's user of these;
// retained asm references them extern. Explicit instantiation / call forces COMDAT emission here.
template void boost::scoped_ptr<ErrorUploader>::reset(ErrorUploader*);
template void boost::scoped_ptr<ErrorUploader>::swap(boost::scoped_ptr<ErrorUploader>&);
#pragma auto_inline(off)
__declspec(noinline) void roc_atl_anchor() { ATL::AtlComModuleRegisterClassObjects(&ATL::_AtlComModule, 0, 0); }
#pragma auto_inline(on)
CString applicationBaseUrl();


// Original map at 00816c58 (12 entries).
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

CRobloxApp::CRobloxApp() : CWinApp(NULL), logManager("Roblox")
{
}

CRobloxApp::~CRobloxApp()
{
}

// Original 00449d20.
void CRobloxApp::OnAppAbout()
{
    CAboutRobloxDialog dlg(NULL);
    dlg.DoModal();
}

// Original 00449d90.
void CRobloxApp::OnHelp()
{
    CString parameters;
    parameters.Format("url.dll,FileProtocolHandler %s", "http://wiki.roblox.com");
    ShellExecute(AfxGetMainWnd()->m_hWnd, "open", "rundll32.exe", parameters, NULL, SW_SHOWDEFAULT);
}

// Original 0042e550 (ICF-folded with CBrowserView::OnUpdateRefresh).
void CRobloxApp::OnUpdateAlwaysEnable(CCmdUI* ui)
{
    ui->Enable(TRUE);
}

// Original 0044a2e0.
void CRobloxApp::OnObjectBrowser()
{
    static_cast<CIDEDocManager*>(m_pDocManager)->templates[3]->OpenDocumentFile(NULL, TRUE);
}

// Original 00449550.
void CRobloxApp::OnQuitMessage(WPARAM, LPARAM)
{
    if (AfxGetMainWnd()) {
        FlashWindow(AfxGetMainWnd()->m_hWnd, FALSE);
        AfxMessageBox(0xc4, 0, (UINT)-1);
    }
    AfxPostQuitMessage(0);
}

// Original 0044a300.
void CRobloxApp::OnNewPlayDocument()
{
    static_cast<CRobloxDoc*>(static_cast<CIDEDocManager*>(m_pDocManager)->templates[1]->OpenDocumentFile(NULL, TRUE))->handle_455c30();
}

// Original 0044ce20.
void CRobloxApp::OnUpdateReportErrors(CCmdUI* ui)
{
    switch (RBX::DebugSettings::singleton().errorReporting) {
    case RBX::DebugSettings::Prompt:
        if (CApp::hasErrorFiles()) ui->Enable(TRUE);
        break;
    case RBX::DebugSettings::Report:
        ui->Enable(TRUE);
        break;
    }
}

// Original 0044ce70.
void CRobloxApp::OnReportErrors()
{
    if (CApp::hasErrorFiles()) {
        switch (RBX::DebugSettings::singleton().errorReporting) {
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

// Callees of InitInstance outside this class. Addresses are the original call targets; names
// are provisional where the owning class is not recovered yet.
#include <afxpriv.h>
#include <afxole.h>
#include <afxdisp.h>
#include <stdexcept>
#include "CMainFrame.h"
#include "CRenderSettings.h"

#include "VersionInfo.h" // PJ Naughter CVersionInfo (OpenRBX declaration)

class CRobloxCommandLineInfo : public CCommandLineInfo {
public:
    bool flag28, flag29, flag2a, flag2b, flag2c, flag2d, embeddedIde, noStartPage; // +28..+2f
    std::vector<std::string> files;                                                  // +30
    CRobloxCommandLineInfo();          // 0044c1b0 (sizeof 72)
    virtual ~CRobloxCommandLineInfo(); // 0044c360
};
class CBrowserDocManager : public CDocManager {
    CDocTemplate* browserTemplate;     // +20
public:
    CBrowserDocManager();              // 00449650 (sizeof 36)
};
// CIDEDocManager (00449910, sizeof 48) comes from CIDEDocManager.h.
class NativeAtlModule { public: HRESULT RegisterServer(BOOL, const CLSID*); }; // 0044bea0
// LogManager::ReportException (00428850) comes from LogManager.h via CRobloxApp.h
class NativeClassRegistration { public: NativeClassRegistration(); };             // 005c3ca0

extern CString nativeCrashReportText;                 // 0096dcf0
extern NativeAtlModule nativeAtlModule;               // 0096dbb4
extern HRESULT (__stdcall* nativeRegistrationCallback)(); // 0096dd00
extern int nativeStartupMode;                         // 0096d358
void nativeSetOutputMode(int);                        // 00569910
void nativeProfilerEnable(bool);                      // 005c3f00
void nativeInitializeTypes();                         // 004448f0
void nativeInitializeCom();                           // 004495a0
void nativeRegisterNames1();                          // 0041b8a0
void nativeRegisterNames2();                          // 0041bb70
void nativeRegisterNames3();                          // 0041bc40
// 0049ecf0 is RBX::Network::API::init (NetworkApiInit2008.cpp)
void nativeInitializeCallbacks();                     // 0044cbb0
// 00412d50 is GlobalSettingsItem<CRenderSettings>::singleton(); its +0x130 field is graphicsMode.
void __stdcall nativeSetRegistrationMode(bool);       // 0044d150

// dedup: CRobloxApp::InitInstance defined in 0044d810.s.obj




















































































int CRobloxApp::ExitInstance()
{
    RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "ROBLOX ExitInstance");
    ATL::AtlComModuleRevokeClassObjects(&ATL::_AtlComModule);
    return CWinApp::ExitInstance();
}

BOOL CRobloxApp::initializeFramework(bool maximized)
{
    if (m_pMainWnd != 0) {
        if (!::IsWindowVisible(m_pMainWnd->m_hWnd))
            ((CMainFrame*)m_pMainWnd)->showFrame(m_nCmdShow);
        return ((CMainFrame*)m_pMainWnd)->m_hWnd != 0;
    }

    CMainFrame* frame = new CMainFrame;
    if (!frame)
        return 0;
    if (!frame->LoadFrame(0x80, 0xcf8000, 0, 0))
        return 0;

    if (maximized)
        frame->hideEditorChrome();
    else
        frame->showEditorChrome(false);

    ::DragAcceptFiles(frame->m_hWnd, 1);
    frame->showFrame(m_nCmdShow);
    m_pMainWnd = frame;

    if (m_atomApp == 0 && m_atomSystemTopic == 0)
        EnableShellOpen();

    return TRUE;
}

