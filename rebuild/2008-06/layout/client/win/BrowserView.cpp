// BrowserView.cpp
// Embedded web browser view with address toolbar and a script-visible external object.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define _ATL_APARTMENT_THREADED
#include <atlbase.h>
#include <atlcom.h>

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
    // pair this macro enables (as in CApp2008.h, CContent.h and CWorkspace.h).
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
#include <guiddef.h>

// 2008-06 native declarations used only by the CBrowserViewExternal unit (inactive; app range 00410000..00414000).
// CBrowserViewExternal::GetApp 00410fe0 passes these two GUIDs to CoCreateInstance (CLSCTX_ALL):
//   * 00816508 = {EEC6B245-01BE-4A51-92BA-2AFDAF97581B}: the "App Class" coclass of REGISTRY resource 110
//     (ProgID Roblox.App), a TKIND_COCLASS entry of the embedded TYPELIB;
//   * 0080b468 = {54F58168-734E-4379-B198-64B0826A002E}: the dispatch interface that follows that coclass in the
//     TYPELIB. The names follow the MIDL CLSID_<coclass> / IID_I<coclass> convention (codegen analog names).
extern "C" const CLSID CLSID_App;
extern "C" const IID IID_IApp;

// 00429330 (bound by workspace-save-trial / workspace-site-trust-working): reports an error for a COM class and
// returns the HRESULT. Declared ad hoc the same way by the committed CContentUpload.cpp / CWorkspaceExecScriptHelper.cpp.
HRESULT __cdecl reportWorkspaceSiteError(REFCLSID, const char*, HRESULT);
#include "CBrowserView.h"
#include "CBrowserDoc.h"
#include <SensAPI.h>
#include "util/Http.h"
#include "CRobloxDoc.h"
#include "LogManager.h"

#include "CChatPrompt.h"
#include <XTToolkitPro.h>
#include "Network/Players.h"
#include "v8datamodel/DataModel.h"
#include "ChatEnter.h"
#include "v8tree/ServiceFind.h"
#include "CSelectionCaption.h"
#include "COutputView.h"
#include "RobloxResource.h"
#include <atlenc.h>
#include "CWebToolbox.h"
#include "DHTMLWindow.h"
#include "CContent.h"
#include "Network/Client.h"
#include "LuaHtmlBinder.h" // CLuaHtmlView (CHtmlView base, CLuaFunction pointer +0xfc)
#include "v8datamodel/Workspace.h"
#include "reflection/Metadata.h"
#include <afxpriv.h>
#include <shlwapi.h>
#include "v8xml/SerializerV2.h"
#include <fstream>
#include "CInsertObjectDialog.h"
#include "v8datamodel/Selection.h"
#include "InsertObject.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/SpecialShape.h"
#include "util/Sound.h"
#include "util/ContentProvider.h"
#include <afxdlgs.h>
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

IMPLEMENT_DYNCREATE(CChatPrompt, CEditView)

CChatPrompt::CChatPrompt() : hostWindow(0), players(0) {}

// bind the chat widget to a DataModel and its player service.
void CChatPrompt::bind(RBX::DataModel* model, CWnd* host)
{
	context = RBX::shared_from(model);
	RBX::DataModel::Lock lock(context);
	if (chat)
	{
		chat->owner = 0;
		chat->setParent(0);
		chat.reset();
	}
	hostWindow = host;
	players = model ? model->create<RBX::Network::Players>() : 0;
	if (model)
	{
		chat = RBX::Creatable<RBX::Instance>::create<ChatEnter>();
		chat->owner = this;
		chat->setParent(model->guiHooks.get());
	}
	if (m_hWnd)
		EnableWindow(players != 0);
}

CChatPrompt::~CChatPrompt()
{
	bind(NULL, NULL);
}

ChatEnter::ChatEnter() {}

ChatEnter::~ChatEnter() {}

// Opens the chat box when the slash key is pressed.
RBX::GuiResponse ChatEnter::process(const RBX::GuiEvent& event)
{
	if (event.eventType == RBX::UIEvent::KEY_DOWN && event.key == SDLK_SLASH)
	{
		owner->PostMessage(WM_USER + 0x68, 0, 0);
		return RBX::GuiResponse::used();
	}
	return RBX::GuiResponse::notUsed();
}

const char* chatPromptText = "To chat click here or press the \"/\" key";

BEGIN_MESSAGE_MAP(CChatPrompt, CEditView)
ON_CONTROL_REFLECT(EN_CHANGE, OnChange)
ON_WM_CHAR()
ON_WM_SYSCHAR()
ON_MESSAGE(WM_USER + 0x68, OnFocusMessage)
ON_CONTROL_REFLECT(EN_SETFOCUS, OnSetFocusReflect)
ON_WM_CREATE()
ON_WM_CTLCOLOR_REFLECT()
END_MESSAGE_MAP()

// Removes scrollbars and starts the box disabled.
BOOL CChatPrompt::PreCreateWindow(CREATESTRUCT& cs)
{
	if (!CEditView::PreCreateWindow(cs))
		return FALSE;
	cs.style &= ~(WS_VSCROLL | WS_HSCROLL | ES_AUTOHSCROLL);
	cs.style |= WS_DISABLED;
	return TRUE;
}

void CChatPrompt::OnChange() {}

// Clears the placeholder text on focus.
void CChatPrompt::OnSetFocusReflect()
{
	CString text;
	GetWindowText(text);
	if (text.Compare(chatPromptText) == 0)
		SetWindowText("");
}

// Sets the dark brush, bold font and placeholder text.
int CChatPrompt::OnCreate(LPCREATESTRUCT cs)
{
	brush.Attach(CreateSolidBrush(0x404040));
	if (CEditView::OnCreate(cs) == -1)
		return -1;
	SetFont(XTPPaintManager()->GetRegularBoldFont());
	SetWindowText(chatPromptText);
	return 0;
}

void CChatPrompt::OnSysChar(UINT, UINT, UINT)
{
	Default();
}

// Sends the chat on Enter and cancels back to the view on Escape.
void CChatPrompt::OnChar(UINT ch, UINT, UINT)
{
	if (ch != VK_RETURN)
	{
		if (ch != VK_ESCAPE)
		{
			Default();
			return;
		}
		SetWindowText(chatPromptText);
		hostWindow->SetFocus();
		return;
	}
	CString text;
	GetWindowText(text);
	if (players && !text.IsEmpty())
	{
		try
		{
			{
				RBX::DataModel::Lock lock(context);
				players->chat(std::string(static_cast<const char*>(text)));
			}
			SetWindowText(chatPromptText);
		}
		catch (const std::exception&)
		{
		}
	}
	hostWindow->SetFocus();
}

LRESULT CChatPrompt::OnFocusMessage(WPARAM, LPARAM)
{
	SetFocus();
	return 0;
}

// Picks light colours while focused and dark ones otherwise.
HBRUSH CChatPrompt::CtlColor(CDC* dc, UINT)
{
	if (GetFocus() == this)
	{
		dc->SetTextColor(0);
		dc->SetBkColor(0x00fae6e6);
	}
	else
	{
		dc->SetTextColor(0x00c8ffff);
		dc->SetBkColor(0x00404040);
	}
	return brush;
}

// Builds the caption from the selection's common class, name and count.
void CSelectionCaption::updateCaption()
{
	if (!m_hWnd)
		return;
	CString caption;
	std::string name;
	if (selection)
	{
		RBX::DataModel::Lock request(dataModel);
		std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator it = selection->selection->begin();
		if (it != selection->selection->end())
		{
			name = (*it)->getName();
			const RBX::Name* commonClass = &(*it)->getClassName();
			while (++it != selection->selection->end())
			{
				if ((*it)->getName() != name)
				{
					name = "";
					if (!commonClass)
						break;
				}
				if (&(*it)->getClassName() != commonClass)
				{
					commonClass = 0;
					if (name == "")
						break;
				}
			}
			if (commonClass)
			{
				if (name != "")
				{
					if (selection->selection->size() > 1)
					{
						const char* className = commonClass->name.c_str();
						caption.Format(0xb5, className, name.c_str(), static_cast<int>(selection->selection->size()));
					}
					else
					{
						const char* className = commonClass->name.c_str();
						caption.Format(0xb4, className, name.c_str());
					}
				}
				else
					caption.Format(0xb6, commonClass->name.c_str(), static_cast<int>(selection->selection->size()));
			}
			else
				caption.Format(0xb7, static_cast<int>(selection->selection->size()));
		}
	}
	UpdateCaption(caption, NULL);
}

IMPLEMENT_DYNAMIC(CSelectionCaption, CStatic)

BEGIN_MESSAGE_MAP(CSelectionCaption, CWnd)
ON_WM_CREATE()
END_MESSAGE_MAP()

CSelectionCaption::CSelectionCaption() {}

bool CSelectionCaption::filter(
    const RBX::Selection*, const RBX::SelectionChanged&, const RBX::Selection*, const RBX::SelectionChanged&)
{
	return true;
}

BOOL CSelectionCaption::PreCreateWindow(CREATESTRUCT& create)
{
	return CWnd::PreCreateWindow(create);
}

BOOL CSelectionCaption::Create(LPCTSTR text, DWORD style, const RECT& bounds, CWnd* parent, UINT id)
{
	return CStatic::Create(text, style, bounds, parent, id);
}

// Fills in the caption on creation.
int CSelectionCaption::OnCreate(LPCREATESTRUCT)
{
	if (Default() == -1)
		return -1;
	refresh();
	return 0;
}

void CSelectionCaption::onMarshaledEvent(const RBX::Selection*, RBX::SelectionChanged)
{
	updateCaption();
}

typedef RBX::Notifier<RBX::Selection, RBX::SelectionChanged> SelectionNotifier;

CSelectionCaption::~CSelectionCaption()
{
	RBX::DataModel::Lock lock(dataModel);
	SelectionNotifier::disconnect(selection, this);
}

// Moves the selection listener to a new data model.
void CSelectionCaption::update(boost::shared_ptr<RBX::DataModel> model, boost::shared_ptr<RBX::DataModel>)
{
	{
		RBX::DataModel::Lock lock(dataModel);
		SelectionNotifier::disconnect(selection, this);
		selection.reset();
	}
	dataModel.reset();
	if (model)
	{
		dataModel = model;
		RBX::DataModel::Lock lock(dataModel);
		selection = RBX::shared_from(RBX::ServiceProvider::create<RBX::Selection>(dataModel.get()));
		SelectionNotifier::connect(selection, this);
	}
	if (!selection)
		updateCaption();
}

#define WM_STANDARD_OUT_MESSAGE (WM_USER + 0x65)

IMPLEMENT_DYNAMIC(COutputView, CSecureHtmlView)

COutputView::COutputView() {}

void COutputView::OnInitialUpdate()
{
	CSecureHtmlView::OnInitialUpdate();
	LoadFromResource(IDR_HTML_OUTPUT);
}

// Finds the output element once the page has loaded.
void COutputView::OnDocumentComplete(LPCTSTR)
{
	document = GetHtmlDocument();
	if (document)
	{
		CComPtr<IHTMLElementCollection> all;
		document->get_all(&all);
		CComPtr<IDispatch> item;
		all->item(CComVariant("output"), CComVariant(), &item);
		output = item;
	}
	else
	{
		output.Release();
	}
}

// Appends a line, scrolls to it and drops the oldest beyond a fixed limit.
void COutputView::appendElement(IHTMLElement* element)
{
	CComQIPtr<IHTMLDOMNode> node(element);
	CComPtr<IHTMLDOMNode> appended;
	if (output->appendChild(node, &appended) == S_OK)
	{
		element->scrollIntoView(CComVariant((short)0));
		nodes.push_back(node);
		if (nodes.size() > 250)
		{
			CComPtr<IHTMLDOMNode> removed;
			output->removeChild(nodes.front(), &removed);
			nodes.pop_front();
		}
	}
}

IMPLEMENT_DYNCREATE(CStandardOutputView, COutputView)

BEGIN_MESSAGE_MAP(CStandardOutputView, COutputView)
ON_MESSAGE(WM_STANDARD_OUT_MESSAGE, OnStandardOutMessage)
END_MESSAGE_MAP()

// Subscribes to standard output messages.
CStandardOutputView::CStandardOutputView()
{
	restrictDownloads = true;
	boost::mutex::scoped_lock lock(RBX::StandardOut::singleton()->sync);
	RBX::Notifier<RBX::StandardOut, RBX::StandardOutMessage>::connect(RBX::StandardOut::singleton(), this);
}

CStandardOutputView::~CStandardOutputView()
{
	boost::mutex::scoped_lock lock(RBX::StandardOut::singleton()->sync);
	RBX::Notifier<RBX::StandardOut, RBX::StandardOutMessage>::disconnect(RBX::StandardOut::singleton(), this);
}

// Queues a message and posts a window message to process it on the UI thread.
void CStandardOutputView::onEvent(const RBX::StandardOut*, RBX::StandardOutMessage message)
{
	boost::mutex::scoped_lock lock(messagesLock);
	if (messages.empty())
		::PostMessage(m_hWnd, WM_STANDARD_OUT_MESSAGE, 0, 0);
	messages.push_back(message);
	if (messages.size() > 250)
		messages.pop_front();
}

// Escapes a message and adds it as styled HTML with an optional timestamp.
void CStandardOutputView::appendMessage(RBX::MessageType type, const char* message, __time64_t time)
{
	CStringW text(message);
	CStringW escaped;
	int length = ATL::EscapeXML(text, text.GetLength(), NULL, 0);
	ATL::EscapeXML(text, text.GetLength(), escaped.GetBufferSetLength(length), length);
	escaped.ReleaseBuffer();

	CStringW html;
	if (type != RBX::MESSAGE_OUTPUT && time != 0)
	{
		char buffer[32];
		_ctime64_s(buffer, 32, &time);
		html = buffer;
		html += " - ";
	}
	switch (type)
	{
	case RBX::MESSAGE_INFO:
		html += "<FONT color=\"blue\">";
		html += escaped;
		html += "</FONT>";
		break;
	case RBX::MESSAGE_WARNING:
		html += "<STRONG><FONT color=\"orange\">";
		html += escaped;
		html += "</FONT>";
		break;
	case RBX::MESSAGE_ERROR:
		html += "<STRONG><FONT color=\"red\">";
		html += escaped;
		html += "</FONT>";
		break;
	case RBX::MESSAGE_OUTPUT:
		html += escaped;
		break;
	}

	CComPtr<IHTMLElement> element;
	if (document)
	{
		document->createElement(CComBSTR("DIV"), &element);
		element->put_innerHTML(CComBSTR(html));
		appendElement(element);
	}
}

// Drains the queued messages into the view.
LRESULT CStandardOutputView::OnStandardOutMessage(WPARAM, LPARAM)
{
	for (;;)
	{
		std::string text;
		RBX::MessageType type;
		__time64_t time;
		{
			boost::mutex::scoped_lock lock(messagesLock);
			if (messages.empty())
				break;
			if (messages.size() > 250)
			{
				messages.pop_front();
				continue;
			}
			type = messages.front().type;
			text = messages.front().message;
			time = messages.front().time;
			messages.pop_front();
		}
		appendMessage(type, text.c_str(), time);
	}
	return 0;
}

IMPLEMENT_DYNCREATE(CWebToolbox, CSecureHtmlView)

BEGIN_MESSAGE_MAP(CWebToolbox, CHtmlView)
ON_WM_GETMINMAXINFO()
ON_WM_SETFOCUS()
ON_WM_MOUSEACTIVATE()
ON_WM_LBUTTONUP()
ON_WM_ACTIVATE()
END_MESSAGE_MAP()

CWebToolbox::CWebToolbox() {}

CWebToolbox::~CWebToolbox() {}

// Loads the toolbox web page.
void CWebToolbox::OnInitialUpdate()
{
	CSecureHtmlView::OnInitialUpdate();
	CString url = applicationBaseUrl() + "/IDE/ClientToolbox.aspx";
	Navigate(url);
}

// Returns focus to the owner window when activated.
void CWebToolbox::OnActivateView(BOOL activate, CView* activateView, CView* deactiveView)
{
	CSecureHtmlView::OnActivateView(activate, activateView, deactiveView);
	if (owner)
		owner->SetFocus();
}

// Exposes the script external object to the page.
HRESULT CWebToolbox::OnGetExternal(LPDISPATCH* dispatch)
{
	if (owner)
		owner->SetFocus();
	CComPtr<IDispatch> result = external;
	return result.CopyTo(dispatch);
}

// Sets browser host UI flags.
HRESULT CWebToolbox::OnGetHostInfo(DOCHOSTUIINFO* info)
{
	HRESULT hr = CSecureHtmlView::OnGetHostInfo(info);
	if (hr == S_OK)
		info->dwFlags |= 0x1844017;
	return hr;
}

// Returns focus to the owner window.
HRESULT CWebToolbox::OnDocWindowActivate(BOOL)
{
	if (owner)
		owner->SetFocus();
	return CSecureHtmlView::OnDocWindowActivate(FALSE);
}

// Returns focus to the owner window.
HRESULT CWebToolbox::OnFrameWindowActivate(BOOL)
{
	if (owner)
		owner->SetFocus();
	return CSecureHtmlView::OnFrameWindowActivate(FALSE);
}

void CWebToolbox::OnGetMinMaxInfo(MINMAXINFO* info)
{
	CSecureHtmlView::OnGetMinMaxInfo(info);
	info->ptMaxSize.y = 50;
}

// Passes focus on to the owner window.
void CWebToolbox::OnSetFocus(CWnd* oldWnd)
{
	CSecureHtmlView::OnSetFocus(oldWnd);
	if (owner)
		owner->SetFocus();
}

// Gives focus to the owner without activating the toolbox.
int CWebToolbox::OnMouseActivate(CWnd*, UINT, UINT)
{
	if (owner)
		owner->SetFocus();
	return MA_NOACTIVATE;
}

// Returns focus to the owner after a click.
void CWebToolbox::OnLButtonUp(UINT flags, CPoint point)
{
	CSecureHtmlView::OnLButtonUp(flags, point);
	if (owner)
		owner->SetFocus();
}

// Returns focus to the owner on activation.
void CWebToolbox::OnActivate(UINT state, CWnd* other, BOOL minimized)
{
	CSecureHtmlView::OnActivate(state, other, minimized);
	if (owner)
		owner->SetFocus();
}

// Opens a toolbox category page.
void CWebToolbox::showPage(int page)
{
    CString url;
    url.Format("%s/IDE/ClientToolbox.aspx?Category=%d", static_cast<LPCSTR>(applicationBaseUrl()), page);
    Navigate(static_cast<LPCSTR>(url));
}

char sDHTMLWindowService[] = "HtmlService";

static std::map<DWORD, Marshaller*> marshallers;
static boost::recursive_mutex marshallersLock;

Marshaller* acquireMarshaller()
{
	boost::recursive_mutex::scoped_lock lock(marshallersLock);
	DWORD threadId = ::GetCurrentThreadId();
	std::map<DWORD, Marshaller*>::iterator iter = marshallers.find(threadId);
	if (iter != marshallers.end())
	{
		iter->second->useCount++;
		return iter->second;
	}
	Marshaller* marshaller = new Marshaller(threadId);
	marshallers[threadId] = marshaller;
	marshaller->useCount++;
	return marshaller;
}

void initializeHtmlMarshaller()
{
	htmlMarshaller = acquireMarshaller();
}

DHTMLWindowService::DHTMLWindowService()
{
	setName("WindowService");
}

Marshaller::Marshaller(DWORD threadId) : useCount(0)
{
	this->threadId = threadId;
	Create(NULL, NULL, NULL, WS_POPUP);
}

Marshaller::~Marshaller() {}

// Runs the next queued function on the UI thread.
LRESULT Marshaller::onExecute(UINT, WPARAM, LPARAM, BOOL&)
{
	try
	{
		boost::function0<void> function;
		{
			boost::mutex::scoped_lock lock(mutex);
			function = queue.front();
			queue.pop_front();
		}
		function();
	}
	catch (std::exception& e)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e);
	}
	return 0;
}

// Queues a function and posts a message to run it.
void Marshaller::post(boost::function0<void> function)
{
	{
		boost::mutex::scoped_lock lock(mutex);
		queue.push_back(function);
	}
	::PostMessage(m_hWnd, WM_USER + 0x65, 0, 0);
}

void Marshaller::OnFinalMessage(HWND)
{
	delete this;
}

char sDHTMLWindow[] = "HtmlWindow";

bool DHTMLWindow::showAllowed;
Marshaller* htmlMarshaller;

void DHTMLWindow::close()
{
	setParent(NULL);
}

void DHTMLWindow::show()
{
	if (showAllowed)
		htmlMarshaller->post(boost::bind(&DHTMLWindow::doShow, RBX::shared_from(this)));
}

void DHTMLWindow::resize(int x, int y)
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doResize, RBX::shared_from(this), x, y));
}

void DHTMLWindow::setCallback(RBX::Lua::FunctionRef function)
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doSetCallback, RBX::shared_from(this), function));
}

void DHTMLWindow::navigate(std::string url)
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doNavigate, RBX::shared_from(this), url));
}

void DHTMLWindow::setBody(std::string html)
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doSetBody, RBX::shared_from(this), html));
}

// Binds an object's property to an HTML element.
void DHTMLWindow::bind(boost::shared_ptr<RBX::Instance> object, std::string property, std::string htmlElementId)
{
	if (!object)
		throw std::runtime_error("The object to bind to must not be nil");
	RBX::Reflection::PropertyIterator iter = object->findProperty(RBX::Name::lookup(property));
	if (iter == object->properties_end())
		throw std::runtime_error(G3D::format("Instance does not have property %s", property));
	const RBX::Reflection::PropertyDescriptor& descriptor = (*iter).getDescriptor();
	htmlMarshaller->post(
	    boost::bind(&DHTMLWindow::doBind, RBX::shared_from(this), object, boost::cref(descriptor), htmlElementId));
}

void DHTMLWindow::unbind()
{
	htmlMarshaller->post(boost::bind(&DHTMLWindow::doWithView, RBX::shared_from(this), &CLuaHtmlView::unbindAll));
}

// Centres and shows the window.
void DHTMLWindow::doShow()
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
	{
		view->GetParentFrame()->CenterWindow();
		view->GetParentFrame()->ShowWindow(SW_SHOW);
	}
}

// Resizes the window.
void DHTMLWindow::doResize(int x, int y)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->GetParentFrame()->SetWindowPos(NULL, 0, 0, x, y, SWP_NOMOVE | SWP_NOZORDER);
}

// Sets the script callback for page events.
void DHTMLWindow::doSetCallback(RBX::Lua::FunctionRef function)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->callback->function = function;
}

// Navigates the view to a URL.
void DHTMLWindow::doNavigate(std::string url)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->Navigate(url.c_str());
}

// Replaces the page body HTML.
void DHTMLWindow::doSetBody(std::string html)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->setBody(html.c_str());
}

// Binds the property to the element in the view.
void DHTMLWindow::doBind(boost::shared_ptr<RBX::Instance> object, const RBX::Reflection::PropertyDescriptor& property,
    std::string htmlElementId)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		view->bindElement(object, property, htmlElementId.c_str());
}

// Runs a function on the view if it still exists.
void DHTMLWindow::doWithView(boost::function1<void, CLuaHtmlView*> function)
{
	boost::recursive_mutex::scoped_lock lock(viewLock);
	if (view)
		function(view);
}

using namespace RBX;

static Reflection::BoundFuncDesc<DHTMLWindow, void(std::string), 1> func_Navigate(&DHTMLWindow::navigate, "Navigate",
    "url", "about:blank", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<DHTMLWindow, void(std::string), 1> func_SetBody(
    &DHTMLWindow::setBody, "SetBody", "html", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<DHTMLWindow, void(Lua::FunctionRef), 1> func_SetCallback(&DHTMLWindow::setCallback,
    "SetCallback", "function", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<DHTMLWindow, void(int, int), 2> func_Resize(
    &DHTMLWindow::resize, "Resize", "x", "y", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Show(
    &DHTMLWindow::show, "Show", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Close(
    &DHTMLWindow::close, "Close", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<DHTMLWindow, void(boost::shared_ptr<Instance>, std::string, std::string), 3> func_Bind(
    &DHTMLWindow::bind, "Bind", "object", "property", "htmlElementId",
    Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::BoundFuncDesc<DHTMLWindow, void(), 0> func_Unbind(
    &DHTMLWindow::unbind, "Unbind", Reflection::FunctionDescriptor::NeedTrustedCaller);
static Reflection::SignalDesc<DHTMLWindow, void(std::string)> event_DocumentComplete(
    "DocumentComplete", "url");

void acquireHtmlMarshaller()
{
	htmlMarshaller = acquireMarshaller();
}

OBJECT_ENTRY_AUTO(CLSID_Content, CContent)

bool DHTMLWindowService::askAddChild(const RBX::Instance* instance) const
{
	return dynamic_cast<const DHTMLWindow*>(instance) != 0;
}

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			char sEvents[] = "ReflectionMetadataEvents";

			char sFunctions[] = "ReflectionMetadataFunctions";

			char sProperties[] = "ReflectionMetadataProperties";

			char sMember[] = "ReflectionMetadataMember";

			char sClass[] = "ReflectionMetadataClass";

			char sItem[] = "ReflectionMetadataItem";

			char sClasses[] = "ReflectionMetadataClasses";

			// Adds a metadata entry for a class, or just marks the existing one if already present.
			void Classes::addClass(const RBX::Reflection::ClassDescriptor& descriptor)
			{
				Instance* existing;
				const std::string& key = descriptor.name.name;
				existing = findFirstChildByName(key);
				if (existing)
				{
					static_cast<Item*>(existing)->browsable = false;
					return;
				}

				boost::shared_ptr<Class> c = Creatable<Instance>::create<Class>();
				c.get()->setName(descriptor.name.name);
				c.get()->browsable = false;
				c.get()->setParent(this);
			}

			// Finds a class's metadata by name, optionally falling back to its base classes.
			RBX::Reflection::Metadata::Class* Classes::lookup(
			    const RBX::Reflection::ClassDescriptor& descriptor, bool recursive) const
			{
				Instance* result = findFirstChildByName(descriptor.name.toString());
				if (result)
					return static_cast<Class*>(result);

				if (recursive && descriptor.getBase())
					return lookup(*descriptor.getBase(), true);

				return 0;
			}
		}
	}

	template<>
	const Name& FactoryProduct<Metadata::Reflection, Instance, Metadata::sReflection>::getClassName() const
	{
		return Name::declare<Metadata::sReflection>();
	}

	namespace Reflection
	{
		namespace Metadata
		{
			char sReflection[] = "ReflectionMetadata";

			Reflection::Reflection() : classes(NULL) {}

			Reflection::~Reflection() {}

			bool Reflection::askAddChild(const Instance* child) const
			{
				return dynamic_cast<const RBX::Reflection::Metadata::Classes*>(child) != NULL;
			}

			Classes::Classes() {}

			Classes::~Classes() {}

			bool Classes::askAddChild(const Instance* child) const
			{
				return dynamic_cast<const Class*>(child) != NULL;
			}

			static Instance* childOf(Instance* parent, const std::string& name)
			{
				if (parent)
					return parent->findFirstChildByName(name);
				return NULL;
			}

			// Finds the metadata entry for a property of a class.
			RBX::Reflection::Metadata::Member* Reflection::lookup(
			    const RBX::Reflection::PropertyDescriptor& descriptor) const
			{
				Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
				if (item)
				{
					RBX::Reflection::Metadata::Properties* members =
					    item->findFirstChildOfType<RBX::Reflection::Metadata::Properties>();
					if (members)
						return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
				}
				return NULL;
			}

			// Finds the metadata entry for a function of a class.
			RBX::Reflection::Metadata::Member* Reflection::lookup(
			    const RBX::Reflection::FunctionDescriptor& descriptor) const
			{
				Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
				if (item)
				{
					RBX::Reflection::Metadata::Functions* members =
					    item->findFirstChildOfType<RBX::Reflection::Metadata::Functions>();
					if (members)
						return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
				}
				return NULL;
			}

			// Finds the metadata entry for a signal of a class.
			RBX::Reflection::Metadata::Member* Reflection::lookup(
			    const RBX::Reflection::SignalDescriptor& descriptor) const
			{
				Instance* item = classes ? childOf(classes, descriptor.owner.name.name) : NULL;
				if (item)
				{
					RBX::Reflection::Metadata::Events* members =
					    item->findFirstChildOfType<RBX::Reflection::Metadata::Events>();
					if (members)
						return static_cast<RBX::Reflection::Metadata::Member*>(childOf(members, descriptor.name.name));
				}
				return NULL;
			}

			// Creates the shared metadata object once and loads the XML file beside the executable.
			boost::shared_ptr<Reflection> Reflection::singleton()
			{
				static boost::shared_ptr<Reflection> cached;
				if (!cached)
				{
					cached = Creatable<Instance>::create<Reflection>();
					CString filename;
					AfxGetModuleShortFileName(AfxGetApp()->m_hInstance, filename);
					CString directory((const char*)filename);
					PathRemoveFileSpecA(directory.GetBuffer(directory.GetLength()));
					directory.ReleaseBuffer();
					cached->load((const char*)(directory + "\\ReflectionMetadata.xml"));
				}
				return cached;
			}

			// Parses the metadata XML file and hooks up the class list.
			void Reflection::load(std::string filename)
			{
				if (filename.size() == 0)
					return;
				std::ifstream stream(filename.c_str(), std::ios::in | std::ios::binary);
				TextXmlParser parser(stream.rdbuf());
				std::auto_ptr<XmlElement> root(parser.parse());
				MergeBinder binder;
				readChildren(root.get(), binder);
				binder.resolveRefs();
				classes = findFirstChildOfType<RBX::Reflection::Metadata::Classes>();
				if (classes)
				{
					classes->addClass(RBX::Reflection::ClassDescriptor::rootDescriptor());
					classes->addClass(Instance::classDescriptor());
					classes->addClass(Reflection::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Classes::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Item::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Class::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Member::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Properties::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Functions::classDescriptor());
					classes->addClass(RBX::Reflection::Metadata::Events::classDescriptor());
				}
			}

			// Finds class metadata through the class list, or returns null if none is loaded.
			RBX::Reflection::Metadata::Class* Reflection::lookup(const RBX::Reflection::ClassDescriptor& descriptor,
			    bool flag) const
			{
			    if (classes)
			        return classes->lookup(descriptor, flag);
			    return 0;
			}

			Members::Members() {}

			bool Members::askAddChild(const Instance* child) const
			{
				return dynamic_cast<const Member*>(child) != NULL;
			}

			Member::Member() {}

			Member::~Member() {}

			Properties::Properties() {}

			Properties::~Properties() {}

			Functions::Functions() {}

			Functions::~Functions() {}

			Events::Events() {}

			Events::~Events() {}

			// Returns the class's icon index, never negative, consulting the parent when unset.
			int Class::getImageIndex() const
			{
				if (explorerImageIndex == -1)
					return dynamic_cast<const Class*>(getParent()) &&
					       dynamic_cast<const Class*>(getParent())->getImageIndex();
				return (std::max)(explorerImageIndex, 0);
			}
		} // namespace Metadata
	} // namespace Reflection

	// Returns this class's sort order in the explorer, inheriting a flag from the parent class.
	int Reflection::Metadata::Class::explorerOrder() const
	{
		if (explorerOrderIndex)
			return explorerOrderIndex;
		if (dynamic_cast<Class*>(getParent()))
		{
			if (dynamic_cast<Class*>(getParent())->explorerOrder())
				return 1;
		}
		return 0;
	}

	template<>
	inline const Name& FactoryProduct<Reflection::Metadata::Class, Reflection::Metadata::Item,
	    Reflection::Metadata::sClass>::getClassName() const
	{
		return Name::declare<Reflection::Metadata::sClass>();
	}

	namespace Reflection
	{
		namespace Metadata
		{
			Class::Class() : explorerOrderIndex(-1), explorerImageIndex(0) {}

			bool Class::askAddChild(const Instance* child) const
			{
				return dynamic_cast<const Members*>(child) != NULL;
			}
		}
	}

	// Shifts a chain of index ranges down after an element is removed.
	void RaiseRange::removeIndex(size_t removed)
	{
		RaiseRange* range = this;
		do
		{
			if (range->upper > removed)
				--range->upper;
			if (range->index >= removed)
				--range->index;
			range = range->previous;
		} while (range);
	}

	template<>
	const Name& NonFactoryProduct<Instance, Reflection::Metadata::sItem>::getClassName() const
	{
		return Name::declare<Reflection::Metadata::sItem>();
	}

	namespace Reflection
	{
		namespace Metadata
		{
			Item::Item() : browsable(true), deprecated(false), preliminary(false) {}

			static BoundProp<bool, 1> prop_Browsable(
			    "Browsable", "Reflection", &Item::browsable, PropertyDescriptor::STANDARD);
			static BoundProp<bool, 1> prop_Deprecated(
			    "Deprecated", "Reflection", &Item::deprecated, PropertyDescriptor::STANDARD);
			static BoundProp<bool, 1> prop_Preliminary(
			    "Preliminary", "Reflection", &Item::preliminary, PropertyDescriptor::STANDARD);
			static BoundProp<std::string, 1> prop_summary(
			    "summary", "Reflection", &Item::summary, PropertyDescriptor::STANDARD);
			static BoundProp<int, 1> prop_ExplorerOrder(
			    "ExplorerOrder", "Reflection", &Class::explorerOrderIndex, PropertyDescriptor::STANDARD);
			static BoundProp<int, 1> prop_ExplorerImageIndex(
			    "ExplorerImageIndex", "Reflection", &Class::explorerImageIndex, PropertyDescriptor::STANDARD);
		}
	}
}

InsertService::InsertService(DataModel* dm) : RunStateVerb("Insert Service", dm) {}

// Asks for a class name and checks that it can be created as a service.
void InsertService::doIt(IDataState*)
{
	boost::shared_ptr<Instance> empty;
	CInsertObjectDialog dialog(empty, NULL);
	dialog.className = AfxGetApp()->GetProfileString("InsertService", "ClassName", NULL).GetBuffer();
	if (dialog.DoModal() == IDOK)
	{
		AfxGetApp()->WriteProfileString("InsertService", "ClassName", dialog.className);
		boost::shared_ptr<Instance> instance = dialog.selected;
		if (!instance)
		{
			CString error;
			error.Format(IDS_INSERTOBJECTFAILED, dialog.className);
			std::string message(error);
			throw std::runtime_error(message);
		}
		if (!ServiceProvider::create(dataModel, instance->getClassName()))
		{
			CString error;
			error.Format(IDS_CREATESERVICEFAILED, dialog.className);
			std::string message(error);
			throw std::runtime_error(message);
		}
	}
}

namespace RBX
{
	inline const Name& Verb::getName() const
	{
		return name;
	}
}

// Returns the single selected object, else Workspace if nothing is selected, else null.
Instance* InsertObject::target() const
{
	Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
	size_t count = selected->size();
	if (count == 1)
		return selected->front().get();
	if (count == 0)
		return dataModel->getWorkspace();
	return NULL;
}

// Shows the insert dialog, remembers the class chosen and creates it under the target.
void InsertObject::doIt(IDataState*)
{
	if (!target())
		throw std::runtime_error("InsertObject: Target Instance is NULL");
	boost::shared_ptr<Instance> parent = shared_from(target());
	CInsertObjectDialog dialog(parent, NULL);
	dialog.className = AfxGetApp()->GetProfileString("InsertObject", "ClassName", NULL).GetBuffer();
	if (dialog.DoModal() == IDOK)
	{
		AfxGetApp()->WriteProfileString("InsertObject", "ClassName", dialog.className);
		boost::shared_ptr<Instance> instance = dialog.selected;
		if (!instance)
		{
			CString error;
			error.Format(IDS_INSERTOBJECTFAILED, dialog.className);
			std::string message(error);
			throw std::runtime_error(message);
		}
		if (parent && !parent->canAddChild(instance.get()))
			throw std::runtime_error(G3D::format(
			    "%s cannot be a child of %s", instance->getClassNameStr().c_str(), parent->getName().c_str()));
		instance->setParent(parent.get());
		ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel))
		    ->setSelection(instance.get());
		recordCameraHistory(getName().c_str(), dataModel);
	}
}

// INFERRED: vtable slot 2 0041f9a0 = call target(); neg; sbb; neg (bool(target()))
bool InsertObject::isEnabled() const
{
	return target() != NULL;
}

InsertObject::InsertObject(DataModel* dm) : RunStateVerb("Insert Object", dm) {}

static ContentId registerImageFile(const char* path)
{
	std::ifstream file(path, std::ios::in | std::ios::binary);
	return registerImageContent(file, getMimeType(path));
}

// Ensures the content provider exists and returns the image path unchanged.
const CString& InsertDecal::prepareImage(const CString& path)
{
	if (dataModel)
		ServiceProvider::create<ContentProvider>(static_cast<const ServiceProvider*>(dataModel));
	return path;
}

// Asks for an image file and inserts it as a decal on the target.
void InsertDecal::doIt(IDataState*)
{
	CString filter;
	filter.LoadString(IDS_IMAGEFILTER);
	CFileDialog dialog(TRUE, NULL, NULL, 0, filter, NULL, 0, TRUE);
	if (dialog.DoModal() == IDOK)
	{
		ContentId content = registerImageFile(prepareImage(dialog.GetPathName()));
		boost::shared_ptr<Decal> instance = createInstance();
		instance->setTexture(content);
		instance->setName(std::string(dialog.GetFileTitle()));
		instance->setParent(getTarget());
		(dataModel ? dataModel->create<Selection>() : 0)->setSelection(instance.get());
		recordCameraHistory(getName().c_str(), workspace.get());
	}
}

InsertDecal::InsertDecal(DataModel* dm, const char* name) : EditSelectionVerb(std::string(name), dm) {}

boost::shared_ptr<Decal> InsertDecal::createInstance()
{
	return Creatable<Instance>::create<Decal>();
}

boost::shared_ptr<Decal> InsertTexture::createInstance()
{
	return Creatable<Instance>::create<Texture>();
}

// Returns the single selected part or special shape that a decal can go on.
Instance* InsertDecal::getTarget() const
{
	Selection* selected = ServiceProvider::create<Selection>(dataModel);
	if (selected->size() == 1)
	{
		Instance* item = selected->front().get();
		if (dynamic_cast<PartInstance*>(item))
			return item;
		if (dynamic_cast<SpecialShape*>(item))
			return item;
	}
	return NULL;
}

bool InsertDecal::isEnabled() const
{
	return EditSelectionVerb::isEnabled() && getTarget() != NULL;
}

#include "ClipboardVerbs.h"
#include <intrin.h>

namespace RBX
{
inline VerbContainer* Verb::getContainer() const
	{
		return container;
	}

template<>
	boost::shared_ptr<Workspace> shared_from<Workspace>(Workspace*);

	DeleteSelectionVerb::DeleteSelectionVerb(VerbContainer* container, DataModel* dm, std::string name)
	    : DeleteBase(container, dm, name)
	{
	}
}

CutVerb::CutVerb(DataModel* dm) : DeleteSelectionVerb(dm, dm, "Cut") {}

void CutVerb::doIt(IDataState* state)
{
	getContainer()->getVerb("Copy")->doIt(state);
	DeleteBase::doIt(state);
}

CopyVerb::CopyVerb(DataModel* dm) : EditSelectionVerb("Copy", dm) {}

// Enabled when the clipboard holds the right format and, for paste into, one item is selected.
bool PasteVerb::isEnabled() const
{
	if (::IsClipboardFormatAvailable(getClipboardFormat()) != 1)
		return false;
	if (!pasteInto)
		return true;
	Selection* selected = ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
	return selected->size() == 1;
}

PasteVerb::PasteVerb(DataModel* dm, bool into) : Verb(dm, into ? "PasteInto" : "Paste"), dataModel(dm), pasteInto(into)
{
}

// Inserts instances from clipboard XML, unless connected as a client.
void PasteVerb::doIt(IDataState* state)
{
	if (dataModel->findFirstChildByName("NetworkClient"))
		return;
	if (!OpenClipboard(AfxGetMainWnd()->m_hWnd))
		return;
	HGLOBAL data = GetClipboardData(getClipboardFormat());
	const char* text = static_cast<const char*>(GlobalLock(data));
	std::vector<boost::shared_ptr<Instance> > instances;
	{
		std::istringstream input(text, std::ios::in);
		TextXmlParser parser(input.rdbuf());
		std::auto_ptr<XmlElement> root(parser.parse());
		Selection* selected = dataModel ? dataModel->create<Selection>() : NULL;
		Instance* parent = pasteInto && selected->size() == 1 ? selected->front().get() : dataModel->getWorkspace();
		InsertMode mode = pasteInto ? INSERT_TO_TREE : INSERT_TO_3D_VIEW;
		SerializerV2 serializer;
		serializer.loadInstances(root.get(), instances);
		dataModel->getWorkspace()->insertInstances(instances, parent, mode, SUPPRESS_PROMPTS);
		selected->setSelection(instances.begin(), instances.end());
	}
	GlobalUnlock(data);
	CloseClipboard();
	const Name& verbName = getName();
	_ReadWriteBarrier();
	recordCameraHistory(verbName.c_str(), dataModel);
	state->setDirty(true);
}

void __cdecl collectSelection(XmlElement*, boost::shared_ptr<Instance>);

// Serializes the selection to XML on the clipboard.
void CopyVerb::doIt(IDataState*)
{
	XmlElement* root = SerializerV2::newRootElement();
	Selection* selected = dataModel ? dataModel->create<Selection>() : NULL;
	std::for_each(selected->selection->begin(), selected->selection->end(), boost::bind(&collectSelection, root, _1));
	std::ostringstream stream(std::ios::out);
	TextXmlWriter writer(stream);
	writer.serialize(root);
	delete root;
	if (OpenClipboard(AfxGetMainWnd()->m_hWnd))
	{
		EmptyClipboard();
		std::string text = stream.str();
		HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, text.length() + 1);
		char* destination = static_cast<char*>(GlobalLock(memory));
		strcpy(destination, text.c_str());
		GlobalUnlock(memory);
		SetClipboardData(getClipboardFormat(), memory);
		CloseClipboard();
	}
}

#include "util/LDrawEntities.h"

namespace RBX
{
	namespace LDraw2Lua
	{
		LDraw2RobloxColorMap::~LDraw2RobloxColorMap() {}

		LDraw2RobloxPartMap::~LDraw2RobloxPartMap() {}

		LDraw2RobloxColorMap::LDraw2RobloxColorMap(int ldraw, int roblox) : ldrawCode(ldraw), robloxCode(roblox) {}

		NativeRobloxPart::NativeRobloxPart(int shape, int formFactor, std::string size, std::string offset)
		    : shape(shape), formFactor(formFactor), size(size), offset(offset)
		{
		}

		LDraw2RobloxPartMap::LDraw2RobloxPartMap(
		    std::string name, std::string description, std::string filename, int fidelity)
		    : name(name), description(description), filename(filename), fidelity(fidelity)
		{
		}

		void LDraw2RobloxPartMap::addPart(const NativeRobloxPart& part)
		{
			parts.push_back(part);
		}

		std::string LDraw2RobloxPartMap::getFilename() const
		{
			return filename;
		}

		NativeRobloxPart* LDraw2RobloxPartMap::getPart()
		{
			return parts.size() > 0 ? &parts.at(0) : NULL;
		}

		LuaObjectWriter::~LuaObjectWriter() {}

		// Zeroes the command's type, color and numeric values.
		LDrawCommand::LDrawCommand(LDraw2RobloxMapRoot* owner) : output(owner)
		{
			values[0] = 0.0;
			values[1] = 0.0;
			values[2] = 0.0;
			values[3] = 0.0;
			type = 0;
			values[4] = 0.0;
			color = 0;
			values[5] = 0.0;
			values[6] = 0.0;
			values[7] = 0.0;
			values[8] = 0.0;
			values[9] = 0.0;
			values[10] = 0.0;
			values[11] = 0.0;
			(void)std::string(""); // The original constructs and discards this temporary.
		}
	}
}
