// BrowserView.cpp
// CBrowserView, CIDEBrowserView, CPlayBrowserView, CBrowserDoc, and CBrowserViewExternal.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define _ATL_APARTMENT_THREADED
#include <atlbase.h>
#include <atlcom.h>
#include "CBrowserView.h"
#include "CBrowserDoc.h"
#include <SensAPI.h>
#include "util/Http.h"
#include "CRobloxDoc.h"
#include "LogManager.h"
#include "CChatPrompt.h"
#include "Network/Players.h"
#include "v8datamodel/DataModel.h"
#include "ChatEnter.h"
#include "v8tree/ServiceFind.h"
#include "CSelectionCaption.h"
#include "COutputView.h"
#include <atlenc.h>
#include "CWebToolbox.h"
#include "DHTMLWindow.h"
#include "CContent.h"
#include "Network/Client.h"
#include "LuaHtmlBinder.h" // CLuaHtmlView (CHtmlView base, CLuaFunction pointer +0xfc)
#include "v8datamodel/Workspace.h"
#include "reflection/Metadata.h"
#include "v8xml/SerializerV2.h"
#include "CInsertObjectDialog.h"
#include "InsertObject.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/SpecialShape.h"
#include "util/Sound.h"
#include "ClipboardVerbs.h"
#include <intrin.h>
#include "util/LDrawEntities.h"

// Declarations only (bodies live in the original's CBrowserViewExternal unit).
// Bases and offsets from the RTTI of ATL::CComObjectNoLock<CBrowserViewExternal> (vtable 0080d778):
// ISupportErrorInfoImpl +0, IConnectionPointContainerImpl +4, CProxy_IBrowserViewExternalEvents +8
// (CComDynamicUnkArray +0xc/+0x10), IDispatchImpl<IBrowserViewExternal> +0x14, CComObjectRootEx +0x18,
// CComCoClass +0x1c (empty). The creator 0040fbf0 allocates 0x20 bytes and clears the VARIANT_BOOL at +0x1c.
extern "C" const IID IID_IBrowserViewExternal;
extern "C" const CLSID CLSID_BrowserViewExternal;
extern "C" const IID LIBID_RobloxLib;
struct __declspec(uuid("dd754d30-321a-45a2-a40c-75783afabfab")) _IBrowserViewExternalEvents;

// IDispatchImpl vtable 0080d714 slots 7 and 8.
// IID from the first entry of the COM map table 0080d64c.
struct __declspec(novtable) __declspec(uuid("e2ece10d-9997-414b-b40b-0928b8f3cadb")) IBrowserViewExternal : IDispatch {
    STDMETHOD(get_IsIDE)(VARIANT_BOOL* result) = 0;   // 00410f90: copies the VARIANT_BOOL at +0x1c
    STDMETHOD(GetApp)(IDispatch** result) = 0;        // 00410fe0: "IBrowserViewExternal::GetApp-0x%X"; CoCreateInstance of
                                                      // CLSID eec6b245-01be-4a51-92ba-2afdaf97581b / IID 54f58168-734e-4379-b198-64b0826a002e
};

template <class T>
class CProxy_IBrowserViewExternalEvents
    : public ATL::IConnectionPointImpl<T, &__uuidof(_IBrowserViewExternalEvents), ATL::CComDynamicUnkArray> {
};

class ATL_NO_VTABLE CBrowserViewExternal
    : public ATL::CComObjectRootEx<ATL::CComSingleThreadModel>,
      public ATL::CComCoClass<CBrowserViewExternal, &CLSID_BrowserViewExternal>,
      public ATL::ISupportErrorInfoImpl<&IID_IBrowserViewExternal>,
      public ATL::IConnectionPointContainerImpl<CBrowserViewExternal>,
      public CProxy_IBrowserViewExternalEvents<CBrowserViewExternal>,
      public ATL::IDispatchImpl<IBrowserViewExternal, &IID_IBrowserViewExternal, &LIBID_RobloxLib, 1, 0> {
public:
    DECLARE_REGISTRY_RESOURCEID(119)
    // CComCreator<CComObject<CBrowserViewExternal>>::CreateInstance 0040f9a0 and the creator 0040fbf0 bracket the
    // construct protocol with m_dwRef++ / m_dwRef-- (0040fa14 / 0040fa17), the InternalFinalConstructAddRef/Release
    // pair this macro enables (as in App.h, CContent.h and CWorkspace.h).
    DECLARE_PROTECT_FINAL_CONSTRUCT()
    CBrowserViewExternal() : isIDE(VARIANT_FALSE) {}
    STDMETHOD(get_IsIDE)(VARIANT_BOOL* result);
    STDMETHOD(GetApp)(IDispatch** result);

    // _ATL_INTMAP_ENTRY table 0080d64c: IBrowserViewExternal +0x14, IDispatch +0x14, ISupportErrorInfo +0,
    // IConnectionPointContainer +4 (all simple entries).
    BEGIN_COM_MAP(CBrowserViewExternal)
        COM_INTERFACE_ENTRY(IBrowserViewExternal)
        COM_INTERFACE_ENTRY(IDispatch)
        COM_INTERFACE_ENTRY(ISupportErrorInfo)
        COM_INTERFACE_ENTRY(IConnectionPointContainer)
    END_COM_MAP()

    BEGIN_CONNECTION_POINT_MAP(CBrowserViewExternal)
        CONNECTION_POINT_ENTRY(__uuidof(_IBrowserViewExternalEvents))
    END_CONNECTION_POINT_MAP()

    VARIANT_BOOL isIDE;     // +0x1c: set by CBrowserView::OnGetExternal (dynamic_cast to CIDEBrowserView)
};

// Original 0040fbf0: new ATL::CComObjectNoLock<CBrowserViewExternal> (0x20 bytes) with the ATL construct
// protocol; cdecl, second argument unused by the body (CBrowserView::OnGetExternal passes 0).
HRESULT __cdecl createBrowserViewExternal(ATL::CComObjectNoLock<CBrowserViewExternal>** result, int unused);

extern "C" const CLSID CLSID_App;
extern "C" const IID IID_IApp;

// 00429330 (bound by workspace-save-trial / workspace-site-trust-working): reports an error for a COM class and
// returns the HRESULT. Declared ad hoc the same way by the committed CContentUpload.cpp / CWorkspaceExecScriptHelper.cpp.
HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);

void __cdecl InitializeIcons(CXTPImageManager* imageManager);

IMPLEMENT_DYNCREATE(CBrowserView, CSecureHtmlView)
IMPLEMENT_DYNCREATE(CIDEBrowserView, CBrowserView)
IMPLEMENT_DYNCREATE(CPlayBrowserView, CBrowserView)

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
	toolBar.LoadToolBar(IDR_BROWSER, FALSE);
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
			offline.Format("res://%s/%d", path, IDR_HTML_OFFLINE);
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
