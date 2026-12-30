// SelectionTreeCtrl.cpp
// CRobloxTreeCtrl, CSelectionTreeCtrl Explorer tree, and CInstanceExplorer.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "CApp.h"
#include "LogReports.h"
#include "CRobloxApp.h"
#include "security/SecurityContext.h"
#include "Network/API.h"
#include "CRobloxDHtmlDialog.h"
#include "CScriptEditor.h"
#include "v8datamodel/DebugSettings.h"
#include "CMainFrame.h"
#include "CRenderSettings.h"
#include "VersionInfo.h" // PJ Naughter CVersionInfo
#include "AuthoringSettings.h"
#include "Network/CrashReporter.h"
#include "v8datamodel/GameSettings.h"
#include "util/Http.h"
#include "EventHandler.h"
#include "DHTMLWindow.h"
#include "CBrowserView.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/BodyColors.h"
#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/Explosion.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Message.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/Seat.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Feature.h"
#include "util/Sound.h"
#include <exdispid.h>
#include "CRobloxControlColorSelector.h"
#include "CChildFrame.h"
#include "CRobloxView.h"
#include "CRobloxReportView.h"
#include "CObjectBrowser.h"
#include "v8datamodel/DataModel.h"
#include "reflection/Metadata.h"
#include "CSelectionTreeCtrl.h"
#include "v8datamodel/Workspace.h"
#include "util/scopedassign.h"
#include "v8tree/ServiceFind.h"
#include "v8tree/InstanceAncestry.h"
#include "CInstanceExplorer.h"


using RBX::ScopedAssign;

// Returns the class's sort order in the explorer.
int explorerOrder(RBX::Instance* instance)
{
	boost::shared_ptr<RBX::Metadata::Reflection> reflection = RBX::Metadata::Reflection::singleton();
	RBX::Reflection::Metadata::Class* metadata = reflection->lookup(instance->getDescriptor(), true);
	return metadata ? metadata->explorerOrder() : 0;
}

// Returns the class's icon index.
int classImage(const RBX::Reflection::ClassDescriptor* descriptor)
{
	boost::shared_ptr<RBX::Metadata::Reflection> reflection = RBX::Metadata::Reflection::singleton();
	RBX::Reflection::Metadata::Class* metadata = reflection->lookup(*descriptor, true);
	return metadata ? metadata->getImageIndex() : 0;
}

IMPLEMENT_DYNAMIC(CRobloxTreeCtrl, CXTTreeCtrl)

BEGIN_MESSAGE_MAP(CRobloxTreeCtrl, CXTTreeCtrl)
ON_NOTIFY_REFLECT(TVN_GETDISPINFO, &CRobloxTreeCtrl::OnGetDispInfo)
ON_NOTIFY_REFLECT(TVN_ITEMEXPANDING, &CRobloxTreeCtrl::OnItemExpanding)
ON_NOTIFY_REFLECT(TVN_ITEMEXPANDED, &CRobloxTreeCtrl::OnItemExpanded)
ON_NOTIFY_REFLECT(TVN_DELETEITEM, &CRobloxTreeCtrl::OnDeleteItem)
ON_NOTIFY_REFLECT(TVN_BEGINLABELEDIT, &CRobloxTreeCtrl::OnBeginLabelEdit)
ON_NOTIFY_REFLECT(TVN_ENDLABELEDIT, &CRobloxTreeCtrl::OnEndLabelEdit)
ON_WM_DESTROY()
ON_WM_CREATE()
ON_WM_PAINT()
ON_WM_LBUTTONDBLCLK()
ON_WM_KEYDOWN()
END_MESSAGE_MAP()

CRobloxTreeCtrl::CRobloxTreeCtrl() : root(NULL), rebuilding(false) {}

// Sets the tree window styles.
BOOL CRobloxTreeCtrl::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.style =
	    (cs.style & ~TVS_DISABLEDRAGDROP) | TVS_HASBUTTONS | TVS_LINESATROOT | TVS_EDITLABELS | TVS_SHOWSELALWAYS;
	return CXTTreeCtrl::PreCreateWindow(cs);
}

// Deletes all items and nodes.
void CRobloxTreeCtrl::rebuild()
{
	ScopedAssign<bool> guard(rebuilding, true);
	if (m_hWnd == NULL)
		return;
	DeleteAllItems();
	if (root)
	{
		delete root;
		root = NULL;
	}
}

// Deletes all items and nodes when the window is destroyed.
void CRobloxTreeCtrl::OnDestroy()
{
	CXTTreeCtrl::OnDestroy();
	ScopedAssign<bool> guard(rebuilding, true);
	DeleteAllItems();
	if (root)
	{
		delete root;
		root = NULL;
	}
}

// Forwards a display info request to the item's node.
void CRobloxTreeCtrl::OnGetDispInfo(NMHDR* notify, LRESULT* result)
{
	NMTVDISPINFO* info = reinterpret_cast<NMTVDISPINFO*>(notify);
	reinterpret_cast<CRobloxTreeCtrlNode*>(info->item.lParam)->onGetDispInfo(info);
	*result = 0;
}

// Forwards an expand notification to the item's node.
void CRobloxTreeCtrl::OnItemExpanded(NMHDR* notify, LRESULT* result)
{
	NMTREEVIEW* view = reinterpret_cast<NMTREEVIEW*>(notify);
	reinterpret_cast<CRobloxTreeCtrlNode*>(view->itemNew.lParam)->onItemExpanded(view->action);
	*result = 0;
}

// Deletes the node object of a removed item.
void CRobloxTreeCtrl::OnDeleteItem(NMHDR* notify, LRESULT* result)
{
	ScopedAssign<bool> guard(rebuilding, true);
	NMTREEVIEW* view = reinterpret_cast<NMTREEVIEW*>(notify);
	delete reinterpret_cast<CRobloxTreeCtrlNode*>(view->itemOld.lParam);
	*result = 0;
}

void CRobloxTreeCtrl::OnBeginLabelEdit(NMHDR*, LRESULT* result)
{
	GetEditControl()->LimitText(32);
	*result = 0;
}

// Creates a node for an instance, registers it and listens for property changes.
CRobloxTreeCtrlNode::CRobloxTreeCtrlNode(
    CRobloxTreeCtrlNode* parent, boost::shared_ptr<RBX::Instance> instance, CRobloxTreeCtrl* tree)
    : instance(instance),
      textDirty(false),
      expanded(false),
      expanding(false),
      tree(tree),
      parent(parent),
      item(NULL),
      order(explorerOrder(instance.get())),
      descriptor(&instance->getDescriptor())
{
	{
		boost::recursive_mutex::scoped_lock lock(tree->mutex);
		tree->nodes[instance.get()] = this;
		if (parent)
			parent->children[instance.get()] = this;
	}
	RBX::DataModel::Lock lock(tree->getDataModel());
	instance->RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::addListener(this);
}

// Unregisters the node and stops listening.
CRobloxTreeCtrlNode::~CRobloxTreeCtrlNode()
{
	{
		boost::recursive_mutex::scoped_lock lock(tree->mutex);
		if (parent)
			parent->children.erase(instance.get());
		tree->onNodeDestroyed(this);
		tree->nodes.erase(instance.get());
	}
	RBX::DataModel::Lock lock(tree->getDataModel());
	instance->RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::removeListener(this);
	instance->RBX::Notifier<RBX::Instance, RBX::ChildAdded>::removeListener(this);
	instance->RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::removeListener(this);
}

// Flags the node's text for redraw when the instance is renamed.
void CRobloxTreeCtrlNode::onEvent(const RBX::Instance*, RBX::PropertyChanged event)
{
	bool nameChanged;
	{
		RBX::DataModel::Lock lock(tree->getDataModel());
		nameChanged = &event.getDescriptor() == &RBX::Instance::desc_Name;
	}
	if (nameChanged)
	{
		textDirty = true;
		tree->onNodeChanged(this);
	}
}

// Queues a new child for insertion if the node is expanded.
void CRobloxTreeCtrlNode::onEvent(const RBX::Instance*, RBX::ChildAdded event)
{
	if (expanded)
	{
		boost::recursive_mutex::scoped_lock lock(tree->mutex);
		addedChildren.insert(event.child);
	}
	tree->onNodeChanged(this);
}

// Inserts the tree item and starts listening for child changes.
void CRobloxTreeCtrlNode::initialize()
{
	item = insertItem();
	updateSelection();
	RBX::DataModel::Lock lock(tree->getDataModel());
	instance->RBX::Notifier<RBX::Instance, RBX::ChildAdded>::addListener(this);
	instance->RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::addListener(this);
}

// Records whether the node is expanded.
void CRobloxTreeCtrlNode::onItemExpanded(UINT)
{
	if (expanding)
	{
		expanded = false;
		return;
	}
	if (tree->GetItemState(item, TVIF_STATE) | TVIS_EXPANDED)
	{
		expanded = true;
		if (tree->GetItemState(item, TVIF_STATE) | TVIS_EXPANDPARTIAL)
			tree->SetItemState(item, TVIS_EXPANDED, TVIF_STATE);
	}
}

// Sets up icons and multiple selection, then fills the tree.
int CRobloxTreeCtrl::OnCreate(LPCREATESTRUCT cs)
{
	if (CXTTreeCtrl::OnCreate(cs) == -1)
		return -1;
	SetImageList(&images, TVSIL_NORMAL);
	EnableMultiSelect(TRUE);
	rebuild();
	return 0;
}

// Paints the tree with a softened selection color for the face color.
void CRobloxTreeCtrl::OnPaint()
{
	COLORREF face = XTPColorManager()->GetColor(COLOR_3DFACE);
	COLORREF highlight = XTPColorManager()->GetColor(COLOR_HIGHLIGHT);
	XTPColorManager()->SetColor(
	    COLOR_3DFACE, RGB((GetRValue(highlight) + GetRValue(face)) / 2, (GetGValue(face) + GetGValue(highlight)) / 2,
	                      (GetBValue(highlight) + GetBValue(face)) / 2));
	CXTTreeCtrl::OnPaint();
	XTPColorManager()->SetColor(COLOR_3DFACE, face);
}

// Starts renaming on F2.
void CRobloxTreeCtrl::OnKeyDown(UINT key, UINT repeat, UINT flags)
{
	if (key == VK_F2)
		EditLabel(GetSelectedItem());
	CXTTreeCtrl::OnKeyDown(key, repeat, flags);
}

// Populates a node's children the first time it expands.
void CRobloxTreeCtrl::OnItemExpanding(NMHDR* notify, LRESULT* result)
{
	NMTREEVIEW* view = reinterpret_cast<NMTREEVIEW*>(notify);
	CRobloxTreeCtrlNode* node = reinterpret_cast<CRobloxTreeCtrlNode*>(view->itemNew.lParam);
	if (view->action & TVE_EXPAND)
	{
		if (!node->expanding)
		{
			node->populate();
			node->addChildren();
		}
	}
	*result = 0;
}

// Renames the instance when a label edit is committed.
void CRobloxTreeCtrl::OnEndLabelEdit(NMHDR* notify, LRESULT* result)
{
	NMTVDISPINFO* info = reinterpret_cast<NMTVDISPINFO*>(notify);
	if (info->item.pszText)
	{
		CRobloxTreeCtrlNode* node = reinterpret_cast<CRobloxTreeCtrlNode*>(info->item.lParam);
		RBX::DataModel::Lock lock(getDataModel());
		node->instance->setName(info->item.pszText);
		*result = 1;
	}
	else
	{
		*result = 0;
	}
}

// Queues a removed child's node for deletion.
void CRobloxTreeCtrlNode::onEvent(const RBX::Instance*, RBX::ChildRemoved event)
{
	{
		boost::recursive_mutex::scoped_lock lock(tree->mutex);
		tree->nodes.erase(event.child.get());
		std::map<const RBX::Instance*, CRobloxTreeCtrlNode*>::iterator it = children.find(event.child.get());
		if (it != children.end())
			removedChildren.insert(it->second);
		addedChildren.erase(event.child);
	}
	tree->onNodeChanged(this);
}

// Supplies the item's name, icon and child flag on demand.
void CRobloxTreeCtrlNode::onGetDispInfo(NMTVDISPINFO* info)
{
	try
	{
		if (info->item.mask & TVIF_TEXT)
		{
			RBX::DataModel::Lock lock(tree->getDataModel());
			strncpy(info->item.pszText, instance->getName().c_str(), info->item.cchTextMax);
		}
		if (info->item.mask & TVIF_CHILDREN)
			info->item.cChildren = hasChildren() ? 1 : 0;
	}
	catch (...)
	{
		strncpy(info->item.pszText, "", info->item.cchTextMax);
	}
}

// Matches the item's highlight to the selection and expands parents of selected items.
void CRobloxTreeCtrlNode::updateSelection()
{
	if (!item)
		return;
	if (tree->getSelection() && tree->getSelection()->isSelected(instance.get()))
	{
		for (CRobloxTreeCtrlNode* node = parent; node; node = node->parent)
		{
			ScopedAssign<bool> guard(node->expanding, true);
			node->tree->Expand(node->item, TVE_EXPAND | TVE_EXPANDPARTIAL);
		}
		tree->SelectItems(item, item, FALSE);
		tree->EnsureVisible(item);
	}
	else
	{
		tree->SetItemState(item, 0, TVIS_SELECTED);
	}
}

// Queues a child to be inserted later.
void CRobloxTreeCtrlNode::queueChild(const boost::shared_ptr<RBX::Instance>& child)
{
	{
		boost::recursive_mutex::scoped_lock lock(tree->mutex);
		addedChildren.insert(child);
	}
	tree->onNodeChanged(this);
}

// Queues all current children of the instance.
void CRobloxTreeCtrlNode::populate()
{
	std::vector<boost::shared_ptr<RBX::Instance> > list;
	{
		RBX::DataModel::Lock lock(tree->getDataModel());
		if (instance->children)
			list = *instance->children;
	}
	std::for_each(list.begin(), list.end(), boost::bind(&CRobloxTreeCtrlNode::queueChild, this, _1));
}

// Inserts up to ten queued children per pass.
void CRobloxTreeCtrlNode::addChildren()
{
	for (int i = 0; i < 10; ++i)
	{
		boost::shared_ptr<RBX::Instance> child;
		{
			boost::recursive_mutex::scoped_lock lock(tree->mutex);
			std::set<boost::shared_ptr<RBX::Instance> >::iterator it = addedChildren.begin();
			if (it == addedChildren.end())
				return;
			child = *it;
			addedChildren.erase(it);
		}
		addChild(child);
	}
}

// Inserts the tree item among its siblings in explorer order.
HTREEITEM CRobloxTreeCtrlNode::insertItem()
{
	TVINSERTSTRUCT insert;
	insert.item.mask = TVIF_TEXT | TVIF_IMAGE | TVIF_PARAM | TVIF_SELECTEDIMAGE | TVIF_CHILDREN;
	insert.item.pszText = LPSTR_TEXTCALLBACK;
	insert.item.cChildren = I_CHILDRENCALLBACK;
	insert.item.iImage = insert.item.iSelectedImage = classImage(descriptor);
	insert.item.lParam = reinterpret_cast<LPARAM>(this);
	insert.hParent = parent ? parent->item : TVI_ROOT;
	HTREEITEM after = TVI_FIRST;
	for (HTREEITEM child = tree->GetChildItem(insert.hParent); child; child = tree->GetNextItem(child, TVGN_NEXT))
	{
		CRobloxTreeCtrlNode* sibling = reinterpret_cast<CRobloxTreeCtrlNode*>(tree->GetItemData(child));
		if (order > sibling->order)
		{
			after = child;
			continue;
		}
		if (order != sibling->order)
			break;
		RBX::DataModel::Lock lock(tree->getDataModel());
		if (!(instance->getName() >= sibling->instance->getName()))
			break;
		after = child;
	}
	insert.hInsertAfter = after;
	return tree->InsertItem(&insert);
}

// Returns or creates the node for a child, skipping classes hidden from the explorer.
CRobloxTreeCtrlNode* CRobloxTreeCtrlNode::addChild(const boost::shared_ptr<RBX::Instance>& child)
{
	boost::shared_ptr<RBX::Metadata::Reflection> reflection = RBX::Metadata::Reflection::singleton();
	RBX::Reflection::Metadata::Class* metadata = reflection->lookup(child->getDescriptor(), true);
	if (!metadata || metadata->explorerOrder() < 0)
		return NULL;
	{
		boost::recursive_mutex::scoped_lock lock(tree->mutex);
		std::map<const RBX::Instance*, CRobloxTreeCtrlNode*>::iterator it = children.find(child.get());
		if (it != children.end())
			return it->second;
	}
	CRobloxTreeCtrlNode* node = new CRobloxTreeCtrlNode(this, child, tree);
	node->initialize();
	return node;
}

// True if any child is shown in the explorer.
bool CRobloxTreeCtrlNode::hasChildren()
{
	RBX::DataModel::Lock lock(tree->getDataModel());
	boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > > list = instance->children.read();
	if (!list)
		return false;
	std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator end = list->end();
	for (std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator it = list->begin(); it != end; ++it)
	{
		boost::shared_ptr<RBX::Metadata::Reflection> reflection = RBX::Metadata::Reflection::singleton();
		RBX::Reflection::Metadata::Class* metadata = reflection->lookup((*it)->getDescriptor(), true);
		if (metadata && metadata->explorerOrder() >= 0)
			return true;
	}
	return false;
}

typedef RBX::Notifier<RBX::Selection, RBX::SelectionChanged> SelectionNotifier;

class CEnabledCmdUI : public CCmdUI
{
public:
	CEnabledCmdUI() : enabled(FALSE) {}

	virtual void Enable(BOOL on = TRUE)
	{
		enabled = on;
		m_bEnableChanged = TRUE;
	}

	virtual void SetCheck(int) {}

	virtual void SetRadio(BOOL) {}

	virtual void SetText(LPCTSTR) {}

	BOOL enabled;
};

IMPLEMENT_DYNAMIC(CSelectionTreeCtrl, CRobloxTreeCtrl)

BEGIN_MESSAGE_MAP(CSelectionTreeCtrl, CRobloxTreeCtrl)
ON_WM_CONTEXTMENU()
ON_NOTIFY_REFLECT(TVN_SELCHANGED, &CSelectionTreeCtrl::OnSelChanged)
ON_NOTIFY_REFLECT(TVN_SELCHANGING, &CSelectionTreeCtrl::OnSelChanging)
ON_WM_RBUTTONDOWN()
ON_NOTIFY_REFLECT(TVN_BEGINDRAG, &CSelectionTreeCtrl::OnBeginDrag)
ON_WM_LBUTTONUP()
ON_WM_MOUSEMOVE()
ON_WM_CREATE()
ON_WM_TIMER()
END_MESSAGE_MAP()

CSelectionTreeCtrl::CSelectionTreeCtrl() : selecting(false), updating(false), changingSelection(false)
{
	menu.LoadMenu(IDR_SELECTIONMENU);
}

CSelectionTreeCtrl::~CSelectionTreeCtrl()
{
	setDataModel(boost::shared_ptr<RBX::DataModel>());
}

// Routes commands to the active document when the tree does not handle them.
BOOL CSelectionTreeCtrl::OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info)
{
	if (CRobloxTreeCtrl::OnCmdMsg(id, code, extra, info))
		return TRUE;
	if (activeRobloxDoc == NULL)
		return FALSE;
	return activeRobloxDoc->OnCmdMsg(id, code, extra, info);
}

RBX::Selection* CSelectionTreeCtrl::getSelection()
{
	return dataModel ? dataModel->create<RBX::Selection>() : NULL;
}

boost::shared_ptr<RBX::DataModel> CSelectionTreeCtrl::getDataModel()
{
	return dataModel;
}

// Queues the changed instance's node for refresh.
void CSelectionTreeCtrl::onInstanceChanged(const RBX::Instance* instance)
{
	boost::recursive_mutex::scoped_lock lock(mutex);
	std::map<const RBX::Instance*, CRobloxTreeCtrlNode*>::iterator it = nodes.find(instance);
	if (it != nodes.end())
		dirtyNodes.insert(it->second);
}

void CSelectionTreeCtrl::onNodeChanged(CRobloxTreeCtrlNode* node)
{
	boost::recursive_mutex::scoped_lock lock(mutex);
	dirtyNodes.insert(node);
}

void CSelectionTreeCtrl::onNodeDestroyed(CRobloxTreeCtrlNode* node)
{
	boost::recursive_mutex::scoped_lock lock(mutex);
	dirtyNodes.erase(node);
}

RootNode::RootNode(const boost::shared_ptr<RBX::Instance>& instance, CRobloxTreeCtrl* tree)
    : CRobloxTreeCtrlNode(NULL, instance, tree)
{
	expanded = true;
}

void RootNode::updateSelection() {}

void RootNode::onGetDispInfo(NMTVDISPINFO*) {}

HTREEITEM RootNode::insertItem()
{
	return TVI_ROOT;
}

// Rebuilds the tree from the data model root.
void CSelectionTreeCtrl::rebuild()
{
	CRobloxTreeCtrl::rebuild();
	if (dataModel && m_hWnd)
	{
		root = new RootNode(dataModel, this);
		root->initialize();
		root->populate();
		Expand(root->item, TVE_EXPAND);
	}
}

void CSelectionTreeCtrl::update(boost::shared_ptr<RBX::DataModel> current, boost::shared_ptr<RBX::DataModel>)
{
	setDataModel(current);
	rebuild();
}

// Switches data model, moving the selection listener.
void CSelectionTreeCtrl::setDataModel(boost::shared_ptr<RBX::DataModel> value)
{
	if (dataModel)
	{
		RBX::DataModel::Lock lock(dataModel);
		SelectionNotifier::disconnect(dataModel->find<RBX::Selection>(), this);
	}
	dataModel = value;
	if (dataModel)
	{
		RBX::DataModel::Lock lock(dataModel);
		SelectionNotifier::connect(dataModel->create<RBX::Selection>(), this);
	}
}

// Updates tree highlighting when the selection changes elsewhere.
void CSelectionTreeCtrl::onEvent(const RBX::Selection*, RBX::SelectionChanged event)
{
	if (changingSelection)
		return;
	if (event.addedItem)
	{
		boost::recursive_mutex::scoped_lock lock(mutex);
		std::map<const RBX::Instance*, CRobloxTreeCtrlNode*>::iterator it = nodes.find(event.addedItem.get());
		if (it != nodes.end())
			onNodeChanged(it->second);
		else
			selectionQueue.insert(RBX::shared_from(event.addedItem.get()));
	}
	if (event.removedItem)
	{
		boost::recursive_mutex::scoped_lock lock(mutex);
		selectionQueue.erase(event.removedItem);
		std::map<const RBX::Instance*, CRobloxTreeCtrlNode*>::iterator it = nodes.find(event.removedItem.get());
		if (it != nodes.end())
			onNodeChanged(it->second);
	}
}

BOOL CSelectionTreeCtrl::OnButtonDown(BOOL left, UINT flags, CPoint point)
{
	return CXTTreeBase::OnButtonDown(left, flags, point);
}

void CSelectionTreeCtrl::DoPreSelection(HTREEITEM item, BOOL left, UINT flags)
{
	CXTTreeBase::DoPreSelection(item, left, flags);
}

void CSelectionTreeCtrl::DoAction(HTREEITEM item, BOOL left, UINT flags, CPoint point)
{
	CXTTreeBase::DoAction(item, left, flags, point);
}

void CSelectionTreeCtrl::DoBanding(UINT flags, CPoint point)
{
	CXTTreeBase::DoBanding(flags, point);
}

void CSelectionTreeCtrl::UpdateSelectionForRect(LPCRECT rect, UINT flags, CTypedPtrList<CPtrList, HTREEITEM>& list)
{
	CXTTreeBase::UpdateSelectionForRect(rect, flags, list);
}

void CSelectionTreeCtrl::OnContextMenu(CWnd*, CPoint point)
{
	showContextMenu(point);
}

void CSelectionTreeCtrl::OnSelChanging(NMHDR*, LRESULT* result)
{
	*result = selecting ? TRUE : FALSE;
}

// Shows the context menu on right click.
void CSelectionTreeCtrl::OnRButtonDown(UINT flags, CPoint point)
{
	CXTTreeCtrl::OnRButtonDown(flags, point);
	ClientToScreen(&point);
	showContextMenu(point);
}

// Fills the tree and starts the refresh timer.
int CSelectionTreeCtrl::OnCreate(LPCREATESTRUCT cs)
{
	if (CRobloxTreeCtrl::OnCreate(cs) == -1)
		return -1;
	refresh();
	SetTimer(0, 200, NULL);
	return 0;
}

// Applies tree selection changes to the data model selection.
void CSelectionTreeCtrl::OnSelChanged(NMHDR* notify, LRESULT* result)
{
	*result = 0;
	if (!updating && !rebuilding && dataModel)
	{
		NMTREEVIEW* view = reinterpret_cast<NMTREEVIEW*>(notify);
		if (view->itemNew.hItem)
			select(&view->itemNew, true);
		if (view->itemOld.hItem && view->action)
			select(&view->itemOld, false);
	}
}

// Adds or removes one item's instance from the selection.
void CSelectionTreeCtrl::select(TVITEM* item, bool selected)
{
	if (item->hItem && item->lParam)
	{
		boost::shared_ptr<RBX::Instance> instance = reinterpret_cast<CRobloxTreeCtrlNode*>(item->lParam)->instance;
		if (instance)
		{
			RBX::DataModel::Lock lock(getDataModel());
			RBX::Selection* selection = getSelection();
			ScopedAssign<bool> guard(changingSelection, true);
			if (selected)
				selection->addToSelection(instance.get());
			else
				selection->removeFromSelection(instance.get());
		}
	}
}

// Shows the right-click menu with each command's enabled state updated.
void CSelectionTreeCtrl::showContextMenu(CPoint point)
{
	CMenu* popup = menu.GetSubMenu(0);
	if (!popup)
		return;
	for (UINT i = 0; i < popup->GetMenuItemCount(); ++i)
	{
		CEnabledCmdUI state;
		state.m_nID = popup->GetMenuItemID(i);
		if (state.m_nID == 0)
			continue;
		if (state.m_nID == (UINT)-1)
		{
			state.m_pSubMenu = popup->GetSubMenu(i);
			continue;
		}
		AfxGetMainWnd()->OnCmdMsg(state.m_nID, CN_UPDATE_COMMAND_UI, &state, NULL);
		popup->EnableMenuItem(i, MF_BYPOSITION | (state.enabled ? MF_ENABLED : MF_DISABLED));
	}
	if (point.x == -1 && point.y == -1)
	{
		CRect rect;
		GetClientRect(&rect);
		point = rect.CenterPoint();
		ClientToScreen(&point);
		CXTPCommandBars::TrackPopupMenu(popup, TPM_CENTERALIGN | TPM_VCENTERALIGN, point.x, point.y, GetParentFrame());
	}
	else
	{
		CXTPCommandBars::TrackPopupMenu(popup, 0, point.x, point.y, GetParentFrame());
	}
}

// Starts dragging with a drag image.
void CSelectionTreeCtrl::OnBeginDrag(NMHDR* notify, LRESULT* result)
{
	NMTREEVIEW* view = reinterpret_cast<NMTREEVIEW*>(notify);
	dragImage.reset(CreateDragImage(view->itemNew.hItem));
	if (dragImage.get())
	{
		CRect rect;
		GetItemRect(view->itemNew.hItem, &rect, TRUE);
		UINT indent = GetIndent();
		CPoint point = view->ptDrag;
		dragImage->BeginDrag(0, point - rect.TopLeft() + CPoint(indent, 0));
		ClientToScreen(&point);
		CImageList::DragEnter(NULL, point);
		SetCapture();
	}
	*result = 0;
}

// Moves the drag image and highlights the drop target.
void CSelectionTreeCtrl::OnMouseMove(UINT flags, CPoint point)
{
	if (dragImage.get())
	{
		CPoint screen = point;
		ClientToScreen(&screen);
		CImageList::DragMove(screen);
		UINT hit;
		HTREEITEM target = HitTest(point, &hit);
		if (target)
			target = (hit & TVHT_ONITEM) ? dropTarget(target) : NULL;
		CImageList::DragShowNolock(FALSE);
		SelectDropTarget(target);
		CImageList::DragShowNolock(TRUE);
	}
	CXTTreeCtrl::OnMouseMove(flags, point);
}

// Finds an instance's node, creating ancestor nodes as needed.
CRobloxTreeCtrlNode* CSelectionTreeCtrl::findNode(const boost::shared_ptr<RBX::Instance>& instance)
{
	if (!instance)
		return NULL;
	{
		boost::recursive_mutex::scoped_lock lock(mutex);
		std::map<const RBX::Instance*, CRobloxTreeCtrlNode*>::iterator it = nodes.find(instance.get());
		if (it != nodes.end())
			return it->second;
	}
	CRobloxTreeCtrlNode* parent = findNode(RBX::shared_from(instance->getParent()));
	if (!parent)
		return NULL;
	return parent->addChild(instance);
}

// Processes up to ten queued selection updates.
void CSelectionTreeCtrl::processSelectionQueue()
{
	for (int i = 0; i < 10; ++i)
	{
		boost::shared_ptr<RBX::Instance> instance;
		{
			boost::recursive_mutex::scoped_lock lock(mutex);
			std::set<boost::shared_ptr<RBX::Instance> >::iterator it = selectionQueue.begin();
			if (it == selectionQueue.end())
				return;
			instance = *it;
			selectionQueue.erase(it);
		}
		findNode(instance);
	}
}

// Refreshes one dirty node per timer tick and processes pending work.
void CSelectionTreeCtrl::OnTimer(UINT_PTR id)
{
	CRobloxTreeCtrlNode* node = NULL;
	{
		boost::recursive_mutex::scoped_lock lock(mutex);
		if (dirtyNodes.size() > 0)
			node = *dirtyNodes.begin();
	}
	if (node)
	{
		ScopedAssign<bool> guard(updating, true);
		node->refreshText();
		node->updateSelection();
		{
			ScopedAssign<bool> selectGuard(selecting, true);
			node->removeChildren();
		}
		node->addChildren();
		boost::recursive_mutex::scoped_lock lock(mutex);
		if (node->addedChildren.empty())
			onNodeDestroyed(node);
	}
	processSelectionQueue();
	CXTTreeCtrl::OnTimer(id);
}

// Deselects everything except the given item.
void CSelectionTreeCtrl::SelectAllIgnore(BOOL select, HTREEITEM ignore)
{
	if (!select)
	{
		CRobloxTreeCtrlNode* node = reinterpret_cast<CRobloxTreeCtrlNode*>(GetItemData(ignore));
		boost::shared_ptr<RBX::Instance> instance;
		if (node)
			instance = node->instance;
		{
			RBX::DataModel::Lock lock(getDataModel());
			RBX::Selection* selection = getSelection();
			ScopedAssign<bool> guard(changingSelection, true);
			selection->setSelection(instance.get());
		}
		{
			ScopedAssign<bool> guard(updating, true);
			CXTTreeBase::SelectAllIgnore(FALSE, ignore);
		}
	}
	else
	{
		CXTTreeBase::SelectAllIgnore(select, ignore);
	}
}

// Reparents a dropped instance, inserting properly when it enters the workspace.
void dropInstance(RBX::Instance* parent, boost::shared_ptr<RBX::Instance> child)
{
	if (child->getParent() == parent)
		return;
	RBX::Workspace* workspace = RBX::Workspace::findWorkspace(parent);
	if (workspace && !child->isDescendentOf(workspace))
	{
		std::vector<boost::shared_ptr<RBX::Instance> > instances;
		instances.push_back(child);
		workspace->insertInstances(instances, workspace, RBX::INSERT_TO_TREE, RBX::SUPPRESS_PROMPTS);
	}
	child->setParent(parent);
}

// Returns the item if it can accept the selected instances as children.
HTREEITEM CSelectionTreeCtrl::dropTarget(HTREEITEM item)
{
	if (!item)
		return NULL;
	CRobloxTreeCtrlNode* node = reinterpret_cast<CRobloxTreeCtrlNode*>(GetItemData(item));
	if (node)
	{
		boost::shared_ptr<RBX::Instance> instance = node->instance;
		if (instance && instance->canAcceptChildren(getSelection()->begin(), getSelection()->end()))
			return item;
	}
	return NULL;
}

// Completes a drag by reparenting the selection onto the drop target.
void CSelectionTreeCtrl::OnLButtonUp(UINT flags, CPoint point)
{
	CRobloxTreeCtrl::OnLButtonUp(flags, point);
	if (dragImage.get())
	{
		CImageList::DragLeave(this);
		CImageList::EndDrag();
		ReleaseCapture();
		dragImage.reset();
		HTREEITEM drop = GetDropHilightItem();
		if (drop)
		{
			CRobloxTreeCtrlNode* node = reinterpret_cast<CRobloxTreeCtrlNode*>(GetItemData(drop));
			if (node)
			{
				boost::shared_ptr<RBX::Instance> target = node->instance;
				RBX::DataModel::Lock lock(dataModel);
				if (target)
					std::for_each(
					    getSelection()->begin(), getSelection()->end(), boost::bind(&dropInstance, target.get(), _1));
				RBX::recordCameraHistory("Drop", dataModel.get());
				dataModel->setDirty(true);
			}
		}
		SelectDropTarget(NULL);
	}
}

// Repaints the item if its text changed.
void CRobloxTreeCtrlNode::refreshText()
{
	if (textDirty)
	{
		if (item && item != TVI_ROOT)
		{
			CRect rect;
			if (tree->GetItemRect(item, &rect, FALSE))
				tree->InvalidateRect(&rect, TRUE);
		}
		textDirty = false;
	}
}

// Handles double click on an item that was hit directly.
void CRobloxTreeCtrl::OnLButtonDblClk(UINT flags, CPoint point)
{
	Default();
	if (flags & (MK_SHIFT | MK_CONTROL))
		return;
	HTREEITEM hitItem = HitTest(point, &flags);
	if (!hitItem || !(flags & TVHT_ONITEM))
		return;
	CRobloxTreeCtrlNode* node = reinterpret_cast<CRobloxTreeCtrlNode*>(GetItemData(hitItem));
	if (!node)
		return;
	boost::shared_ptr<RBX::Script> script = boost::dynamic_pointer_cast<RBX::Script>(node->instance);
	if (script)
	{
		RBX::DataModel::Lock lock(getDataModel());
		static_cast<CRobloxApp*>(AfxGetApp())->openScript(script);
	}
}

typedef std::vector<CRobloxTreeCtrlNode*> NodeVector;

struct CollectRemovedNode
{
	typedef void (NodeVector::*Callback)(CRobloxTreeCtrlNode* const&);
	Callback callback;
	NodeVector* values;

	CollectRemovedNode(Callback method, NodeVector* target) : callback(method), values(target) {}

	void operator()(CRobloxTreeCtrlNode* const& node) const { (values->*callback)(node); }
};

// Deletes the tree items of removed children.
void CRobloxTreeCtrlNode::removeChildren()
{
	NodeVector values;
	{
		boost::recursive_mutex::scoped_lock lock(tree->mutex);
		std::for_each(
		    removedChildren.begin(), removedChildren.end(), CollectRemovedNode(&NodeVector::push_back, &values));
		removedChildren.clear();
	}
	for (NodeVector::iterator it = values.begin(); it != values.end(); ++it)
		tree->DeleteItem((*it)->item);
}

// True if every instance in the range can become a child without creating a cycle.
bool RBX::Instance::canAcceptChildren(std::vector<boost::shared_ptr<Instance> >::const_iterator first,
    std::vector<boost::shared_ptr<Instance> >::const_iterator last)
{
	for (; first != last; ++first)
	{
		Instance* child = first->get();
		if (!child || child->contains(this) || child->getParent() == this ||
		    (!askAddChild(child) && !child->askSetParent(this)))
			return false;
	}
	return true;
}

namespace RBX
{
	bool Selection::isSelected(const Instance* instance) const
	{
		return std::find(selection->begin(), selection->end(), shared_from(instance)) != selection->end();
	}
}

IMPLEMENT_DYNCREATE(CInstanceExplorer, CXTPReportView)

BEGIN_MESSAGE_MAP(CInstanceExplorer, CXTPReportView)
ON_WM_CREATE()
ON_NOTIFY(XTP_NM_REPORT_SELCHANGED, XTP_ID_REPORT_CONTROL, OnReportSelChanged)
END_MESSAGE_MAP()

CInstanceExplorer::CInstanceExplorer() : populating(false) {}

CInstanceExplorer::~CInstanceExplorer()
{
	setRoot(NULL);
}

// Sets up the report control with a single tree column of names.
int CInstanceExplorer::OnCreate(LPCREATESTRUCT cs)
{
	if (CXTPReportView::OnCreate(cs) == -1)
		return -1;
	CXTPReportControl& control = GetReportCtrl();
	control.GetReportHeader()->AllowColumnSort(TRUE);
	control.GetReportHeader()->AllowColumnRemove(FALSE);
	control.GetReportHeader()->SetAutoColumnSizing(TRUE);
	CXTPReportColumn* name = control.AddColumn(new CXTPReportColumn(0, _T("Name"), 300));
	name->SetTreeColumn(TRUE);
	name->SetEditable(FALSE);
	return 0;
}

// Switches the displayed root instance and reconnects the change listeners.
void CInstanceExplorer::setRoot(RBX::Instance* instance)
{
	ScopedAssign<bool> assign(populating, true);
	RBX::Notifier<RBX::Instance, RBX::DescendantAdded>::disconnect(
	    root, static_cast<RBX::Listener<RBX::Instance, RBX::DescendantAdded>*>(this));
	RBX::Notifier<RBX::Instance, RBX::DescendantRemoving>::disconnect(
	    root, static_cast<RBX::Listener<RBX::Instance, RBX::DescendantRemoving>*>(this));
	GetReportCtrl().GetRecords()->RemoveAll();
	root = RBX::shared_from(instance);
	RBX::Notifier<RBX::Instance, RBX::DescendantAdded>::connect(
	    root, static_cast<RBX::Listener<RBX::Instance, RBX::DescendantAdded>*>(this));
	RBX::Notifier<RBX::Instance, RBX::DescendantRemoving>::connect(
	    root, static_cast<RBX::Listener<RBX::Instance, RBX::DescendantRemoving>*>(this));
	GetReportCtrl().Populate();
}

void CInstanceExplorer::onMarshaledEvent(const RBX::Instance*, RBX::DescendantAdded event)
{
	GetReportCtrl().AddRecord(new CInstanceRecord(RBX::shared_from(event.instance.get())));
	populate();
}

// Removes the row for an instance that left the tree.
void CInstanceExplorer::onMarshaledEvent(const RBX::Instance*, RBX::DescendantRemoving event)
{
	CXTPReportRecords* records = GetReportCtrl().GetRecords();
	for (int i = records->GetCount() - 1; i >= 0; --i)
	{
		CInstanceRecord* record = static_cast<CInstanceRecord*>(records->GetAt(i));
		if (record->instance.get() == event.instance.get())
		{
			records->RemoveAt(i);
			break;
		}
	}
	populate();
}

// Mirrors the rows selected in the view into the game selection.
void CInstanceExplorer::OnReportSelChanged(NMHDR*, LRESULT*)
{
	RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(root.get());
	std::vector<RBX::Instance*> instances;
	CXTPReportSelectedRows* rows = GetReportCtrl().GetSelectedRows();
	POSITION position = rows->GetFirstSelectedRowPosition();
	while (position)
	{
		CInstanceRecord* record = static_cast<CInstanceRecord*>(rows->GetNextSelectedRow(position)->GetRecord());
		instances.push_back(record->instance.get());
	}
	selection->setSelection(instances.begin(), instances.end());
}

CInstanceRecord::CInstanceRecord(boost::shared_ptr<RBX::Instance> instance) : instance(instance)
{
	AddItem(new CNameItem(instance.get()));
	AddItem(new CXTPReportRecordItemText(instance->getClassName().c_str()));
}

CInstanceRecord::~CInstanceRecord() {}

CString CInstanceRecord::CNameItem::GetCaption(CXTPReportColumn*)
{
	return instance->getName().c_str();
}

void ActiveDocView::refresh()
{
	update(activeDocDataModel, boost::shared_ptr<RBX::DataModel>());
}
