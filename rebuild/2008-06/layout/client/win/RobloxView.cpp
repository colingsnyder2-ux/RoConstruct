// RobloxView.cpp
// Main MFC game view: data model hookup, toolbar commands, clipboard and toolbox.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "RobloxResource.h"
#include "ViewVerbs.h"
#include "ClipboardVerbs.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8xml/SerializerV2.h"
#include "CRobloxView.h"
#include "CRobloxDoc.h"
#include "CWorkspace.h"
#include "InsertModelFromRobloxVerb.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "Network/Players.h"
#include "rbxview/ViewG3D.h"
#include "CameraHistory.h"
#include "ActiveDocument.h"
#include "ApplicationBaseUrl.h"
#include "v8tree/ServiceFind.h"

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
}

#include "util/MarshalWindow.h"
#include "util/EventDataBase.h"
#include <map>

namespace RBX
{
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
