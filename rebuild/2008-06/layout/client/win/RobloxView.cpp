// RobloxView.cpp
// Main MFC game view: data model hookup, toolbar commands, clipboard and toolbox.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "ViewVerbs.h"
#include "ClipboardVerbs.h"
#include <intrin.h>
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8xml/SerializerV2.h"
#include "CRobloxView.h"
#include "CRobloxDoc.h"
#include "CWorkspace.h"
#include "InsertModelFromRobloxVerb.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "Network/Players.h"
#include "ViewG3D2008/ViewG3D2008.h"
#include "Network/Client2008.h"
#include <afxpriv.h>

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
#define DM() const_cast<RBX::DataModel*>(owner_170.get())

// Attaches the view to the document's data model and creates its verbs.
void CRobloxView::OnInitialUpdate()
{
	try
	{
		detachDataModel();        // 0045a2f0
		window.setDataModel(0);   // 0045f7b0
		owner_170.reset();        // 00456e80
		CView::OnInitialUpdate(); // 006a0cc2
		window.setDataModel(DOC()->workspace);
		owner_170 = DOC()->workspace->getDataModel(); // 0046a940, 004025b0
		RBX::DataModel::Lock lock(owner_170);         // 00411b40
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
		RBX::Notifier<RBX::ServiceProvider, RBX::ServiceAdded>::connect(owner_170.get(), this);
		RBX::Notifier<RBX::ServiceProvider, RBX::ServiceRemoving>::connect(owner_170.get(), this);
		setVerbParent(workspaceVerbs(DM()->getWorkspace()));       // 00583210
		insertModelVerb.reset(new InsertModelFromRobloxVerb(this, DM())); // 00458ec0
		helpCommand.reset(new HelpCommand(this, DM()));
		fullscreenVerb.reset(new ToggleFullscreenVerb(DM()));
		ideModeVerb.reset(new ToggleIDEModeVerb(DM()));
		lockPlayModeVerb.reset(new LockPlayModeVerb(DM()));
		bindExisting(0x8027, DM()->getWorkspace()->getVerb(std::string("CameraPanLeft")));
		bindExisting(0x8028, DM()->getWorkspace()->getVerb(std::string("CameraPanRight")));
		bindExisting(0x8029, DM()->getWorkspace()->getVerb(std::string("CameraTiltUp")));
		bindExisting(0x802a, DM()->getWorkspace()->getVerb(std::string("CameraTiltDown")));
		bindExisting(0x802b, DM()->getWorkspace()->getVerb(std::string("CameraZoomIn")));
		bindExisting(0x802c, DM()->getWorkspace()->getVerb(std::string("CameraZoomOut")));
		bindExisting(0x80a6, DM()->getWorkspace()->getVerb(std::string("CameraCenter")));
		bindExisting(0x802d, DM()->getWorkspace()->getVerb(std::string("CameraZoomExtents")));
		bindExisting(0x80d7, DM()->getWorkspace()->getVerb(std::string("CameraModelView")));
		bindName(0x802f, RBX::Name::lookup("FixedCamera"));
		bindName(0x8030, RBX::Name::lookup("AttachCamera"));
		bindName(0x80a3, RBX::Name::lookup("TrackCamera"));
		bindName(0x8032, RBX::Name::lookup("FollowCamera"));
		bindName(0x80a2, RBX::Name::lookup("WatchCamera"));
		bindName(0x8043, RBX::Name::lookup("SelectionRotate"));
		bindName(0x8044, RBX::Name::lookup("SelectionTilt"));
		window.finishAttach(); // 0045ead0
		if (RBX::ChangeHistoryService* history = DM()->find<RBX::ChangeHistoryService>())
			history->initializeBase(); // 00452a00, 0058c5e0
	}
	catch (std::exception& error)
	{
		reportViewException(error); // 0044aa70
	}
}

class CRobloxDoc;
void setActiveDocument(bool active, CRobloxDoc* document);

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
ON_COMMAND(0x8020, &CRobloxView::OnInsertFromFileAt)
ON_COMMAND(0x80d6, &CRobloxView::OnInsertFromFile)
ON_WM_CONTEXTMENU()
ON_WM_SETFOCUS()
ON_COMMAND(0x80fc, &CRobloxView::OnWindowCommand)
ON_UPDATE_COMMAND_UI(0x80fe, &CRobloxView::OnUpdateToolboxCheck)
ON_COMMAND(0x80fe, &CRobloxView::toggleToolbox)
ON_COMMAND(0x80fd, &CRobloxView::showHelp)
ON_COMMAND(0x800c, &CRobloxView::openToolboxPage)
ON_UPDATE_COMMAND_UI(0x800c, &CRobloxView::OnUpdateAlwaysEnable)
END_MESSAGE_MAP()

CRobloxView::CRobloxView() : RBX::VerbContainer(0), window(0), toolboxPane(0)
{
	popupMenu.Attach(::LoadMenu(AfxFindResourceHandle(MAKEINTRESOURCE(0x67), RT_MENU), MAKEINTRESOURCE(0x67)));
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
	return owner_170;
}

// Sets the active document and render window on view activation.
void CRobloxView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	CView::OnActivateView(bActivate, pActivateView, pDeactiveView);
	if (bActivate)
	{
		setActiveDocument(true, reinterpret_cast<CRobloxDoc*>(m_pDocument));
		window.setActive(true);
	}
	else if (pActivateView != pDeactiveView)
	{
		setActiveDocument(false, reinterpret_cast<CRobloxDoc*>(m_pDocument));
		window.setActive(false);
	}
}

BOOL CRobloxView::OnPreparePrinting(CPrintInfo* pInfo)
{
	return DoPreparePrinting(pInfo);
}

// slot 97
void CRobloxView::OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo) {}

// slot 99
void CRobloxView::OnEndPrinting(CDC* pDC, CPrintInfo* pInfo) {}

void CRobloxView::OnDraw(CDC* pDC) {}

// Posts an update when network services appear and listens for chat filter changes on Players.
// INFERRED: source shape mirrors 00459d60; the 0045a030 disassembly has the same compares, post and addListener (0x4218a0).
void CRobloxView::onEvent(const RBX::ServiceProvider*, RBX::ServiceAdded event)
{
	if (event.service->getClassName() == "NetworkClient" || event.service->getClassName() == "Players")
		::PostMessageA(m_hWnd, 0x46b, 0, 0);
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
	RBX::DataModel::Lock lock(owner_170);
	helpCommand.reset();
	insertModelVerb.reset();
	fullscreenVerb.reset();
	ideModeVerb.reset();
	lockPlayModeVerb.reset();
	RBX::Listener<RBX::ServiceProvider, RBX::ServiceAdded>* added = this;
	if (owner_170.get())
		owner_170->RBX::Notifier<RBX::ServiceProvider, RBX::ServiceAdded>::removeListener(added);
	RBX::Listener<RBX::ServiceProvider, RBX::ServiceRemoving>* removing =
	    &static_cast<RBX::Listener<RBX::ServiceProvider, RBX::ServiceRemoving>&>(*this);
	if (owner_170.get())
		owner_170->RBX::Notifier<RBX::ServiceProvider, RBX::ServiceRemoving>::removeListener(removing);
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
		window.MoveWindow(0, 0, w, h, 1);
	if (toolboxPane && toolboxPane->m_hWnd)
		toolboxPane->MoveWindow(w, 0, 0xe1, height, 1);
	if (reflector.m_hWnd)
		reflector.MoveWindow(0, h, w, 0x14, 1);
}

// Creates the child render window.
int CRobloxView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	RECT rect;
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	::GetClientRect(m_hWnd, &rect);
	return (window.Create(0, "Roblox", WS_CHILD | WS_VISIBLE, rect, this, 1, 0) != 0) - 1;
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
	insertFromFile(2); // 00459550: push 2
}

void CRobloxView::OnUpdateAlwaysEnable(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(TRUE);
}

void CRobloxView::onEvent(const RBX::Network::Players*, RBX::SuperSafeChanged)
{
	::PostMessageA(m_hWnd, 0x46b, 0, 0);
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
	return !RBX::Network::Client::clientIsPresent(model, true);
}

bool InsertModelFromRobloxVerb::isChecked() const
{
	return view->toolboxPane != 0;
}

void InsertModelFromRobloxVerb::doIt(RBX::IDataState*)
{
	view->PostMessage(WM_COMMAND, 0x80fe);
}

void ToggleFullscreenVerb::doIt(RBX::IDataState* dataState)
{
	AfxGetApp()->m_pMainWnd->PostMessageA(WM_COMMAND, 0x80f4, 0);
}

void HelpCommand::doIt(RBX::IDataState* dataState)
{
	view->PostMessageA(WM_COMMAND, 0x80fd, 0);
}

// Asks for a model file and inserts it into the workspace.
void CRobloxView::insertFromFile(int mode)
{
	CString filter;
	filter.LoadString(0xb8);
	CFileDialog dialog(TRUE, "rbxm", NULL, 6, filter, this);
	if (dialog.DoModal() == IDOK)
	{
		std::ifstream file(dialog.GetPathName(), std::ios::in | std::ios::binary, _SH_DENYNO);
		CRobloxDoc* document = reinterpret_cast<CRobloxDoc*>(m_pDocument);
		document->workspace->insert(file, false);
	}
}

// Helpers in the browser-view unit: 004060d0 builds the site address, 0040e160 appends a path,
// 0040f050 opens the popup window for it.
CString applicationBaseUrl();
class CBrowserView;
CBrowserView* showBrowserPopup(RECT, CWnd*, CString, IDispatch*);

// 00459570: help popup, centred in the client area with a 12 pixel margin.
// 0040f050 takes a trailing int (0); 004060d0 takes none.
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

// 0045a140: shows the reflector pane while a client is present and super-safe mode is off.
LRESULT CRobloxView::updateReflector(WPARAM, LPARAM)
{
	if (m_hWnd)
	{
		RBX::DataModel::Lock lock(owner_170);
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
						AfxMessageBox(error.what(), 0, 0);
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

void use()
{
	CutVerb x(0);
}

using namespace RBX;
void __cdecl collectSelection(XmlElement*, boost::shared_ptr<Instance>);

namespace RBX
{
	void recordCameraHistory(const char*, const Instance*);
}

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

#define VIEWVERBS_MAINFRAME_HEADER_COMPILES
#ifdef VIEWVERBS_MAINFRAME_HEADER_COMPILES
static CMainFrame* mainFrame()
{
	return static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd);
}
#endif

void LockPlayModeVerb::doIt(RBX::IDataState*)
{
	AfxGetApp()->m_pMainWnd->PostMessage(WM_COMMAND, 0x80ff);
}

ToggleIDEModeVerb::ToggleIDEModeVerb(RBX::VerbContainer* c)
    : RBX::Verb(c, std::string("TogglePlayMode")),
      createdAt(G3D::System::getTick())
{
}

#ifdef VIEWVERBS_MAINFRAME_HEADER_COMPILES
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
#endif

void ToggleIDEModeVerb::doIt(RBX::IDataState*)
{
	if (isEnabled())
		AfxGetApp()->m_pMainWnd->PostMessage(WM_COMMAND, 0x80f5);
}

#undef _RELEASEASSERT

// Shows or hides the web toolbox pane.
void CRobloxView::showToolbox(bool show, bool notify)
{
	bool shown = toolboxPane != 0; // INFERRED: bool local keeps the compare in dl (004596b5), no movzx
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
		::PostMessageA(m_hWnd, 0x46c, 0, 0);
	if (event.service->getClassName() == "NetworkClient" || event.service->getClassName() == "Players")
		::PostMessageA(m_hWnd, 0x46b, 0, 0);
	if (event.service->getClassName() == "Players")
	{
		RBX::Listener<RBX::Network::Players, RBX::SuperSafeChanged>* listener = this;
		RBX::Network::Players* players = static_cast<RBX::Network::Players*>(event.service.get());
		if (players)
			players->RBX::Notifier<RBX::Network::Players, RBX::SuperSafeChanged>::removeListener(listener);
	}
}

// n80/n81: CXTPDockingPaneTabbedContainer::IsTitleVisible cut; provider is libraries/xtp/Source/DockingPane/XTPDockingPaneTabbedContainer.cpp (XTP lib member)

// 0064a4d0

namespace RBX
{
	// Emits the vtable and deleting destructor; JointsService() and ~JointsService() live in DataModelInitialize.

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
