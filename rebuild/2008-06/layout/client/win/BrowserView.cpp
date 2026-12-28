// BrowserView.cpp
// Embedded web browser view with address toolbar and a script-visible external object.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define _ATL_APARTMENT_THREADED
#include "CBrowserViewExternal.h"
#include "AppUnit410/BrowserViewExternalApp.h"
#include "CBrowserView.h"
#include "CBrowserDoc.h"
#include <SensAPI.h>
#include "util/Http.h"
#include "ApplicationBaseUrl.h"
#include "LogManager.h"

void __cdecl InitializeIcons(CXTPImageManager* imageManager);

IMPLEMENT_DYNCREATE(CBrowserView, CSecureHtmlView)
IMPLEMENT_DYNCREATE(CIDEBrowserView, CBrowserView)
IMPLEMENT_DYNCREATE(CPlayBrowserView, CBrowserView)

inline CNullDoc::CNullDoc() {}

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

CBrowserView::CBrowserView() : addressCombo(NULL), canGoBack(false), canGoForward(false)
{
	InitializeIcons(XTPImageManager());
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

// Links the view to its document and opens the home page.
void CBrowserView::OnInitialUpdate()
{
	CSecureHtmlView::OnInitialUpdate();
	CBrowserDoc* document = (CBrowserDoc*)m_pDocument;
	if (document)
		document->view = this;
	if (homeUrl.Compare("") != 0)
		Navigate(homeUrl);
}

// Adds host flags that control the embedded browser's appearance and behaviour.
HRESULT CBrowserView::OnGetHostInfo(DOCHOSTUIINFO* info)
{
	HRESULT hr = CSecureHtmlView::OnGetHostInfo(info);
	if (hr == S_OK)
		info->dwFlags |= 0x1844016;
	return hr;
}

// Tracks whether back and forward navigation are available.
void CBrowserView::OnCommandStateChange(long command, BOOL enable)
{
	CSecureHtmlView::OnCommandStateChange(command, enable);
	switch (command)
	{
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

// Shows the page title on the document or frame.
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

// Lays out the toolbar at the top and the browser below it.
void CBrowserView::OnSize(UINT, int cx, int cy)
{
	CSize size(0, 0);
	if (toolBar.GetSafeHwnd())
	{
		size = toolBar.CalcDockingLayout(cx, LM_STRETCH | LM_HORZ | LM_HORZDOCK | LM_COMMIT | LM_HIDEWRAP);
		toolBar.MoveWindow(0, 0, cx, size.cy);
		::InvalidateRect(toolBar.m_hWnd, NULL, FALSE);
	}
	if (m_wndBrowser.GetSafeHwnd())
		m_wndBrowser.SetWindowPos(NULL, 0, size.cy, cx, cy - size.cy, SWP_NOZORDER | SWP_NOREDRAW | SWP_NOACTIVATE);
}

// Creates the address toolbar when the view is created.
int CBrowserView::OnCreate(LPCREATESTRUCT cs)
{
	if (CSecureHtmlView::OnCreate(cs) == -1)
		return -1;
	toolBar.CreateToolBar(WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBRS_TOOLTIPS, this, AFX_IDW_TOOLBAR);
	toolBar.SetOwner(this);
	if (XTPPaintManager())
	{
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

// Navigates to the typed address and keeps a short recent list.
void CBrowserView::OnGo()
{
	CString url = addressCombo->GetEditText();
	if (addressCombo->FindString(-1, url) == -1)
	{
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

// Navigates when the address box is committed.
void CBrowserView::OnAddressExecute(NMHDR* nm, LRESULT* result)
{
	if (((NMXTPCONTROL*)nm)->pControl->GetType() == xtpControlComboBox)
	{
		OnGo();
		*result = 1;
	}
}

// Creates the combo box control for the address toolbar button.
int CBrowserView::OnCreateControl(LPCREATECONTROLSTRUCT create)
{
	if (create->bToolBar)
	{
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

// Allocates the COM object exposed to page scripts.
HRESULT __cdecl createBrowserViewExternal(ATL::CComObjectNoLock<CBrowserViewExternal>** result, int)
{
	HRESULT status = E_OUTOFMEMORY;
	ATL::CComObjectNoLock<CBrowserViewExternal>* object = NULL;
	try
	{
		object = new ATL::CComObjectNoLock<CBrowserViewExternal>;
	}
	catch (CException* exception)
	{
		exception->Delete();
	}
	if (object)
	{
		object->InternalAddRef();
		status = S_OK;
		object->InternalRelease();
	}
	*result = object;
	return status;
}

// Returns the external object to pages, creating it on first use.
HRESULT CBrowserView::OnGetExternal(LPDISPATCH* dispatch)
{
	if (!external)
	{
		ATL::CComObjectNoLock<CBrowserViewExternal>* object;
		HRESULT hr = createBrowserViewExternal(&object, 0);
		if (hr != S_OK)
			return hr;
		object->isIDE = dynamic_cast<CIDEBrowserView*>(this) ? VARIANT_TRUE : VARIANT_FALSE;
		external = object;
	}
	return external.CopyTo(dispatch);
}

// Shows the new address in the address box unless it is in the hidden history.
void CBrowserView::OnNavigateComplete2(LPCTSTR url)
{
	CSecureHtmlView::OnNavigateComplete2(url);
	if (addressCombo)
	{
		bool unvisited = std::find(history.begin(), history.end(), std::string(url)) == history.end();
		if (unvisited)
		{
			CString text(url);
			addressCombo->SetEditText(text);
		}
	}
}

// Shows an offline page without a network and opens cancelled links in a new window.
void CBrowserView::OnBeforeNavigate2(
    LPCTSTR url, DWORD flags, LPCTSTR targetFrameName, CByteArray& postedData, LPCTSTR headers, BOOL* cancel)
{
	DWORD network = 0;
	if (!IsNetworkAlive(&network) || network == 0)
	{
		char path[MAX_PATH];
		if (GetModuleFileName(AfxGetResourceHandle(), path, MAX_PATH))
		{
			CString offline;
			offline.Format("res://%s/%d", path, 0xd7);
			if (offline.Compare(url) != 0)
			{
				Navigate(offline);
				*cancel = TRUE;
				return;
			}
		}
	}
	CSecureHtmlView::OnBeforeNavigate2(url, flags, targetFrameName, postedData, headers, cancel);
	if (*cancel)
	{
		Navigate(url, 0, "_blank");
		return;
	}
	CString unused(url);
	if (!RBX::Http::isRobloxSite(url))
	{
		{
			std::string entry(url);
			history.push_back(entry);
		}
		if (history.size() > 50)
			history.erase(history.begin());
	}
}

// Opens a tool window containing a browser view at a URL.
CBrowserView* showBrowserPopup(RECT rect, CWnd* parent, CString url, IDispatch* external)
{
	CFrameWnd* frame = new CFrameWnd;
	frame->Create(NULL, NULL, WS_OVERLAPPEDWINDOW, CRect(0, 0, 0, 0), parent, NULL, 0, NULL);
	frame->ModifyStyleEx(WS_EX_CLIENTEDGE, WS_EX_TOOLWINDOW);
	CBrowserView* view = dynamic_cast<CBrowserView*>(
	    XTFuncCreateView(frame, const_cast<CRuntimeClass*>(&CBrowserView::classCBrowserView), NULL, NULL,
	        AFX_WS_DEFAULT_VIEW, NULL, AFX_IDW_PANE_FIRST));
	view->external = external;
	const char* value = url;
	view->homeUrl = value;
	view->Navigate(value);
	parent->ClientToScreen(&rect);
	frame->SetWindowPos(NULL, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, SWP_NOZORDER);
	frame->InitialUpdateFrame(NULL, TRUE);
	return view;
}

extern const CLSID browserAppClass = {0xeec6b245, 0x01be, 0x4a51, {0x92, 0xba, 0x2a, 0xfd, 0xaf, 0x97, 0x58, 0x1b}};
extern const IID browserAppInterface = {0x54f58168, 0x734e, 0x4379, {0xb1, 0x98, 0x64, 0xb0, 0x82, 0x6a, 0x00, 0x2e}};
extern const CLSID browserExternalErrorContext = {
    0x70ebd57e, 0xfd0d, 0x4032, {0xb0, 0x90, 0x92, 0x44, 0xaa, 0x7d, 0xed, 0x6e}};

OBJECT_ENTRY_AUTO(CLSID_BrowserViewExternal, CBrowserViewExternal)

// Tells page script whether it is running in the studio browser.
STDMETHODIMP CBrowserViewExternal::get_IsIDE(VARIANT_BOOL* result)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	*result = isIDE;
	return S_OK;
}

// Creates and returns the application automation object to page script.
STDMETHODIMP CBrowserViewExternal::GetApp(IDispatch** result)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	ATL::CComPtr<IDispatch> app;
	HRESULT hr = ::CoCreateInstance(CLSID_App, NULL, CLSCTX_ALL, IID_IApp, (void**)&app);
	if (hr != S_OK)
	{
		CString message;
		message.Format("IBrowserViewExternal::GetApp-0x%X", hr);
		return LogManager::ReportCOMError(CLSID_BrowserViewExternal, message, hr);
	}
	ATL::CComPtr<IDispatch> dispatch(app);
	return dispatch.CopyTo(result);
}
