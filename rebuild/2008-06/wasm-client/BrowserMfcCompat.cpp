// Pure browser Win32/MFC runtime compatibility primitives for WebAssembly.
// NO fake UI painting, NO fake Explorer, NO fake Properties, NO fake toolbar drawing.
#include "XTToolkitPro.h"
#include "CMainFrame.h"
#include "v8datamodel/BrickColor.h"
#include <setupapi.h>
#include <cstdio>
#include <emscripten/html5.h>
#include <vector>

CRuntimeClass CObject::classCObject = { "CObject", sizeof(CObject), 0xFFFF, nullptr, nullptr };

IMPLEMENT_DYNAMIC(CCmdTarget, CObject)
const AFX_MSGMAP* CCmdTarget::GetMessageMap() const { return GetThisMessageMap(); }
const AFX_MSGMAP* CCmdTarget::GetThisMessageMap() {
    static const AFX_MSGMAP_ENTRY entries[] = { { 0, 0, 0, 0, 0, nullptr } };
    static const AFX_MSGMAP map = { nullptr, &entries[0] };
    return &map;
}

BOOL CCmdTarget::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) {
    for (const AFX_MSGMAP* map = GetMessageMap(); map; map = map->pfnGetBaseMap ? map->pfnGetBaseMap() : nullptr) {
        for (const AFX_MSGMAP_ENTRY* e = map->lpEntries; e->nMessage != 0; ++e) {
            if (e->nMessage != WM_COMMAND || e->nCode != (UINT)nCode || nID < e->nID || nID > e->nLastID || !e->pfn)
                continue;
            if (pHandlerInfo) {
                pHandlerInfo->pTarget = this;
                pHandlerInfo->pmf = e->pfn;
                return TRUE;
            }
            if (e->nSig == AfxSigCmdUI) {
                CCmdUI* ui = static_cast<CCmdUI*>(pExtra);
                (this->*reinterpret_cast<void (CCmdTarget::*)(CCmdUI*)>(e->pfn))(ui);
                return TRUE;
            }
            if (e->nSig == AfxSigCmd_v) {
                (this->*e->pfn)();
                return TRUE;
            }
        }
    }
    return FALSE;
}

namespace {
struct BrowserPostedMessage { CWnd* wnd; UINT message; WPARAM wParam; LPARAM lParam; };
std::vector<BrowserPostedMessage> gPostedMessages;
}
BOOL CWnd::PostMessage(UINT m, WPARAM w, LPARAM l) {
    gPostedMessages.push_back(BrowserPostedMessage{ this, m, w, l });
    return TRUE;
}
// The message loop's half of PostMessage: CWnd::OnCommand routes WM_COMMAND to OnCmdMsg(LOWORD, HIWORD); other
// messages go to WindowProc. ponytail: no per-window validity check (DestroyWindow does not purge the queue).
void AfxBrowserPumpMessages() {
    std::vector<BrowserPostedMessage> pending;
    pending.swap(gPostedMessages);
    for (const BrowserPostedMessage& msg : pending) {
        if (msg.message == WM_COMMAND)
            msg.wnd->OnCmdMsg(LOWORD(msg.wParam), HIWORD(msg.wParam), nullptr, nullptr);
        else
            msg.wnd->WindowProc(msg.message, msg.wParam, msg.lParam);
    }
}

IMPLEMENT_DYNCREATE(CWnd, CCmdTarget)
BEGIN_MESSAGE_MAP(CWnd, CCmdTarget)
END_MESSAGE_MAP()

IMPLEMENT_DYNCREATE(CDocument, CCmdTarget)
BEGIN_MESSAGE_MAP(CDocument, CCmdTarget)
END_MESSAGE_MAP()

IMPLEMENT_DYNAMIC(CView, CWnd)
BEGIN_MESSAGE_MAP(CView, CWnd)
END_MESSAGE_MAP()

IMPLEMENT_DYNAMIC(CScrollView, CView)
IMPLEMENT_DYNAMIC(CControlBar, CWnd)
IMPLEMENT_DYNCREATE(CToolBar, CControlBar)
IMPLEMENT_DYNCREATE(CStatusBar, CControlBar)
IMPLEMENT_DYNCREATE(CSplitterWnd, CWnd)

IMPLEMENT_DYNCREATE(CFrameWnd, CWnd)
BEGIN_MESSAGE_MAP(CFrameWnd, CWnd)
END_MESSAGE_MAP()

IMPLEMENT_DYNCREATE(CMDIFrameWnd, CFrameWnd)
BEGIN_MESSAGE_MAP(CMDIFrameWnd, CFrameWnd)
END_MESSAGE_MAP()

IMPLEMENT_DYNCREATE(CMDIChildWnd, CFrameWnd)
BEGIN_MESSAGE_MAP(CMDIChildWnd, CFrameWnd)
END_MESSAGE_MAP()

IMPLEMENT_DYNAMIC(CDialog, CWnd)
BEGIN_MESSAGE_MAP(CDialog, CWnd)
END_MESSAGE_MAP()

IMPLEMENT_DYNAMIC(CDocTemplate, CCmdTarget)
IMPLEMENT_DYNAMIC(CMultiDocTemplate, CDocTemplate)
IMPLEMENT_DYNAMIC(CSingleDocTemplate, CDocTemplate)
IMPLEMENT_DYNAMIC(CWinThread, CCmdTarget)
IMPLEMENT_DYNAMIC(CWinApp, CWinThread)
BEGIN_MESSAGE_MAP(CWinApp, CWinThread)
END_MESSAGE_MAP()

IMPLEMENT_DYNCREATE(CXTPControl, CCmdTarget)
IMPLEMENT_DYNCREATE(CXTPControlButton, CXTPControl)
IMPLEMENT_DYNCREATE(CXTPControlPopup, CXTPControl)
IMPLEMENT_DYNCREATE(CXTPControlPopupColor, CXTPControlPopup)
IMPLEMENT_DYNCREATE(CXTPControls, CCmdTarget)
IMPLEMENT_DYNCREATE(CXTPCommandBar, CWnd)
IMPLEMENT_DYNCREATE(CXTPToolBar, CXTPCommandBar)
IMPLEMENT_DYNCREATE(CXTPMenuBar, CXTPToolBar)
IMPLEMENT_DYNCREATE(CXTPPopupBar, CXTPCommandBar)
IMPLEMENT_DYNCREATE(CXTPCommandBars, CCmdTarget)
IMPLEMENT_DYNCREATE(CXTPMDIFrameWnd, CMDIFrameWnd)
BEGIN_MESSAGE_MAP(CXTPMDIFrameWnd, CMDIFrameWnd)
END_MESSAGE_MAP()
IMPLEMENT_DYNCREATE(CXTPFrameWnd, CFrameWnd)
BEGIN_MESSAGE_MAP(CXTPFrameWnd, CFrameWnd)
END_MESSAGE_MAP()

UINT CXTPCommandBar::s_nExpandDelay = 4500;

BOOL CXTPCommandBar::LoadToolBar(UINT nIDResource, BOOL) {
    m_nBarID = nIDResource;
    return TRUE;
}
CXTPCommandBars* CXTPCommandBars::CreateCommandBars() { return new CXTPCommandBars(); }
CXTPMenuBar* CXTPCommandBars::SetMenu(LPCTSTR strName, UINT nID) {
    if (!m_pMenuBar) m_pMenuBar = new CXTPMenuBar();
    m_pMenuBar->SetTitle(strName);
    m_pMenuBar->SetBarID(nID);
    return m_pMenuBar;
}
CXTPToolBar* CXTPCommandBars::Add(LPCTSTR strName, XTPBarPosition barPosition, CRuntimeClass* pToolbarClass) {
    CXTPToolBar* bar = pToolbarClass ? static_cast<CXTPToolBar*>(pToolbarClass->CreateObject()) : new CXTPToolBar();
    if (!bar) bar = new CXTPToolBar();
    bar->SetTitle(strName);
    bar->m_barPosition = barPosition;
    m_bars.push_back(bar);
    return bar;
}
CXTPToolBar* CXTPCommandBars::AddCustomBar(LPCTSTR caption, UINT id, BOOL) {
    CXTPToolBar* bar = Add(caption, xtpBarTop, nullptr);
    if (bar) bar->SetBarID(id);
    return bar;
}
void CXTPCommandBars::HideCommands(const UINT* pCommands, int nCount) {
    if (!pCommands || nCount <= 0) return;
    m_hiddenCommands.insert(m_hiddenCommands.end(), pCommands, pCommands + nCount);
}

void CDC::FillSolidRect(const RECT*, COLORREF) {}
void CDC::Draw3dRect(const RECT*, COLORREF, COLORREF) {}
int CDC::DrawText(const CString&, RECT*, UINT) { return 14; }
CSize CDC::GetTextExtent(const CString& s) const { return CSize((LONG)s.size() * 7, 14); }

BOOL SystemParametersInfo(UINT uiAction, UINT, PVOID pvParam, UINT) {
    if (uiAction == SPI_GETWORKAREA && pvParam) {
        auto* r = static_cast<RECT*>(pvParam);
        r->left = 0; r->top = 0; r->right = 1280; r->bottom = 720;
        return TRUE;
    }
    return FALSE;
}
DWORD GetSysColor(int) { return RGB(236, 233, 216); }
int GetSystemMetrics(int) { return 0; }
HWND GetCapture() { return nullptr; }
BOOL ReleaseCapture() { return TRUE; }
// The browser has one monitor, the screen; its handle is any non-null value.
static int gBrowserMonitor;
HMONITOR MonitorFromWindow(HWND, DWORD) { return &gBrowserMonitor; }
BOOL GetMonitorInfo(HMONITOR, MONITORINFO* lpmi) {
    if (!lpmi) return FALSE;
    int w = 0, h = 0;
    emscripten_get_screen_size(&w, &h);
    lpmi->rcMonitor = { 0, 0, w, h };
    lpmi->rcWork = { 0, 0, w, h };
    lpmi->dwFlags = 1;
    return TRUE;
}
BOOL EnumDisplaySettingsExA(LPCSTR, DWORD modeNum, DEVMODEA* mode, DWORD) {
    if (!mode || (modeNum != ENUM_CURRENT_SETTINGS && modeNum != 0)) return FALSE;
    int w = 0, h = 0;
    emscripten_get_screen_size(&w, &h);
    mode->dmBitsPerPel = 32;
    mode->dmPelsWidth = (DWORD)w;
    mode->dmPelsHeight = (DWORD)h;
    mode->dmDisplayFrequency = 60;
    return TRUE;
}
// No Windows version and no display adapter or device tree exist in the browser: these return the APIs' failure
// results, so DebugSettings reports what the original does when the queries fail.
BOOL DeleteFileA(LPCSTR fileName) { return fileName && std::remove(fileName) == 0; }
BOOL GetVersionExA(OSVERSIONINFOA*) { return FALSE; }
BOOL EnumDisplayDevicesA(LPCSTR, DWORD, DISPLAY_DEVICEA*, DWORD) { return FALSE; }
HDEVINFO SetupDiGetClassDevsA(const GUID*, LPCSTR, HWND, DWORD) { return INVALID_HANDLE_VALUE; }
BOOL SetupDiEnumDeviceInfo(HDEVINFO, DWORD, SP_DEVINFO_DATA*) { return FALSE; }
BOOL SetupDiGetDeviceRegistryPropertyA(HDEVINFO, SP_DEVINFO_DATA*, DWORD, DWORD*, PBYTE, DWORD, DWORD*) { return FALSE; }
BOOL SetupDiGetClassImageList(SP_CLASSIMAGELIST_DATA*) { return FALSE; }
BOOL SetupDiDestroyClassImageList(SP_CLASSIMAGELIST_DATA*) { return FALSE; }
BOOL SetupDiGetClassImageIndex(SP_CLASSIMAGELIST_DATA*, const GUID*, int*) { return FALSE; }
BOOL SetupDiGetClassDescriptionA(const GUID*, CHAR*, DWORD, DWORD*) { return FALSE; }
LONG ChangeDisplaySettingsExA(LPCSTR, DEVMODEA* mode, HWND, DWORD flags, void*) {
    EMSCRIPTEN_RESULT r = (mode && (flags & CDS_FULLSCREEN)) ? emscripten_request_fullscreen("#canvas", 1)
                                                             : emscripten_exit_fullscreen();
    return (r == EMSCRIPTEN_RESULT_SUCCESS || r == EMSCRIPTEN_RESULT_DEFERRED) ? DISP_CHANGE_SUCCESSFUL : -1;
}
CRect CXTPMultiMonitor::GetScreenArea(const CWnd*) {
    int w = 0, h = 0;
    emscripten_get_screen_size(&w, &h);
    return CRect(0, 0, w, h);
}
CXTPMultiMonitor* XTPMultiMonitor() { static CXTPMultiMonitor monitor; return &monitor; }
BOOL GetCursorPos(POINT* lpPoint) { if (lpPoint) { lpPoint->x = 0; lpPoint->y = 0; } return TRUE; }
SHORT GetKeyState(int) { return 0; }
SHORT GetAsyncKeyState(int) { return 0; }
int MessageBoxA(HWND, LPCSTR lpText, LPCSTR lpCaption, UINT) {
    std::fprintf(stderr, "[MessageBox] %s: %s\n", lpCaption ? lpCaption : "", lpText ? lpText : "");
    return IDOK;
}

static CWinApp g_browserWinApp;
CWinApp* AfxGetApp() { return &g_browserWinApp; }
CWnd* AfxGetMainWnd() { return g_browserWinApp.m_pMainWnd; }

IMPLEMENT_DYNAMIC(CMainFrame, CXTPMDIFrameWnd)
// CMainFrame message map 00811624: CMainFrameMap.cpp.
CMainFrame::CMainFrame() : stateF8(false), stateF9(false), stateFA(false), monitor(nullptr), resource(nullptr), state104(false), state105(false) {}
CMainFrame::~CMainFrame() {}
// CRobloxApp::InitInstance creates the main frame and stores it in m_pMainWnd before any view exists; the view
// verbs (ViewVerbs.cpp: ToggleIDEModeVerb::isChecked 00459080 etc.) read their state from it.
static CMainFrame g_browserMainFrame;
// CMainFrame::OnCreate (CMainFrameCreate.cpp) ends with updateMonitor(); the window-creation rest is the
// Win32 frame this host does not have.
void browserCreateMainFrame() {
    g_browserWinApp.m_pMainWnd = &g_browserMainFrame;
    g_browserMainFrame.updateMonitor();
}
BOOL CMainFrame::PreCreateWindow(CREATESTRUCT&) { return TRUE; }
void CMainFrame::OnSetPreviewMode(BOOL, CPrintPreviewState*) {}
void CMainFrame::onEvent(const RBX::FillToolColor*, RBX::BrickColor) {}
// CMainFrameWindow.cpp 00430bd0 (LockPlayModeVerb::doIt posts it on NetworkClient connect, ViewVerbs.cpp:46):
// native body is `if (!nativeLockC) { state105 = true; hideEditorChrome(); }`. The browser shell has no docking
// panes or command bars to hide (state104 stays as the stub frame set it), so only the play-mode lock flag is kept.
extern bool nativeLockC;
void CMainFrame::handle_430bd0() { if (!nativeLockC) state105 = true; }

extern "C" {
void* _ZN10CRobloxAppC1Ev(void* self) { return self; }
void* _ZN10CRobloxAppD1Ev(void* self) { return self; }
}
