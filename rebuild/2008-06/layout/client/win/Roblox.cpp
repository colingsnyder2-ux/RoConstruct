#include "CRobloxApp.h"
#include <atlbase.h>
#include "util/standardout.h"
#include "security/SecurityContext.h"
#include "Network/API.h"

IMPLEMENT_DYNAMIC(CRobloxApp, CWinApp)

// The original map (openrbx Roblox.cpp:125) also routes ID_APP_ABOUT, ID_HELP, 0x80de, WM_USER+2, 0x80f1 and 0x8101 to members that are not recovered yet.
BEGIN_MESSAGE_MAP(CRobloxApp, CWinApp)
    ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
    ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
    ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
END_MESSAGE_MAP()

CRobloxApp::CRobloxApp() : CWinApp(NULL), logManager("Roblox")
{
}

CRobloxApp::~CRobloxApp()
{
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
class CIDEDocManager : public CDocManager {
    CDocTemplate* templates[4];        // +20..+2c
public:
    CIDEDocManager(bool);              // 00449910 (sizeof 48)
};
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

BOOL CRobloxApp::InitInstance()
{
    try {
        nativeSetOutputMode(0);
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "ROBLOX InitInstance");
        RBX::Security::Impersonator impersonator(RBX::Security::LocalGUI);
        errorUploader.reset(new ErrorUploader);
        InitCommonControls();
        if (!CWinApp::InitInstance()) return FALSE;
        {
            CVersionInfo info;
            CString file;
            AfxGetModuleShortFileName(m_hInstance, file);
            info.Load(file);
            version = info.GetFileVersionAsString();
        }
        {
            ATL::CRegKey key;
            if (key.Open(HKEY_CURRENT_USER, "Software\\ROBLOX Corporation\\Roblox", KEY_READ) == ERROR_SUCCESS) {
                DWORD enabled = 1;
                key.QueryDWORDValue("CrashReport", enabled);
                const DWORD crashReportingEnabled = enabled;
                nativeCrashReportText.ReleaseBuffer();
                if (crashReportingEnabled) logManager.startCrashReporter();
            } else logManager.startCrashReporter();
        }
        if (!AfxOleInit()) {
            AfxMessageBox(100, 0, static_cast<UINT>(-1));
            return FALSE;
        }
        nativeInitializeCom();
        CRobloxCommandLineInfo command;
        ParseCommandLine(command);
        if (command.m_nShellCommand == CCommandLineInfo::AppUnregister) {
            nativeSetRegistrationMode(false);
            if (!nativeRegistrationCallback || SUCCEEDED(nativeRegistrationCallback()))
                ATL::AtlComModuleUnregisterServer(&ATL::_AtlComModule, TRUE, 0);
            return FALSE;
        }
        if (command.m_nShellCommand == CCommandLineInfo::AppRegister) {
            nativeSetRegistrationMode(true);
            nativeAtlModule.RegisterServer(TRUE, 0);
            return FALSE;
        }
        nativeProfilerEnable(true);
        nativeInitializeTypes();
        static NativeClassRegistration classes;
        nativeRegisterNames1();
        nativeRegisterNames2();
        RBX::Network::API::init(version.c_str());
        AfxEnableControlContainer(0);
        initializeSettings();
        nativeInitializeCallbacks();
        if (!nativeStartupMode) nativeStartupMode = CRenderSettings::singleton().graphicsMode;
        if (nativeStartupMode == 5) command.noStartPage = true;
        nativeRegisterNames3();
        if (command.m_bRunEmbedded || command.m_bRunAutomated) {
            m_pDocManager = new CIDEDocManager(command.noStartPage);
            if (FAILED(ATL::AtlComModuleRegisterClassObjects(&ATL::_AtlComModule, CLSCTX_LOCAL_SERVER, REGCLS_MULTIPLEUSE))) return FALSE;
            return TRUE;
        }
        if (command.embeddedIde) {
            m_pDocManager = new CBrowserDocManager;
            return ProcessShellCommand(command);
        }
        m_pDocManager = new CIDEDocManager(command.noStartPage);
        if (!initializeFramework(0) || FAILED(ATL::AtlComModuleRegisterClassObjects(&ATL::_AtlComModule, CLSCTX_LOCAL_SERVER, REGCLS_MULTIPLEUSE))) return FALSE;
        if (command.m_nShellCommand == CCommandLineInfo::FileNew) {
            if (command.files.size()) {
                ProcessShellCommand(command);
                return openFiles(command.files.begin(), command.files.end());
            }
            if (!command.noStartPage) initializeEmptyDocument();
            return TRUE;
        }
        if (command.m_nShellCommand == CCommandLineInfo::FileOpen)
            return ProcessShellCommand(command) && openFiles(command.files.begin(), command.files.end());
        return ProcessShellCommand(command);
    } catch (const std::runtime_error& error) {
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

#include "CRobloxDHtmlDialog.h"
#include "util/Http.h"
#include <exdispid.h>

IMPLEMENT_DYNAMIC(CRobloxDHtmlDialog, CDHtmlDialog)

BEGIN_EVENTSINK_MAP(CRobloxDHtmlDialog, CDHtmlDialog)
    ON_EVENT(CRobloxDHtmlDialog, 102, DISPID_BEFORENAVIGATE2, BeforeNavigate2,
        VTS_DISPATCH VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PBOOL)
    ON_EVENT(CRobloxDHtmlDialog, 102, DISPID_WINDOWCLOSING, WindowClosing, VTS_BOOL VTS_PBOOL)
END_EVENTSINK_MAP()

// Original 0041dcb0; name inferred from its call to Http::trustCheck.
__declspec(noinline) HRESULT __cdecl checkDialogUrl(const char* url)
{
    return RBX::Http::trustCheck(url) ? S_OK : E_FAIL;
}

CRobloxDHtmlDialog::CRobloxDHtmlDialog(UINT dialog, UINT html, CWnd* parent)
    : CDHtmlDialog(dialog, html, parent)
{
    m_bUseHtmlTitle = TRUE;
    SetHostFlags(m_dwHostFlags | 0x01844013);
}

CRobloxDHtmlDialog::CRobloxDHtmlDialog(UINT dialog, const char* location, CWnd* parent)
    : CDHtmlDialog(dialog, 0x72, parent), url(location)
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

void CRobloxDHtmlDialog::BeforeNavigate2(LPDISPATCH browser, VARIANT* location,
    VARIANT*, VARIANT*, VARIANT*, VARIANT*, BOOL* cancel)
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

// Inactive native 2008-06 CRbxDocTemplate / CRbxPlayDocTemplate (native-headers/AppLeaves2008/RbxDocTemplates2008.h).
// LogManager.h (donor, via CRobloxApp.h) builds ThreadLogManager's inline constructor from RBX::get_thread_name;
// declared here as in the sibling AppLeftovers.cpp unit.
namespace RBX { const char* get_thread_name(); }
#include "AppLeaves2008/RbxDocTemplates2008.h"

extern CRobloxApp theApp;   // 0096dbe0 (ecx of the 00449bf0 call in 0044a170)

#ifdef NATIVE_APPLEAVES2008_PENDING
// 0044a170: theApp.initializeFramework(true) (push 1; 00449bf0 tests its argument as a byte), then the
// CDocTemplate::CreateNewFrame import. The header blocker is gone (CRobloxApp.h:40 declares
// BOOL initializeFramework(bool) // 00449bf0) and with the guard defined this body is exact in this unit (batch 22
// isolated trial). It stays guarded only because native-classes/CRbxDocTemplate.cpp (native-headers/CRbxDocTemplate.h)
// already defines the same CRbxDocTemplate::CreateNewFrame, exact there: one class owner must be chosen first.
CFrameWnd* CRbxDocTemplate::CreateNewFrame(CDocument* pDoc, CFrameWnd* pOther)
{
    theApp.initializeFramework(true);
    return CMultiDocTemplate::CreateNewFrame(pDoc, pOther);
}
#endif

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

// 0044a950 ?openFileFailed@CRobloxApp@@QAEHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include <string>

int CRobloxApp::openFileFailed(std::basic_string<char,std::char_traits<char>,std::allocator<char> > value)
{
    return !openFile(value);
}

#include <afxwin.h>

// 004495a0: register the application window class and create its MFC frame.
void nativeInitializeCom()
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
    frame->Create(windowClass.lpszClassName, "ROBLOX", WS_OVERLAPPEDWINDOW,
                  CFrameWnd::rectDefault, NULL, NULL, 0, NULL);
}

extern std::string g_00970b88; // INFERRED: global version string at 0x970b88 (std::string, assigned via MSVCP90 operator=(const char*))

extern "C" void fn_0049eb30();
extern "C" void fn_0049eba0();
extern "C" void fn_00491360();
extern "C" void fn_0049a8a0();
extern "C" void fn_0049ec10();
extern "C" void fn_0049ec80();
extern "C" void fn_0049e890();

void __cdecl nativeSetVersion(const char* version)
{
    g_00970b88 = version;
    fn_0049eb30();
    fn_0049eba0();
    fn_00491360();
    fn_0049a8a0();
    fn_0049ec10();
    fn_0049ec80();
    fn_0049e890();
}

#include "CRobloxControlColorSelector.h"
#include "v8datamodel/BrickColor.h"
#include <G3D/Color3uint8.h>
#include <algorithm>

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

CRobloxControlColorSelector::CRobloxControlColorSelector()
    : m_bColorPicked(false)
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
    for (int i = 0; i < nCount; i++) {
        if (GetRect(i).PtInRect(point))
            return i;
    }
    return -1;
}

void CRobloxControlColorSelector::Draw(CDC* pDC)
{
    int nCount = (int)colors.size();
    for (int i = 0; i < nCount; i++) {
        CRect rcButton = GetRect(i);
        if (i == m_nSelected || colors[i].clrButton == m_clr) {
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
    if (nHit != -1) {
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
    if (m_nPressed != -1) {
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

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<CRobloxControlColorSelector::CColorInfo> >;
template class std::_Vector_const_iterator<CRobloxControlColorSelector::CColorInfo,std::allocator<CRobloxControlColorSelector::CColorInfo> >;
template class std::_Vector_iterator<CRobloxControlColorSelector::CColorInfo,std::allocator<CRobloxControlColorSelector::CColorInfo> >;

#include "ErrorUploaderState.h"

// Constructor 0044d0c0; allocation 0x48 in ErrorUploader's constructor.

ErrorUploader::data::data()
{
}

// 00449550: flash the main window, show string 0xc4 and quit. INFERRED: free function, name from address.
void __stdcall sub_00449550(int, int)
{
    CWinThread* thread = AfxGetThread();
    if (thread && thread->GetMainWnd()) {
        thread = AfxGetThread();
        CWnd* wnd = thread ? thread->GetMainWnd() : 0;
        FlashWindow(wnd->m_hWnd, FALSE);
        AfxMessageBox(0xc4, 0, (UINT)-1);
    }
    AfxPostQuitMessage(0);
}
