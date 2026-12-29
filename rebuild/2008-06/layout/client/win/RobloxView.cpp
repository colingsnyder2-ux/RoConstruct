// RobloxView.cpp
// Main MFC game view: data model hookup, toolbar commands, clipboard and toolbox.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "RobloxResource.h"
#include "v8tree/Verb.h"

class CRobloxView;

// Verbs created by CRobloxView's initializer (0045a4a0); class names from RTTI, sizes from
// operator new. All post WM_COMMAND to a window; the main frame is AfxGetApp()->m_pMainWnd.
class HelpCommand : public RBX::Verb {           // 0x10, vtable 00819140
    CRobloxView* view;                           // +0xc
public:
    HelpCommand(CRobloxView* view, RBX::VerbContainer* c) : RBX::Verb(c, "Help"), view(view) {}
    virtual void doIt(RBX::IDataState*);         // 00459150
};

class ToggleFullscreenVerb : public RBX::Verb {  // 0xc, vtable 00819114
public:
    explicit ToggleFullscreenVerb(RBX::VerbContainer* c) : RBX::Verb(c, "ToggleFullScreen") {}
    virtual bool isChecked() const;              // 00459100
    virtual void doIt(RBX::IDataState*);         // 00459120
};

class LockPlayModeVerb : public RBX::Verb {      // 0xc, vtable 008190ec
public:
    explicit LockPlayModeVerb(RBX::VerbContainer* c) : RBX::Verb(c, "LockPlayMode") {}
    virtual void doIt(RBX::IDataState*);         // 004590d0
};

class ToggleIDEModeVerb : public RBX::Verb {     // 0x18, vtable 008190c4; verb name "TogglePlayMode"
    double createdAt;                            // +0x10, G3D::System::getLocalTime at construction
public:
    explicit ToggleIDEModeVerb(RBX::VerbContainer*);  // 00458fd0
    virtual bool isEnabled() const;              // 00459040
    virtual bool isChecked() const;              // 00459080
    virtual void doIt(RBX::IDataState*);         // 004590a0
};
#include "ClipboardVerbs.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8xml/SerializerV2.h"
#include "CRobloxView.h"
#include "CRobloxDoc.h"
#include "CWorkspace.h"

namespace RBX { class DataModel; }

// RTTI InsertModelFromRobloxVerb (vtable 00819090); its verb name is "ToggleToolbox".
// Constructor 00458ec0, size 0x20. Verb base ends at 0xc; the double after the data model
// pointer is aligned to 8, which explains +0x14.
class InsertModelFromRobloxVerb : public RBX::Verb {
    CRobloxView* view;      // +0x0c
    RBX::DataModel* model;  // +0x10
    double createdAt;       // +0x18, G3D::System::getLocalTime at construction
public:
    InsertModelFromRobloxVerb(CRobloxView*, RBX::DataModel*);
    virtual bool isEnabled() const;           // 00458f50 (slot 2)
    virtual bool isChecked() const;           // 00458f90 (slot 3)
    virtual void doIt(RBX::IDataState*);      // 00458fb0 (slot 4)
};
#include "v8datamodel/ChangeHistoryService.h"
#include "Network/Players.h"
#include "rbxview/ViewG3D.h"
#include "CameraHistory.h"
#include "ActiveDocument.h"
#include "ApplicationBaseUrl.h"
#include "v8tree/ServiceFind.h"

#include "util/MarshalWindow.h"
#include "util/EventDataBase.h"
#include <map>
#include <afxwin.h>

// Non-polymorphic name retained from existing recovery; observed extent is 0x14.
class CFileVersionInfo {
    WORD m_wLang;
    WORD m_wCodePage;
    LPBYTE m_lpVersionData;
    LPVOID m_lpTranslation;
    UINT m_nTranslations;
    VS_FIXEDFILEINFO* m_pFixedInfo;
public:
    CFileVersionInfo();
    ~CFileVersionInfo() { Reset(); }
    void Reset();
    BOOL Create(const CString&);
    CString GetVersionInfo(const CString&);
    CString GetFileVersion();
};
#include "VersionInfo.h"
#include "RBXImage.h"
inline const RBX::Name& RBX::Verb::getName() const
{
	return name;
}

void reportViewException(const std::exception&);

inline void CRobloxView::bindName(UINT id, const RBX::Name& source)
{
	const RBX::Name* name = &source;
	commandNames[id] = name;
}

// Binds a menu command to a verb, or to none.
inline void CRobloxView::bindExisting(UINT id, RBX::Verb* verb)
{
	if (verb)
		bindName(id, verb->getName());
	else
		bindName(id, RBX::Name::getNullName());
}

inline RBX::VerbContainer* workspaceVerbs(RBX::Workspace* workspace)
{
	return static_cast<RBX::VerbContainer*>(workspace);
}

// The original re-reads both on every use; caching them in locals changes the code.
#define DOC() RobloxDocument()
#define DM() const_cast<RBX::DataModel*>(dataModel.get())

// Attaches the view to the document's data model and creates its verbs.
void CRobloxView::OnInitialUpdate()
{
	try
	{
		detachDataModel();
		window.setDataModel(0);
		dataModel.reset();
		CView::OnInitialUpdate();
		window.setDataModel(DOC()->workspace);
		dataModel = DOC()->workspace->getDataModel();
		RBX::DataModel::Lock lock(dataModel);
		if (toolboxPane)
		{
			IDispatch** site = &toolboxPane->external.p;
			IWorkspace* workspace = DOC()->workspace;
			if (*site != workspace)
			{
				if (workspace)
					workspace->AddRef();
				if (*site)
					(*site)->Release();
				*site = workspace;
			}
		}
		RBX::Notifier<RBX::ServiceProvider, RBX::ServiceAdded>::connect(dataModel.get(), this);
		RBX::Notifier<RBX::ServiceProvider, RBX::ServiceRemoving>::connect(dataModel.get(), this);
		setVerbParent(workspaceVerbs(DM()->getWorkspace()));
		insertModelVerb.reset(new InsertModelFromRobloxVerb(this, DM()));
		helpCommand.reset(new HelpCommand(this, DM()));
		fullscreenVerb.reset(new ToggleFullscreenVerb(DM()));
		ideModeVerb.reset(new ToggleIDEModeVerb(DM()));
		lockPlayModeVerb.reset(new LockPlayModeVerb(DM()));
		bindExisting(ID_CAMERA_PANLEFT, DM()->getWorkspace()->getVerb(std::string("CameraPanLeft")));
		bindExisting(ID_CAMERA_PANRIGHT, DM()->getWorkspace()->getVerb(std::string("CameraPanRight")));
		bindExisting(ID_CAMERA_TILTUP, DM()->getWorkspace()->getVerb(std::string("CameraTiltUp")));
		bindExisting(ID_CAMERA_TILTDOWN, DM()->getWorkspace()->getVerb(std::string("CameraTiltDown")));
		bindExisting(ID_CAMERA_ZOOMIN, DM()->getWorkspace()->getVerb(std::string("CameraZoomIn")));
		bindExisting(ID_CAMERA_ZOOMOUT, DM()->getWorkspace()->getVerb(std::string("CameraZoomOut")));
		bindExisting(ID_CAMERA_CENTER, DM()->getWorkspace()->getVerb(std::string("CameraCenter")));
		bindExisting(ID_CAMERA_ZOOMEXTENTS, DM()->getWorkspace()->getVerb(std::string("CameraZoomExtents")));
		bindExisting(ID_TOOLS_IMAGESERVERMODELVIEW, DM()->getWorkspace()->getVerb(std::string("CameraModelView")));
		bindName(ID_CAMERA_FIXED, RBX::Name::lookup("FixedCamera"));
		bindName(ID_CAMERA_ATTACHED, RBX::Name::lookup("AttachCamera"));
		bindName(ID_CAMERA_TRACKING, RBX::Name::lookup("TrackCamera"));
		bindName(ID_CAMERA_FOLLOWING, RBX::Name::lookup("FollowCamera"));
		bindName(ID_CAMERA_WATCHING, RBX::Name::lookup("WatchCamera"));
		bindName(ID_FORMAT_ROTATE, RBX::Name::lookup("SelectionRotate"));
		bindName(ID_FORMAT_TILT, RBX::Name::lookup("SelectionTilt"));
		window.finishAttach();
		if (RBX::ChangeHistoryService* history = DM()->find<RBX::ChangeHistoryService>())
			history->initializeBase();
	}
	catch (std::exception& error)
	{
		reportViewException(error);
	}
}

IMPLEMENT_DYNCREATE(CRobloxView, CView)

BEGIN_MESSAGE_MAP(CRobloxView, CView)
ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
ON_WM_SIZE()
ON_WM_CREATE()
ON_WM_ERASEBKGND()
ON_WM_DESTROY()
ON_MESSAGE(WM_USER + 107, &CRobloxView::updateReflector)
ON_MESSAGE(WM_USER + 108, &CRobloxView::closeToolbox)
ON_COMMAND(ID_INSERT_MODEL, &CRobloxView::OnInsertFromFileAt)
ON_COMMAND(ID_TOOLS_INSERTMODELRAW, &CRobloxView::OnInsertFromFile)
ON_WM_CONTEXTMENU()
ON_WM_SETFOCUS()
ON_COMMAND(ID_WINDOWCOMMAND, &CRobloxView::OnWindowCommand)
ON_UPDATE_COMMAND_UI(ID_VIEW_TOOLBOX, &CRobloxView::OnUpdateToolboxCheck)
ON_COMMAND(ID_VIEW_TOOLBOX, &CRobloxView::toggleToolbox)
ON_COMMAND(ID_HELP_SHOWHELP, &CRobloxView::showHelp)
ON_COMMAND(ID_INSERT_TOOL, &CRobloxView::openToolboxPage)
ON_UPDATE_COMMAND_UI(ID_INSERT_TOOL, &CRobloxView::OnUpdateAlwaysEnable)
END_MESSAGE_MAP()

CRobloxView::CRobloxView() : RBX::VerbContainer(0), window(0), toolboxPane(0)
{
	popupMenu.Attach(::LoadMenu(AfxFindResourceHandle(MAKEINTRESOURCE(IDR_SELECTIONMENU), RT_MENU), MAKEINTRESOURCE(IDR_SELECTIONMENU)));
}

CRobloxView::~CRobloxView() {}

// Tracks frame activation in the render window.
void CRobloxView::OnActivateFrame(UINT state, CFrameWnd* frame)
{
	if (state)
		window.setActive(true);
	else
		window.setActive(false);
	CView::OnActivateFrame(state, frame);
}

void CRobloxView::OnUpdateToolboxCheck(CCmdUI* ui)
{
	ui->SetCheck(toolboxPane != 0);
}

boost::shared_ptr<const RBX::DataModel> CRobloxView::getDataModel() const
{
	return dataModel;
}

// Sets the active document and render window on view activation.
void CRobloxView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	CView::OnActivateView(bActivate, pActivateView, pDeactiveView);
	if (bActivate)
	{
		setActiveDocument(true, static_cast<CRobloxDoc*>(m_pDocument));
		window.setActive(true);
	}
	else if (pActivateView != pDeactiveView)
	{
		setActiveDocument(false, static_cast<CRobloxDoc*>(m_pDocument));
		window.setActive(false);
	}
}

BOOL CRobloxView::OnPreparePrinting(CPrintInfo* pInfo)
{
	return DoPreparePrinting(pInfo);
}

void CRobloxView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo) {}

void CRobloxView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo) {}

void CRobloxView::OnDraw(CDC* pDC) {}

// Posts an update when network services appear and listens for chat filter changes on Players.
void CRobloxView::onEvent(const RBX::ServiceProvider*, RBX::ServiceAdded event)
{
	if (event.service->getClassName() == "NetworkClient" || event.service->getClassName() == "Players")
		::PostMessageA(m_hWnd, WM_USER + 0x6b, 0, 0);
	if (event.service->getClassName() == "Players")
	{
		RBX::Listener<RBX::Network::Players, RBX::SuperSafeChanged>* listener = this;
		RBX::Network::Players* players = static_cast<RBX::Network::Players*>(event.service.get());
		if (players)
			players->RBX::Notifier<RBX::Network::Players, RBX::SuperSafeChanged>::addListener(listener);
	}
}

// Removes verbs and listeners and releases the data model.
void CRobloxView::detachDataModel()
{
	RBX::DataModel::Lock lock(dataModel);
	helpCommand.reset();
	insertModelVerb.reset();
	fullscreenVerb.reset();
	ideModeVerb.reset();
	lockPlayModeVerb.reset();
	RBX::Listener<RBX::ServiceProvider, RBX::ServiceAdded>* added = this;
	if (dataModel.get())
		dataModel->RBX::Notifier<RBX::ServiceProvider, RBX::ServiceAdded>::removeListener(added);
	RBX::Listener<RBX::ServiceProvider, RBX::ServiceRemoving>* removing =
	    &static_cast<RBX::Listener<RBX::ServiceProvider, RBX::ServiceRemoving>&>(*this);
	if (dataModel.get())
		dataModel->RBX::Notifier<RBX::ServiceProvider, RBX::ServiceRemoving>::removeListener(removing);
	RBX::Network::Players* players = RBX::ServiceProvider::find<RBX::Network::Players>(getDataModel().get());
	if (players)
		players->RBX::Notifier<RBX::Network::Players, RBX::SuperSafeChanged>::removeListener(
		    static_cast<RBX::Listener<RBX::Network::Players, RBX::SuperSafeChanged>*>(this));
}

void CRobloxView::toggleToolbox()
{
	showToolbox(toolboxPane == 0, true);
}

void CRobloxView::openToolboxPage()
{
	showToolbox(true, true);
	toolboxPane->showPage(9);
}

// Destroys the toolbox pane and re-lays out.
LRESULT CRobloxView::closeToolbox(WPARAM, LPARAM)
{
	if (toolboxPane)
	{
		toolboxPane->DestroyWindow();
		toolboxPane = 0;
		layout();
	}
	return 0;
}

// Activates this view and gives the render window focus.
void CRobloxView::OnSetFocus(CWnd* pOldWnd)
{
	CView::OnSetFocus(pOldWnd);
	GetParentFrame()->SetActiveView(this, 0);
	window.SetFocus();
}

// Sizes the render window, toolbox and bottom bar.
void CRobloxView::layout()
{
	RECT rect;
	GetClientRect(&rect);
	int height = rect.bottom - rect.top;
	int width = rect.right - rect.left;
	int viewHeight = height;

	if (toolboxPane && toolboxPane->m_hWnd)
		width -= 0xe1;
	if (reflector.m_hWnd)
		viewHeight = height - 0x14;

	int h = std::max(viewHeight, 0);
	int w = std::max(width, 0);

	if (window.m_hWnd)
		window.MoveWindow(0, 0, w, h, TRUE);
	if (toolboxPane && toolboxPane->m_hWnd)
		toolboxPane->MoveWindow(w, 0, 0xe1, height, TRUE);
	if (reflector.m_hWnd)
		reflector.MoveWindow(0, h, w, 0x14, TRUE);
}

// Creates the child render window.
int CRobloxView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	RECT rect;
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	::GetClientRect(m_hWnd, &rect);
	return window.Create(0, "Roblox", WS_CHILD | WS_VISIBLE, rect, this, 1, 0) ? 0 : -1;
}

void CRobloxView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);
	layout();
}

void CRobloxView::OnDestroy()
{
	detachDataModel();
	CView::OnDestroy();
}

BOOL CRobloxView::OnEraseBkgnd(CDC*)
{
	return TRUE;
}

void CRobloxView::OnContextMenu(CWnd*, CPoint) {}

void CRobloxView::OnWindowCommand()
{
	window.windowCommand();
}

void CRobloxView::OnInsertFromFile()
{
	insertFromFile(0);
}

void CRobloxView::OnInsertFromFileAt()
{
	insertFromFile(2);
}

void CRobloxView::OnUpdateAlwaysEnable(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(TRUE);
}

void CRobloxView::onEvent(const RBX::Network::Players*, RBX::SuperSafeChanged)
{
	::PostMessageA(m_hWnd, WM_USER + 0x6b, 0, 0);
}

InsertModelFromRobloxVerb::InsertModelFromRobloxVerb(CRobloxView* view, RBX::DataModel* model)
    : RBX::Verb(model, "ToggleToolbox"),
      view(view),
      model(model),
      createdAt(G3D::System::getTick())
{
}

// Enabled ten seconds after creation when not connected as a client.
bool InsertModelFromRobloxVerb::isEnabled() const
{
	double now = G3D::System::getTick();
	if (createdAt + 10.0 > now)
		return false;
	return !RBX::Network::Players::clientIsPresent(model, true);
}

bool InsertModelFromRobloxVerb::isChecked() const
{
	return view->toolboxPane != 0;
}

void InsertModelFromRobloxVerb::doIt(RBX::IDataState*)
{
	view->PostMessage(WM_COMMAND, ID_VIEW_TOOLBOX);
}

void ToggleFullscreenVerb::doIt(RBX::IDataState* dataState)
{
	AfxGetApp()->m_pMainWnd->PostMessageA(WM_COMMAND, ID_VIEW_FULLSCREEN, 0);
}

void HelpCommand::doIt(RBX::IDataState* dataState)
{
	view->PostMessageA(WM_COMMAND, ID_HELP_SHOWHELP, 0);
}

// Asks for a model file and inserts it into the workspace.
void CRobloxView::insertFromFile(int mode)
{
	CString filter;
	filter.LoadString(IDS_MODELFILTER);
	CFileDialog dialog(TRUE, "rbxm", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, filter, this);
	if (dialog.DoModal() == IDOK)
	{
		std::ifstream file(dialog.GetPathName(), std::ios::in | std::ios::binary, _SH_DENYNO);
		CRobloxDoc* document = static_cast<CRobloxDoc*>(m_pDocument);
		document->workspace->insert(file, false);
	}
}

class CBrowserView;
CBrowserView* showBrowserPopup(RECT, CWnd*, CString, IDispatch*);

// Opens the help page in a popup over the top left of the render window.
void CRobloxView::showHelp()
{
	RECT client;
	::GetClientRect(window.m_hWnd, &client);
	::InflateRect(&client, -12, -12);
	client.right = (client.right - client.left) / 2;
	int height = client.bottom - client.top;
	client.bottom = std::min(480, height) - client.top;
	showBrowserPopup(client, &window, applicationBaseUrl() + "/Game/Help.aspx", NULL);
}

// Shows the reflector pane while a client is present and super-safe mode is off.
LRESULT CRobloxView::updateReflector(WPARAM, LPARAM)
{
	if (m_hWnd)
	{
		RBX::DataModel::Lock lock(dataModel);
		bool show = false;
		RBX::Network::Players* players = RBX::ServiceProvider::find<RBX::Network::Players>(getDataModel().get());
		if (players)
		{
			if (RBX::Network::Players::clientIsPresent(getDataModel().get(), true) && !players->superSafeOn())
				show = true;
		}
		bool shown = reflector.m_hWnd != 0;
		if (show != shown)
		{
			if (show)
				reflector.initialize(this, const_cast<RBX::DataModel*>(getDataModel().get()));
			else
				reflector.DestroyWindow();
			layout();
		}
	}
	return 0;
}

bool ToggleFullscreenVerb::isChecked() const
{
	return static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd)->fullscreenMode;
}

// Runs the verb bound to a menu command under the data model lock.
template<>
BOOL VerbBinder<CRobloxView, CView>::OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info)
{
	if (code == 0 || code == -1)
	{
		std::map<UINT, const RBX::Name*>::iterator it = commandNames.find(id);
		if (it != commandNames.end() && it->second)
		{
			CRobloxView* view = static_cast<CRobloxView*>(this);
			const boost::shared_ptr<const RBX::DataModel> model = view->getDataModel();
			RBX::DataModel::Lock lock(model);
			const RBX::Name* name = it->second;
			RBX::VerbContainer* verbs = static_cast<RBX::VerbContainer*>(view);
			RBX::Verb* verb = verbs ? verbs->getVerb(*name) : 0;
			if (verb)
			{
				if (code == 0)
				{
					try
					{
						verb->doIt(model ? const_cast<RBX::DataModel*>(model.get()) : 0);
					}
					catch (std::exception& error)
					{
						AfxMessageBox(error.what(), MB_OK, 0);
					}
				}
				else
				{
					CCmdUI* ui = static_cast<CCmdUI*>(extra);
					ui->Enable(verb->isEnabled() ? TRUE : FALSE);
					ui->SetCheck(verb->isChecked() ? 1 : 0);
				}
			}
			return TRUE;
		}
	}
	return CView::OnCmdMsg(id, code, extra, info);
}

using namespace RBX;

static CMainFrame* mainFrame()
{
	return static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd);
}

void LockPlayModeVerb::doIt(RBX::IDataState*)
{
	AfxGetApp()->m_pMainWnd->PostMessage(WM_COMMAND, ID_VIEW_LOCKPLAYMODE);
}

ToggleIDEModeVerb::ToggleIDEModeVerb(RBX::VerbContainer* c)
    : RBX::Verb(c, std::string("TogglePlayMode")),
      createdAt(G3D::System::getTick())
{
}

// Enabled after a short delay unless the layout is locked.
bool ToggleIDEModeVerb::isEnabled() const
{
	double now = G3D::System::getTick();
	if (createdAt + 10.0 > now)
		return false;
	return !mainFrame()->gameLayoutLocked;
}

bool ToggleIDEModeVerb::isChecked() const
{
	return !mainFrame()->gameLayout;
}

void ToggleIDEModeVerb::doIt(RBX::IDataState*)
{
	if (isEnabled())
		AfxGetApp()->m_pMainWnd->PostMessage(WM_COMMAND, ID_VIEW_GAMELAYOUT);
}

// Shows or hides the web toolbox pane.
void CRobloxView::showToolbox(bool show, bool notify)
{
	bool shown = toolboxPane != 0;
	if (show == shown)
		return;
	if (show)
	{
		toolboxPane = static_cast<CWebToolbox*>(CWebToolbox::GetThisClass()->CreateObject());
		toolboxPane->external = RobloxDocument()->workspace;
		toolboxPane->owner = &window;
		CRect rect(0, 0, 0, 0);
		if (!toolboxPane->Create(0, 0, WS_CHILD | WS_VISIBLE, rect, this, 0x413, 0))
		{
			toolboxPane = 0;
			return;
		}
		if (notify)
			::SendMessageA(toolboxPane->m_hWnd, WM_INITIALUPDATE, 0, 0);
	}
	else
	{
		toolboxPane->DestroyWindow();
		toolboxPane = 0;
	}
	layout();
}

// Posts UI updates when network or player services are removed.
void CRobloxView::onEvent(const RBX::ServiceProvider*, RBX::ServiceRemoving event)
{
	if (event.service->getClassName() == "NetworkClient")
		::PostMessageA(m_hWnd, WM_USER + 0x6c, 0, 0);
	if (event.service->getClassName() == "NetworkClient" || event.service->getClassName() == "Players")
		::PostMessageA(m_hWnd, WM_USER + 0x6b, 0, 0);
	if (event.service->getClassName() == "Players")
	{
		RBX::Listener<RBX::Network::Players, RBX::SuperSafeChanged>* listener = this;
		RBX::Network::Players* players = static_cast<RBX::Network::Players*>(event.service.get());
		if (players)
			players->RBX::Notifier<RBX::Network::Players, RBX::SuperSafeChanged>::removeListener(listener);
	}
}

namespace RBX
{
	namespace Reflection
	{
		template void MemberDescriptorContainer<PropertyDescriptor>::mergeMembers(
		    const MemberDescriptorContainer<PropertyDescriptor>*);
		template void MemberDescriptorContainer<SignalDescriptor>::mergeMembers(
		    const MemberDescriptorContainer<SignalDescriptor>*);
		template void MemberDescriptorContainer<FunctionDescriptor>::mergeMembers(
		    const MemberDescriptorContainer<FunctionDescriptor>*);
	}

	CMarshalWindow::CMarshalWindow(DWORD thread) : references(0)
	{
		threadId = thread;
		Create(NULL, NULL, NULL, WS_POPUP);
	}

	void CMarshalWindow::post(EventDataBase* event)
	{
		PostMessage(WM_USER + 101, 0, reinterpret_cast<LPARAM>(event));
	}

	CMarshalWindow::~CMarshalWindow() {}

	void CMarshalWindow::OnFinalMessage(HWND)
	{
		delete this;
	}

	// Executes and frees a posted event.
	LRESULT CMarshalWindow::OnMarshalEvent(UINT, WPARAM, LPARAM value, BOOL&)
	{
		EventDataBase* event = reinterpret_cast<EventDataBase*>(value);
		event->execute();
		delete event;
		return 0;
	}

	// Frees any events still queued when the window is destroyed.
	LRESULT CMarshalWindow::OnDestroy(UINT, WPARAM, LPARAM, BOOL& handled)
	{
		ATL::CCritSecLock lock(criticalSection);
		MSG message;
		for (HWND window = m_hWnd; ::PeekMessage(&message, window, WM_USER + 101, WM_USER + 101, PM_REMOVE);
		    window = m_hWnd)
		{
			delete reinterpret_cast<EventDataBase*>(message.lParam);
		}
		handled = FALSE;
		lock.Unlock();
		return 0;
	}

// util/MarshaledListener.h has a stray '}', so the two declarations are repeated here.

	extern std::map<DWORD, CMarshalWindow*> marshalWindows;
	extern ATL::CCriticalSection marshalRegistryLock;

	// Returns this thread's shared marshalling window, creating it on first use.
	CMarshalWindow* __cdecl acquireMarshalWindow()
	{
		ATL::CCritSecLock lock(marshalRegistryLock);
		DWORD thread = GetCurrentThreadId();
		std::map<DWORD, CMarshalWindow*>::iterator it = marshalWindows.find(thread);
		if (it != marshalWindows.end())
		{
			++it->second->references;
			CMarshalWindow* result = it->second;
			lock.Unlock();
			return result;
		}
		CMarshalWindow* result = new CMarshalWindow(thread);
		marshalWindows[thread] = result;
		++result->references;
		lock.Unlock();
		return result;
	}

	// Drops a reference and destroys the marshalling window when none remain.
	void __cdecl releaseMarshalWindow(CMarshalWindow* window)
	{
		ATL::CCritSecLock lock(marshalRegistryLock);
		if (--window->references == 0)
		{
			marshalWindows.erase(window->threadId);
			window->DestroyWindow();
		}
	}

#pragma float_control(precise, on, push)

	std::map<DWORD, CMarshalWindow*> marshalWindows;
	ATL::CCriticalSection marshalRegistryLock;
}

#pragma float_control(pop)

// Frees the loaded version data.
void CFileVersionInfo::Reset()
{
	m_pFixedInfo = NULL;
	if (m_lpVersionData)
	{
		delete[] m_lpVersionData;
		m_lpVersionData = NULL;
	}
	m_wLang = 0;
	m_wCodePage = 1252;
	m_lpTranslation = NULL;
	m_nTranslations = 0;
}

// Loads the version resource of a file and picks its language.
BOOL CFileVersionInfo::Create(const CString& strFileName)
{
	Reset();
	CString strPath(strFileName);
	BOOL bRet = FALSE;
	DWORD dwHandle = 0;
	DWORD dwSize = GetFileVersionInfoSize(strPath.GetBuffer(), &dwHandle);
	if (dwSize)
	{
		m_lpVersionData = new BYTE[dwSize];
		if (GetFileVersionInfo(strPath.GetBuffer(), dwHandle, dwSize, m_lpVersionData))
		{
			UINT uLen = 0;
			if (VerQueryValue(m_lpVersionData, "\\", (LPVOID*)&m_pFixedInfo, &uLen))
			{
				if (VerQueryValue(m_lpVersionData, "\\VarFileInfo\\Translation", &m_lpTranslation, &uLen) && uLen >= 4)
				{
					m_nTranslations = uLen / 4;
					m_wLang = ((WORD*)m_lpTranslation)[0];
					m_wCodePage = ((WORD*)m_lpTranslation)[1];
				}
				bRet = TRUE;
			}
		}
	}
	if (!bRet && m_lpVersionData)
	{
		delete[] m_lpVersionData;
		m_lpVersionData = NULL;
	}
	return bRet;
}

// Returns one named version string.
CString CFileVersionInfo::GetVersionInfo(const CString& name)
{
	CString result;
	CString path;
	path.Format("\\StringFileInfo\\%04x%04x\\%s", m_wLang, m_wCodePage, *(const char* const*)&name);
	LPVOID value = NULL;
	UINT length = 0;
	if (VerQueryValue(m_lpVersionData, path.GetBuffer(), &value, &length))
		result = static_cast<LPCTSTR>(value);
	return result;
}

CString CFileVersionInfo::GetFileVersion()
{
	CString name("FileVersion");
	return GetVersionInfo(name);
}

CVersionInfo::CVersionInfo() : m_wLangID(0), m_pVerData(NULL)
{
	Unload();
}

// Frees the loaded version data.
void CVersionInfo::Unload()
{
	m_pffi = NULL;
	if (m_pVerData)
	{
		delete[] m_pVerData;
		m_pVerData = NULL;
	}
	m_wLangID = 0;
	m_wCharset = 1252;
	m_pTranslations = NULL;
	m_nTranslations = 0;
}

CVersionInfo::~CVersionInfo()
{
	Unload();
}

// Loads version info for a loaded module.
int CVersionInfo::Load(HINSTANCE module)
{
	char name[500];
	GetModuleFileName(module, name, sizeof(name));
	CString file(name);
	return Load(file);
}

// Loads version info for a file path.
int CVersionInfo::Load(const CString& fileName)
{
	m_pffi = NULL;
	if (m_pVerData)
	{
		delete[] m_pVerData;
		m_pVerData = NULL;
	}
	m_wLangID = 0;
	m_wCharset = 1252;
	m_pTranslations = NULL;
	m_nTranslations = 0;
	CString file(fileName);
	int result = 0;
	DWORD handle = 0;
	DWORD size = GetFileVersionInfoSize(file.GetBuffer(), &handle);
	if (size)
	{
		m_pVerData = new BYTE[size];
		if (GetFileVersionInfo(file.GetBuffer(), handle, size, m_pVerData))
		{
			UINT length = 0;
			if (VerQueryValue(m_pVerData, "\\", (LPVOID*)&m_pffi, &length))
			{
				if (VerQueryValue(m_pVerData, "\\VarFileInfo\\Translation", (LPVOID*)&m_pTranslations, &length) &&
				    length >= 4)
				{
					m_nTranslations = length / 4;
					m_wLangID = m_pTranslations[0].m_wLangID;
					m_wCharset = m_pTranslations[0].m_wCodePage;
				}
				result = 1;
			}
		}
	}
	if (!result && m_pVerData)
	{
		delete[] m_pVerData;
		m_pVerData = NULL;
	}
	return result;
}

// Returns one version string by key.
CString CVersionInfo::GetValue(const CString& key)
{
	CString result;
	CString query;
	query.Format("\\StringFileInfo\\%04x%04x\\%s", m_wLangID, m_wCharset, key);
	LPCTSTR value = NULL;
	UINT length = 0;
	if (VerQueryValue(m_pVerData, query.GetBuffer(), (LPVOID*)&value, &length))
		result = value;
	return result;
}

CString CVersionInfo::GetFileVersionAsString()
{
	CString key("FileVersion");
	return GetValue(key);
}

// Initialises an empty image.
RBXImage::RBXImage() throw()
{
	m_hBitmap = NULL;
	m_pBits = NULL;
	m_nWidth = 0;
	m_nHeight = 0;
	m_nPitch = 0;
	m_nBPP = 0;
	m_bIsDIBSection = false;
	m_bHasAlphaChannel = false;
	m_iTransparentColor = -1;
	m_hDC = NULL;
	m_nDCRefCount = 0;
	m_hOldBitmap = NULL;
}

RBXImage::~RBXImage() throw()
{
	Destroy();
}

void* RBXImage::GetPixelAddress(int x, int y) throw()
{
	return (void*)(((m_nBPP * x) / 8) + (m_nPitch * y) + (int)m_pBits);
}

RBXImage::operator HBITMAP() const throw()
{
	return m_hBitmap;
}

int RBXImage::GetWidth() const throw()
{
	return m_nWidth;
}

BOOL RBXImage::Create(int nWidth, int nHeight, int nBPP, DWORD dwFlags) throw()
{
	return CreateEx(nWidth, nHeight, nBPP, BI_RGB, NULL, dwFlags);
}

// Creates a DIB section of a given size, depth and compression.
BOOL RBXImage::CreateEx(
    int nWidth, int nHeight, int nBPP, DWORD eCompression, const DWORD* pdwBitfields, DWORD dwFlags) throw()
{
	USES_ATL_SAFE_ALLOCA;
	LPBITMAPINFO pbmi;
	HBITMAP hBitmap;

	pbmi = (LPBITMAPINFO)_ATL_SAFE_ALLOCA(
	    sizeof(BITMAPINFOHEADER) + sizeof(RGBQUAD) * 256, _ATL_SAFE_ALLOCA_DEF_THRESHOLD);
	if (pbmi == NULL)
		return FALSE;

	memset(&pbmi->bmiHeader, 0, sizeof(pbmi->bmiHeader));
	pbmi->bmiHeader.biSize = sizeof(pbmi->bmiHeader);
	pbmi->bmiHeader.biWidth = nWidth;
	pbmi->bmiHeader.biHeight = nHeight;
	pbmi->bmiHeader.biPlanes = 1;
	pbmi->bmiHeader.biBitCount = USHORT(nBPP);
	pbmi->bmiHeader.biCompression = eCompression;
	if (nBPP <= 8)
	{
		memset(pbmi->bmiColors, 0, 256 * sizeof(RGBQUAD));
	}
	else
	{
		if (eCompression == BI_BITFIELDS)
		{
			memcpy(pbmi->bmiColors, pdwBitfields, 3 * sizeof(DWORD));
		}
	}

	hBitmap = ::CreateDIBSection(NULL, pbmi, DIB_RGB_COLORS, &m_pBits, NULL, 0);
	if (hBitmap == NULL)
	{
		return FALSE;
	}

	Attach(hBitmap, (nHeight < 0) ? DIBOR_TOPDOWN : DIBOR_BOTTOMUP);

	if (dwFlags & createAlphaChannel)
	{
		m_bHasAlphaChannel = true;
	}

	return TRUE;
}

// Reads size, depth and pixel layout from the attached bitmap.
void RBXImage::UpdateBitmapInfo(DIBOrientation eOrientation)
{
	DIBSECTION dibsection;
	int nBytes;

	nBytes = ::GetObject(m_hBitmap, sizeof(DIBSECTION), &dibsection);
	if (nBytes == sizeof(DIBSECTION))
	{
		m_bIsDIBSection = true;
		m_nWidth = dibsection.dsBmih.biWidth;
		m_nHeight = abs(dibsection.dsBmih.biHeight);
		m_nBPP = dibsection.dsBmih.biBitCount;
		m_nPitch = ComputePitch(m_nWidth, m_nBPP);
		m_pBits = dibsection.dsBm.bmBits;
		if (eOrientation == DIBOR_DEFAULT)
		{
			eOrientation = (dibsection.dsBmih.biHeight > 0) ? DIBOR_BOTTOMUP : DIBOR_TOPDOWN;
		}
		if (eOrientation == DIBOR_BOTTOMUP)
		{
			m_pBits = LPBYTE(m_pBits) + ((m_nHeight - 1) * m_nPitch);
			m_nPitch = -m_nPitch;
		}
	}
	else
	{
		// Non-DIBSection
		m_bIsDIBSection = false;
		m_nWidth = dibsection.dsBm.bmWidth;
		m_nHeight = dibsection.dsBm.bmHeight;
		m_nBPP = dibsection.dsBm.bmBitsPixel;
		m_nPitch = 0;
		m_pBits = 0;
	}
	m_iTransparentColor = -1;
	m_bHasAlphaChannel = false;
}
