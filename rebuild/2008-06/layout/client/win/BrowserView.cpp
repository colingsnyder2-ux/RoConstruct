#include "CBrowserView.h"
#include "CBrowserDoc.h"
#include "CBrowserViewExternal.h"
#include <SensAPI.h>

// Original 004060d0 returns the application-owned base URL CString.
CString applicationBaseUrl();
// Original 0042f380: loads the browser toolbar icons (ID_BROWSER_* commands) into an image manager.
void __cdecl loadBrowserIcons(CXTPImageManager* imageManager);
// Original 0056a160: true when the cracked URL is a roblox.com address.
bool __cdecl isRobloxUrl(const char* url);

IMPLEMENT_DYNCREATE(CBrowserView, CSecureHtmlView)
IMPLEMENT_DYNCREATE(CIDEBrowserView, CBrowserView)
IMPLEMENT_DYNCREATE(CPlayBrowserView, CBrowserView)

// CBrowserDoc lives in this unit: GetThisClass 0040dfa0 and CreateObject 0040e4f0 sit among the CBrowserView
// functions, and its base getter 0040df90 is `jmp CNullDoc::GetThisClass 004332e0` (CNullDoc is another TU).
// CNullDoc::CNullDoc is inline in the original (CreateObject 0040e4f0 stores only the CBrowserDoc vtable).
inline CNullDoc::CNullDoc()
{
}
CBrowserDoc::CBrowserDoc() : view(NULL) {}
IMPLEMENT_DYNCREATE(CBrowserDoc, CNullDoc)

BEGIN_MESSAGE_MAP(CBrowserView, CHtmlView)
    ON_WM_ERASEBKGND()
    ON_WM_SIZE()
    ON_WM_CREATE()
    ON_COMMAND(ID_BROWSER_STOP, OnStop)
    ON_UPDATE_COMMAND_UI(ID_BROWSER_STOP, OnUpdateStop)
    ON_COMMAND(ID_BROWSER_HOME, OnHome)
    ON_UPDATE_COMMAND_UI(ID_BROWSER_HOME, OnUpdateHome)
    ON_COMMAND(ID_BROWSER_REFRESH, OnRefresh)
    ON_UPDATE_COMMAND_UI(ID_BROWSER_REFRESH, OnUpdateRefresh)
    ON_COMMAND(ID_BROWSER_BACK, OnBack)
    ON_UPDATE_COMMAND_UI(ID_BROWSER_BACK, OnUpdateBack)
    ON_COMMAND(ID_BROWSER_FORWARD, OnForward)
    ON_UPDATE_COMMAND_UI(ID_BROWSER_FORWARD, OnUpdateForward)
    ON_COMMAND(ID_BROWSER_GO, OnGo)
    ON_UPDATE_COMMAND_UI(ID_BROWSER_GO, OnUpdateGo)
    ON_XTP_EXECUTE(ID_BROWSER_ADDRESS, OnAddressExecute)
    ON_XTP_CREATECONTROL()
END_MESSAGE_MAP()

CBrowserView::CBrowserView()
    : addressCombo(NULL), canGoBack(false), canGoForward(false)
{
    loadBrowserIcons(XTPImageManager());
}

CBrowserView::~CBrowserView() {}

CIDEBrowserView::CIDEBrowserView()
{
    homeUrl = applicationBaseUrl() + "/IDE/Start.aspx";
}

CPlayBrowserView::CPlayBrowserView()
{
    homeUrl = applicationBaseUrl() + "/Start.aspx";
}

void CBrowserView::OnInitialUpdate()
{
    CSecureHtmlView::OnInitialUpdate();
    CBrowserDoc* document = (CBrowserDoc*)m_pDocument;
    if (document)
        document->view = this;
    if (homeUrl.Compare("") != 0)
        Navigate(homeUrl);
}

HRESULT CBrowserView::OnGetHostInfo(DOCHOSTUIINFO* info)
{
    HRESULT hr = CSecureHtmlView::OnGetHostInfo(info);
    if (hr == S_OK)
        info->dwFlags |= 0x1844016;
    return hr;
}

void CBrowserView::OnCommandStateChange(long command, BOOL enable)
{
    CSecureHtmlView::OnCommandStateChange(command, enable);
    switch (command) {
    case CSC_NAVIGATEBACK:
        canGoBack = enable != FALSE;
        break;
    case CSC_NAVIGATEFORWARD:
        canGoForward = enable != FALSE;
        break;
    case CSC_UPDATECOMMANDS:
        ::InvalidateRect(toolBar.m_hWnd, NULL, TRUE);
        break;
    }
}

void CBrowserView::OnDocumentComplete(LPCTSTR url)
{
    CSecureHtmlView::OnDocumentComplete(url);
}

void CBrowserView::OnTitleChange(LPCTSTR text)
{
    CSecureHtmlView::OnTitleChange(text);
    CDocument* document = GetDocument();
    if (document)
        document->SetTitle(text);
    else if (GetParentFrame())
        GetParentFrame()->SetWindowText(text);
}

BOOL CBrowserView::OnEraseBkgnd(CDC*)
{
    return TRUE;
}

void CBrowserView::OnSize(UINT, int cx, int cy)
{
    CSize size(0, 0);
    if (toolBar.GetSafeHwnd()) {
        size = toolBar.CalcDockingLayout(cx, LM_STRETCH | LM_HORZ | LM_HORZDOCK | LM_COMMIT | LM_HIDEWRAP);
        toolBar.MoveWindow(0, 0, cx, size.cy);
        ::InvalidateRect(toolBar.m_hWnd, NULL, FALSE);
    }
    if (m_wndBrowser.GetSafeHwnd())
        m_wndBrowser.SetWindowPos(NULL, 0, size.cy, cx, cy - size.cy, SWP_NOZORDER | SWP_NOREDRAW | SWP_NOACTIVATE);
}

int CBrowserView::OnCreate(LPCREATESTRUCT cs)
{
    if (CSecureHtmlView::OnCreate(cs) == -1)
        return -1;
    toolBar.CreateToolBar(WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBRS_TOOLTIPS, this, AFX_IDW_TOOLBAR);
    toolBar.SetOwner(this);
    if (XTPPaintManager()) {
        XTPPaintManager()->InternalAddRef();
        toolBar.SetPaintManager(XTPPaintManager());
    }
    XTPImageManager()->InternalAddRef();
    toolBar.SetImageManager(XTPImageManager());
    toolBar.LoadToolBar(0x93, FALSE);
    return 0;
}

void CBrowserView::OnStop()
{
    Stop();
}

void CBrowserView::OnUpdateStop(CCmdUI* ui)
{
    VARIANT_BOOL busy;
    ui->Enable(m_pBrowserApp->get_Busy(&busy) == S_OK && busy == VARIANT_TRUE);
}

void CBrowserView::OnHome()
{
    if (homeUrl.Compare("") != 0)
        Navigate(homeUrl);
}

void CBrowserView::OnUpdateHome(CCmdUI* ui)
{
    ui->Enable(!homeUrl.IsEmpty());
}

void CBrowserView::OnRefresh()
{
    Refresh();
}

void CBrowserView::OnUpdateRefresh(CCmdUI* ui)
{
    ui->Enable(TRUE);
}

void CBrowserView::OnBack()
{
    GoBack();
}

void CBrowserView::OnUpdateBack(CCmdUI* ui)
{
    ui->Enable(canGoBack);
}

void CBrowserView::OnForward()
{
    GoForward();
}

void CBrowserView::OnUpdateForward(CCmdUI* ui)
{
    ui->Enable(canGoForward);
}

void CBrowserView::OnGo()
{
    CString url = addressCombo->GetEditText();
    if (addressCombo->FindString(-1, url) == -1) {
        addressCombo->InsertString(0, url);
        if (addressCombo->GetCount() > 10)
            addressCombo->DeleteItem(addressCombo->GetCount() - 1);
    }
    Navigate(url);
    addressCombo->GetEditCtrl()->SetSel(0, -1);
}

void CBrowserView::OnUpdateGo(CCmdUI* ui)
{
    ui->Enable(addressCombo != NULL);
}

void CBrowserView::OnAddressExecute(NMHDR* nm, LRESULT* result)
{
    if (((NMXTPCONTROL*)nm)->pControl->GetType() == xtpControlComboBox) {
        OnGo();
        *result = 1;
    }
}

int CBrowserView::OnCreateControl(LPCREATECONTROLSTRUCT create)
{
    if (create->bToolBar) {
        CXTPToolBar* commandBar = DYNAMIC_DOWNCAST(CXTPToolBar, create->pCommandBar);
        if (!commandBar)
            return FALSE;
        if (create->nID != ID_BROWSER_ADDRESS)
            return FALSE;
        if (addressCombo == NULL)
            addressCombo = new CXTPControlComboBox();
        addressCombo->SetDropDownListStyle(TRUE);
        addressCombo->SetCaption("Address");
        addressCombo->SetStyle(xtpButtonCaption);
        addressCombo->SetFlags(xtpFlagManualUpdate | xtpFlagControlStretched);
        addressCombo->SetEnabled(TRUE);
        create->pControl = addressCombo;
        return TRUE;
    }
    return FALSE;
}

// 0040fff0 (171 bytes). Parked: not exact. The original loads `object` once after __RTDynamicCast
// (mov ecx,eax; mov eax,[esp+0x1c]; neg/sbb ecx; lea edi,[eax+0x14]; mov word [eax+0x1c],cx), so the
// IDispatch* for `external` is formed from the pre-store value; this body reloads `object` after the
// VARIANT_BOOL store (173 bytes). Rejected variants (lf01):
//  1. VARIANT_BOOL local for the cast + `CBrowserViewExternal* created = object` copy: no reload, but adds
//     movzx ax and swaps eax/ecx (172 bytes).
//  2. `CIDEBrowserView* ide = dynamic_cast...` + `created` copy, store `ide ? VARIANT_TRUE : VARIANT_FALSE`:
//     closest (169 bytes), only the eax/ecx role swap and the missing `mov ecx,eax` differ.
//  3. `ide` pointer local with the store through `object`: same reload as this body (173 bytes).
// 0040fbf0 createBrowserViewExternal, defined in this unit (its address sits just before OnGetExternal 0040fff0;
// openrbx BrowserView.cpp also defines the creator right above OnGetExternal). OnGetExternal 0040fff0 is exact only
// with this non-static definition visible: the isIDE store then cannot alias the address-taken object local.
HRESULT __cdecl createBrowserViewExternal(ATL::CComObjectNoLock<CBrowserViewExternal>** result, int)
{
    HRESULT status = E_OUTOFMEMORY;
    ATL::CComObjectNoLock<CBrowserViewExternal>* object = NULL;
    try {
        object = new ATL::CComObjectNoLock<CBrowserViewExternal>;
    } catch (CException* exception) {
        exception->Delete();
    }
    if (object) {
        object->InternalAddRef();
        status = S_OK;
        object->InternalRelease();
    }
    *result = object;
    return status;
}

HRESULT CBrowserView::OnGetExternal(LPDISPATCH* dispatch)
{
    if (!external) {
        ATL::CComObjectNoLock<CBrowserViewExternal>* object;
        HRESULT hr = createBrowserViewExternal(&object, 0);
        if (hr != S_OK)
            return hr;
        object->isIDE = dynamic_cast<CIDEBrowserView*>(this) ? VARIANT_TRUE : VARIANT_FALSE;
        external = object;
    }
    return external.CopyTo(dispatch);
}

void CBrowserView::OnNavigateComplete2(LPCTSTR url)
{
    CSecureHtmlView::OnNavigateComplete2(url);
    if (addressCombo) {
        bool unvisited = std::find(history.begin(), history.end(), std::string(url)) == history.end();
        if (unvisited) {
            CString text(url);
            addressCombo->SetEditText(text);
        }
    }
}

void CBrowserView::OnBeforeNavigate2(LPCTSTR url, DWORD flags, LPCTSTR targetFrameName,
                                     CByteArray& postedData, LPCTSTR headers, BOOL* cancel)
{
    DWORD network = 0;
    if (!IsNetworkAlive(&network) || network == 0) {
        char path[MAX_PATH];
        if (GetModuleFileName(AfxGetResourceHandle(), path, MAX_PATH)) {
            CString offline;
            offline.Format("res://%s/%d", path, 0xd7);
            if (offline.Compare(url) != 0) {
                Navigate(offline);
                *cancel = TRUE;
                return;
            }
        }
    }
    CSecureHtmlView::OnBeforeNavigate2(url, flags, targetFrameName, postedData, headers, cancel);
    if (*cancel) {
        Navigate(url, 0, "_blank");
        return;
    }
    CString unused(url);
    if (!isRobloxUrl(url)) {
        {
            std::string entry(url);
            history.push_back(entry);
        }
        if (history.size() > 50)
            history.erase(history.begin());
    }
}

// INFERRED: the disassembly pushes four stack arguments (0, value, 0x6e, [0x96c268])
// and ecx is only used as a scratch register to hold the global before pushing it.
// So fn_004057f0 is declared as a plain __stdcall with 4 args, matching the
// byte-exact analog, rather than as the __fastcall thiscall form the brief suggested.
extern "C" int __stdcall fn_004057f0(int a1, int a2, int a3, int a4);

// INFERRED: unknown global dword at 0x96c268 (type guessed as int).
extern "C" int g_0096c268;

// INFERRED: return type is int, since eax from the callee is returned unchanged.
extern "C" int __stdcall fn_00408870(int value)
{
    return fn_004057f0(g_0096c268, 0x6E, value, 0);
}

#include <Controls/XTFunctions.h>

CBrowserView* showBrowserPopup(RECT rect, CWnd* parent, CString url, IDispatch* external)
{
    CFrameWnd* frame = new CFrameWnd;
    frame->Create(NULL, NULL, WS_OVERLAPPEDWINDOW, CRect(0, 0, 0, 0), parent, NULL, 0, NULL);
    frame->ModifyStyleEx(WS_EX_CLIENTEDGE, WS_EX_TOOLWINDOW);
    CBrowserView* view = dynamic_cast<CBrowserView*>(XTFuncCreateView(frame, const_cast<CRuntimeClass*>(&CBrowserView::classCBrowserView), NULL, NULL, AFX_WS_DEFAULT_VIEW, NULL, AFX_IDW_PANE_FIRST));
    view->external = external;
    const char* value = url;
    view->homeUrl = value;
    view->Navigate(value);
    parent->ClientToScreen(&rect);
    frame->SetWindowPos(NULL, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, SWP_NOZORDER);
    frame->InitialUpdateFrame(NULL, TRUE);
    return view;
}

// INFERRED: this looks like an IID comparison against a global GUID, where the first stack arg is the this-like pointer and the second is the GUID pointer.
extern "C" int g_008164c8;
extern "C" int g_008164cc;
extern "C" int g_008164d0;
extern "C" int g_008164d4;

extern "C" int __stdcall fn_00407d40(void* self, const int* other)
{
    int result;
    if (other[0] == g_008164c8 &&
        other[1] == g_008164cc &&
        other[2] == g_008164d0 &&
        other[3] == g_008164d4)
    {
        result = 1;
    }
    else
    {
        result = 0;
    }
    return result == 0;
}

#include <afxwin.h>

extern HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);
extern const CLSID browserAppClass = {0xeec6b245, 0x01be, 0x4a51, {0x92, 0xba, 0x2a, 0xfd, 0xaf, 0x97, 0x58, 0x1b}};
extern const IID browserAppInterface = {0x54f58168, 0x734e, 0x4379, {0xb1, 0x98, 0x64, 0xb0, 0x82, 0x6a, 0x00, 0x2e}};
extern const CLSID browserExternalErrorContext = {0x70ebd57e, 0xfd0d, 0x4032, {0xb0, 0x90, 0x92, 0x44, 0xaa, 0x7d, 0xed, 0x6e}};

STDMETHODIMP CBrowserViewExternal::GetApp(IDispatch** result)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    CComPtr<IDispatch> app;
    HRESULT hr = CoCreateInstance(browserAppClass, NULL, CLSCTX_ALL, browserAppInterface, reinterpret_cast<void**>(&app));
    if (hr != S_OK) {
        CString message;
        message.Format("IBrowserViewExternal::GetApp-0x%X", hr);
        return reportWorkspaceSiteError(browserExternalErrorContext, static_cast<LPCSTR>(message), hr);
    }
    CComPtr<IDispatch> copy(app);
    return copy.CopyTo(result);
}

STDMETHODIMP CBrowserViewExternal::get_IsIDE(VARIANT_BOOL* result)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    *result = isIDE;
    return S_OK;
}
