// ObjectBrowser.cpp
// The Object Browser: class tree, member list and declaration view built from reflection.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/Metadata.h"
#include "RobloxResource.h"
#include "CObjectBrowser.h"
#include "AuthoringSettings.h"
#include "CClassImages.h"
#include "CRobloxReportView.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Stats.h"
#include "util/RunStateOwner.h"
#include "CRobloxDoc.h"
#include "v8tree/ServiceFind.h"
#include "CSecureHtmlView.h"
#include <mshtmdid.h>
#include <atlutil.h>
#include "util/Http.h"
#include <G3D/format.h>
#include "v8xml/XmlSerializer.h"
#include <fstream>
#include "util/LDrawEntities.h"
#include "util/Name.h"

IMPLEMENT_DYNCREATE(CDeclarationView, CHtmlView)

BEGIN_MESSAGE_MAP(CDeclarationView, CHtmlView)
END_MESSAGE_MAP()

CDeclarationView::CDeclarationView() {}

CDeclarationView::~CDeclarationView() {}

void CDeclarationView::OnInitialUpdate()
{
	CHtmlView::OnInitialUpdate();
	LoadFromResource(IDR_HTML_DECLARATION);
}

// Fills the declaration pane with the signature, owner and description.
void CDeclarationView::setContent(
    const RBX::Reflection::Metadata::Item* item, const char* declarationText, const char* ownerName)
{
	if (declaration)
		declaration->put_innerHTML(CComBSTR(declarationText ? declarationText : ""));
	if (ownerDiv)
	{
		CComPtr<IHTMLStyle> style;
		ownerDiv->get_style(&style);
		style->put_display(ownerName ? CComBSTR("block") : CComBSTR("none"));
		owner->put_innerHTML(CComBSTR(ownerName));
	}
	if (summaryDiv)
	{
		CString summaryText(item ? item->summary.c_str() : "");
		CComPtr<IHTMLStyle> style;
		summaryDiv->get_style(&style);
		style->put_display(!summaryText.IsEmpty() ? CComBSTR("block") : CComBSTR("none"));
		if (!summaryText.IsEmpty())
			summary->put_innerHTML(CComBSTR(summaryText));
	}
	if (deprecatedElement)
	{
		CComPtr<IHTMLStyle> style;
		deprecatedElement->get_style(&style);
		style->put_display(item && item->deprecated ? CComBSTR("block") : CComBSTR("none"));
	}
	if (preliminaryElement)
	{
		CComPtr<IHTMLStyle> style;
		preliminaryElement->get_style(&style);
		style->put_display(item && item->preliminary ? CComBSTR("block") : CComBSTR("none"));
	}
}

// Finds the page's elements once the template loads and shows the current item.
void CDeclarationView::OnDocumentComplete(LPCTSTR url)
{
	document = GetHtmlDocument();
	if (document)
	{
		CComPtr<IHTMLElementCollection> all;
		document->get_all(&all);
		CComPtr<IDispatch> element;
		all->item(CComVariant("Declaration"), CComVariant(), &element);
		declaration = element;
		element.Release();
		all->item(CComVariant("OwnerDiv"), CComVariant(), &element);
		ownerDiv = element;
		element.Release();
		all->item(CComVariant("Owner"), CComVariant(), &element);
		owner = element;
		element.Release();
		all->item(CComVariant("DeprecatedElement"), CComVariant(), &element);
		deprecatedElement = element;
		element.Release();
		all->item(CComVariant("PreliminaryElement"), CComVariant(), &element);
		preliminaryElement = element;
		element.Release();
		all->item(CComVariant("SummaryDiv"), CComVariant(), &element);
		summaryDiv = element;
		element.Release();
		all->item(CComVariant("Summary"), CComVariant(), &element);
		summary = element;
	}
	else
	{
		declaration.Release();
		ownerDiv.Release();
		owner.Release();
		summaryDiv.Release();
		summary.Release();
		deprecatedElement.Release();
		preliminaryElement.Release();
	}
	setContent(NULL, NULL, NULL);
}

// Appends "type name" (and " = default" when the default value has the argument's type)
// for one argument, comma-separated.
static void appendArgument(int& count, std::string& text, const RBX::Reflection::SignatureDescriptor::Item& argument)
{
	if (count > 0)
		text += ", ";
	text += argument.type->name.c_str();
	text += " ";
	text += argument.name->c_str();
	if (argument.defaultValue.type() == *argument.type)
	{
		text += " = ";
		text += argument.defaultValue.get<std::string>();
	}
	++count;
}

namespace
{
	// SignalDescriptor::signature read inline through a derived-class accessor (core reflection/signal.h has no inline
	// getter).
	struct SignalSignature : RBX::Reflection::SignalDescriptor
	{
		static const RBX::Reflection::SignatureDescriptor& of(const RBX::Reflection::SignalDescriptor* signal)
		{
			return static_cast<const SignalSignature*>(signal)->signature;
		}
	};
}

// Formats the declaration text for a class, member or enum.
void CDeclarationView::showDescriptor(const RBX::Reflection::Descriptor* descriptor)
{
	using namespace RBX::Reflection;
	if (!descriptor)
	{
		setContent(NULL, NULL, NULL);
		return;
	}
	std::string text;
	const ClassDescriptor* ownerClass = NULL;
	RBX::Reflection::Metadata::Item* item = NULL;
	if (const FunctionDescriptor* function = dynamic_cast<const FunctionDescriptor*>(descriptor))
	{
		text = function->getSignature().resultType->name.toString();
		text += " ";
		text += function->name.toString();
		text += "(";
		int count = 0;
		std::for_each(function->getSignature().arguments.begin(), function->getSignature().arguments.end(),
		    boost::bind(&appendArgument, boost::ref(count), boost::ref(text), _1));
		text += ")";
		ownerClass = &function->owner;
		item = RBX::Metadata::Reflection::singleton()->lookup(*function);
	}
	else if (const PropertyDescriptor* property = dynamic_cast<const PropertyDescriptor*>(descriptor))
	{
		text = property->type.name.toString();
		text += " ";
		text += property->name.toString();
		ownerClass = &property->owner;
		item = RBX::Metadata::Reflection::singleton()->lookup(*property);
	}
	else if (const SignalDescriptor* signal = dynamic_cast<const SignalDescriptor*>(descriptor))
	{
		text = "event ";
		text += signal->name.toString();
		text += "(";
		int count = 0;
		std::for_each(SignalSignature::of(signal).arguments.begin(), SignalSignature::of(signal).arguments.end(),
		    boost::bind(&appendArgument, boost::ref(count), boost::ref(text), _1));
		text += ")";
		ownerClass = &signal->owner;
		item = RBX::Metadata::Reflection::singleton()->lookup(*signal);
	}
	else if (const EnumDescriptor::Item* enumItem = dynamic_cast<const EnumDescriptor::Item*>(descriptor))
	{
		text = G3D::format("%d: %s", enumItem->value, enumItem->name.c_str());
	}
	else if (const ClassDescriptor* classDescriptor = dynamic_cast<const ClassDescriptor*>(descriptor))
	{
		text = classDescriptor->name.toString();
		item = RBX::Metadata::Reflection::singleton()->lookup(*classDescriptor, false);
	}
	else
	{
		text = descriptor->name.toString();
	}
	setContent(item, text.c_str(), ownerClass ? ownerClass->name.c_str() : NULL);
}

IMPLEMENT_DYNCREATE(CObjectBrowser, CView)

BEGIN_MESSAGE_MAP(CObjectBrowser, CView)
ON_WM_SIZE()
ON_WM_CREATE()
END_MESSAGE_MAP()

CObjectBrowser::CObjectBrowser() {}

CObjectBrowser::~CObjectBrowser() {}

BOOL CObjectBrowser::PreCreateWindow(CREATESTRUCT& cs)
{
	return CView::PreCreateWindow(cs) != FALSE;
}

void CObjectBrowser::OnInitialUpdate()
{
	CView::OnInitialUpdate();
}

void CObjectBrowser::OnDraw(CDC* pDC) {}

// Creates the splitter with the class tree, member tree and declaration view.
int CObjectBrowser::OnCreate(LPCREATESTRUCT cs)
{
	if (CView::OnCreate(cs) == -1)
		return -1;
	if (!classSplitter.CreateStatic(this, 1, 2))
		return -1;
	classSplitter.SetSplitterStyle(XT_SPLIT_NOBORDER);
	CCreateContext context;
	context.m_pCurrentDoc = GetDocument();
	if (!classSplitter.CreateView(0, 0, _RUNTIME_CLASS(CClassTreeView), CSize(200, 600), &context))
		return -1;
	if (!memberSplitter.CreateStatic(
	        &classSplitter, 2, 1, WS_CHILD | WS_VISIBLE | WS_BORDER, classSplitter.IdFromRowCol(0, 1)))
		return -1;
	if (!memberSplitter.CreateView(0, 0, _RUNTIME_CLASS(CMemberTreeView), CSize(300, 200), &context))
		return -1;
	if (!memberSplitter.CreateView(1, 0, _RUNTIME_CLASS(CDeclarationView), CSize(100, 190), &context))
		return -1;
	CClassTreeView* classView = static_cast<CClassTreeView*>(classSplitter.GetPane(0, 0));
	CMemberTreeView* memberView = static_cast<CMemberTreeView*>(memberSplitter.GetPane(0, 0));
	CDeclarationView* declarationView = static_cast<CDeclarationView*>(memberSplitter.GetPane(1, 0));
	classView->memberView = memberView;
	classView->declarationView = declarationView;
	memberView->declarationView = declarationView;
	return 0;
}

// Strikes out deprecated items and marks preliminary ones.
void CReflectionTreeView::setItemStyle(HTREEITEM item, const RBX::Reflection::Metadata::Item* metadata)
{
	if (!metadata)
		return;
	if (metadata->deprecated)
	{
		CXTLogFont font;
		if (GetFont()->GetObject(sizeof(LOGFONT), &font))
		{
			font.lfStrikeOut = TRUE;
			SetItemFont(item, font);
		}
	}
	if (metadata->preliminary)
	{
		CXTLogFont font;
		if (GetFont()->GetObject(sizeof(LOGFONT), &font))
		{
			font.lfItalic = TRUE;
			SetItemFont(item, font);
		}
	}
}

IMPLEMENT_DYNCREATE(CClassTreeView, CXTTreeView)

BEGIN_MESSAGE_MAP(CClassTreeView, CXTTreeView)
ON_WM_CREATE()
ON_NOTIFY_REFLECT(TVN_SELCHANGED, OnSelChanged)
END_MESSAGE_MAP()

CClassTreeView::CClassTreeView() : memberView(NULL) {}

CClassTreeView::~CClassTreeView() {}

// Loads a 16-pixel image list from a bitmap resource.
static BOOL createImageList(CImageList& list, UINT id)
{
	if (!list.Create(16, 16, ILC_COLOR24 | ILC_MASK, 0, 1))
		return FALSE;
	CBitmap bitmap;
	bitmap.Attach(::LoadBitmap(AfxFindResourceHandle(MAKEINTRESOURCE(id), RT_BITMAP), MAKEINTRESOURCE(id)));
	list.Add(&bitmap, CXTPImageManager::GetBitmapMaskColor(bitmap, CPoint(0, 0)));
	return TRUE;
}

// Sets up the class tree's icons.
int CClassTreeView::OnCreate(LPCREATESTRUCT cs)
{
	if (CXTTreeView::OnCreate(cs) == -1)
		return -1;
	if (!createImageList(images, IDB_BROWSERIMAGES))
		return -1;
	GetTreeCtrl().SetImageList(&images, TVSIL_NORMAL);
	return 0;
}

// Shows the members of the selected class or enum.
void CClassTreeView::OnSelChanged(NMHDR* nm, LRESULT* result)
{
	const RBX::Reflection::Descriptor* descriptor =
	    reinterpret_cast<const RBX::Reflection::Descriptor*>(reinterpret_cast<NMTREEVIEW*>(nm)->itemNew.lParam);
	if (memberView)
	{
		if (const RBX::Reflection::ClassDescriptor* c =
		        dynamic_cast<const RBX::Reflection::ClassDescriptor*>(descriptor))
			memberView->showClass(c);
		else if (const RBX::Reflection::EnumDescriptor* e =
		             dynamic_cast<const RBX::Reflection::EnumDescriptor*>(descriptor))
			memberView->showEnum(e);
	}
	if (declarationView)
		declarationView->showDescriptor(descriptor);
	*result = 0;
}

// Fills the tree with all classes and enums and sorts it.
void CClassTreeView::OnInitialUpdate()
{
	CXTTreeView::OnInitialUpdate();
	boost::recursive_mutex::scoped_lock lock(RBX::Reflection::sync());
	addClass(&RBX::Reflection::ClassDescriptor::rootDescriptor());
	std::for_each(RBX::Reflection::EnumDescriptor::enumsBegin(), RBX::Reflection::EnumDescriptor::enumsEnd(),
	    boost::bind(&CClassTreeView::addEnum, this, _1));
	TVSORTCB sort;
	sort.hParent = TVI_ROOT;
	sort.lpfnCompare = compareItems;
	GetTreeCtrl().SortChildrenCB(&sort);
}

// Adds an enum node.
void CClassTreeView::addEnum(const RBX::Reflection::EnumDescriptor* descriptor)
{
	CString text;
	text.Format("%s", descriptor->name.c_str());
	LPCTSTR label = text;
	HTREEITEM item =
	    GetTreeCtrl().InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, label, 9, 9, 0, 0, 0, TVI_ROOT, TVI_LAST);
	GetTreeCtrl().SetItem(item, TVIF_PARAM, NULL, 0, 0, 0, 0, (LPARAM)descriptor);
}

// Gives the sort rank of each descriptor kind.
static int rank(const RBX::Reflection::Descriptor* descriptor)
{
	if (dynamic_cast<const RBX::Reflection::EnumDescriptor::Item*>(descriptor))
		return 5;
	if (dynamic_cast<const RBX::Reflection::EnumDescriptor*>(descriptor))
		return 4;
	if (dynamic_cast<const RBX::Reflection::SignalDescriptor*>(descriptor))
		return 3;
	if (dynamic_cast<const RBX::Reflection::PropertyDescriptor*>(descriptor))
		return 2;
	if (dynamic_cast<const RBX::Reflection::FunctionDescriptor*>(descriptor))
		return 1;
	if (dynamic_cast<const RBX::Reflection::ClassDescriptor*>(descriptor))
		return 0;
	return 100;
}

// Sorts tree items by kind and then by name.
int CALLBACK CClassTreeView::compareItems(LPARAM item1, LPARAM item2, LPARAM)
{
	const RBX::Reflection::Descriptor* first = reinterpret_cast<const RBX::Reflection::Descriptor*>(item1);
	const RBX::Reflection::Descriptor* second = reinterpret_cast<const RBX::Reflection::Descriptor*>(item2);
	int firstRank = rank(first);
	int secondRank = rank(second);
	if (firstRank != secondRank)
		return firstRank - secondRank;
	return strcmp(first->name.c_str(), second->name.c_str());
}

// Adds a class and its subclasses, hiding items the authoring settings exclude.
void CClassTreeView::addClass(const RBX::Reflection::ClassDescriptor* descriptor)
{
	RBX::Reflection::Metadata::Class* metadata = RBX::Metadata::Reflection::singleton()->lookup(*descriptor, false);
	bool show = true;
	if (metadata)
	{
		AuthoringSettings& settings = AuthoringSettings::singleton();
		show = (!metadata->deprecated || settings.showDepricatedObjects) &&
		       (!metadata->preliminary || settings.showPreliminaryObjects) && metadata->browsable;
	}
	if (show)
	{
		HTREEITEM item = GetTreeCtrl().InsertItem(
		    TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, descriptor->name.c_str(), 3, 3, 0, 0, 0, TVI_ROOT, TVI_LAST);
		GetTreeCtrl().SetItem(item, TVIF_PARAM, NULL, 0, 0, 0, 0, (LPARAM)descriptor);
		setItemStyle(item, metadata);
	}
	std::for_each(descriptor->derivedClasses_begin(), descriptor->derivedClasses_end(),
	    boost::bind(&CClassTreeView::addClass, this, _1));
}

IMPLEMENT_DYNCREATE(CMemberTreeView, CXTTreeView)

BEGIN_MESSAGE_MAP(CMemberTreeView, CXTTreeView)
ON_WM_CREATE()
ON_NOTIFY_REFLECT(TVN_SELCHANGED, OnSelChanged)
END_MESSAGE_MAP()

CMemberTreeView::CMemberTreeView() : showInherited(true), current(NULL) {}

CMemberTreeView::~CMemberTreeView() {}

void CMemberTreeView::OnInitialUpdate()
{
	CXTTreeView::OnInitialUpdate();
}

// Sets up the member tree's icons.
int CMemberTreeView::OnCreate(LPCREATESTRUCT cs)
{
	if (CXTTreeView::OnCreate(cs) == -1)
		return -1;
	if (!createImageList(images, IDB_BROWSERIMAGES))
		return -1;
	GetTreeCtrl().SetImageList(&images, TVSIL_NORMAL);
	return 0;
}

// Shows the declaration of the selected member.
void CMemberTreeView::OnSelChanged(NMHDR* nm, LRESULT* result)
{
	if (declarationView)
		declarationView->showDescriptor(
		    reinterpret_cast<const RBX::Reflection::Descriptor*>(reinterpret_cast<NMTREEVIEW*>(nm)->itemNew.lParam));
	*result = 0;
}

// Adds an enum value node.
void CMemberTreeView::addEnumItem(const RBX::Reflection::Descriptor* item)
{
	HTREEITEM handle = GetTreeCtrl().InsertItem(
	    TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, item->name.c_str(), 10, 10, 0, 0, 0, TVI_ROOT, TVI_LAST);
	GetTreeCtrl().SetItem(handle, TVIF_PARAM, NULL, 0, 0, 0, 0, (LPARAM)item);
}

// Lists an enum's values.
void CMemberTreeView::showEnum(const RBX::Reflection::EnumDescriptor* descriptor)
{
	GetTreeCtrl().DeleteAllItems();
	current = descriptor;
	boost::recursive_mutex::scoped_lock lock(RBX::Reflection::sync());
	std::for_each(descriptor->begin(), descriptor->end(), boost::bind(&CMemberTreeView::addEnumItem, this, _1));
	TVSORTCB sort;
	sort.hParent = TVI_ROOT;
	sort.lpfnCompare = CClassTreeView::compareItems;
	GetTreeCtrl().SortChildrenCB(&sort);
}

// Adds a property node if it passes the visibility filters.
void CMemberTreeView::addProperty(const RBX::Reflection::PropertyDescriptor* descriptor)
{
	if (!showInherited && &descriptor->owner != current)
		return;
	RBX::Reflection::Metadata::Member* metadata = RBX::Metadata::Reflection::singleton()->lookup(*descriptor);
	if (metadata)
	{
		AuthoringSettings& settings = AuthoringSettings::singleton();
		if (metadata->deprecated && !settings.showDepricatedObjects)
			return;
		if (metadata->preliminary && !settings.showPreliminaryObjects)
			return;
		if (!metadata->browsable)
			return;
	}
	// INFERRED: inline bIsPublic test (bit 0 of the byte at descriptor + 0x10).
	if (!(reinterpret_cast<const unsigned char*>(descriptor)[0x10] & 1))
		return;
	HTREEITEM item = GetTreeCtrl().InsertItem(
	    TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, descriptor->name.c_str(), 6, 6, 0, 0, 0, TVI_ROOT, TVI_LAST);
	GetTreeCtrl().SetItem(item, TVIF_PARAM, NULL, 0, 0, 0, 0, (LPARAM)descriptor);
	setItemStyle(item, metadata);
}

// Adds an event node if it passes the visibility filters.
void CMemberTreeView::addSignal(const RBX::Reflection::SignalDescriptor* descriptor)
{
	if (!showInherited && &descriptor->owner != current)
		return;
	RBX::Reflection::Metadata::Member* metadata = RBX::Metadata::Reflection::singleton()->lookup(*descriptor);
	if (metadata)
	{
		AuthoringSettings& settings = AuthoringSettings::singleton();
		if (metadata->deprecated && !settings.showDepricatedObjects)
			return;
		if (metadata->preliminary && !settings.showPreliminaryObjects)
			return;
		if (!metadata->browsable)
			return;
	}
	HTREEITEM item = GetTreeCtrl().InsertItem(
	    TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, descriptor->name.c_str(), 8, 8, 0, 0, 0, TVI_ROOT, TVI_LAST);
	GetTreeCtrl().SetItem(item, TVIF_PARAM, NULL, 0, 0, 0, 0, (LPARAM)descriptor);
	setItemStyle(item, metadata);
}

// Appends an argument name to a comma-separated list.
static void appendArgumentName(int& count, std::string& text,
    const RBX::Reflection::SignatureDescriptor::Item& argument)
{
	if (count > 0)
		text += ", ";
	text += argument.name->c_str();
	++count;
}

// Adds a function node with its argument names, if visible.
void CMemberTreeView::addFunction(const RBX::Reflection::FunctionDescriptor* descriptor)
{
	if (!showInherited && &descriptor->owner != current)
		return;
	RBX::Reflection::Metadata::Member* metadata = RBX::Metadata::Reflection::singleton()->lookup(*descriptor);
	if (metadata)
	{
		AuthoringSettings& settings = AuthoringSettings::singleton();
		if (metadata->deprecated && !settings.showDepricatedObjects)
			return;
		if (metadata->preliminary && !settings.showPreliminaryObjects)
			return;
		if (!metadata->browsable)
			return;
	}
	std::string text(descriptor->name.toString());
	text += "(";
	int count = 0;
	std::for_each(descriptor->getSignature().arguments.begin(), descriptor->getSignature().arguments.end(),
	    boost::bind(&appendArgumentName, boost::ref(count), boost::ref(text), _1));
	text += ")";
	int image = (descriptor->security != RBX::Reflection::FunctionDescriptor::NeedTrustedCaller) + 4;
	LPCTSTR label = text.c_str();
	HTREEITEM item = GetTreeCtrl().InsertItem(
	    TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, label, image, image, 0, 0, 0, TVI_ROOT, TVI_LAST);
	GetTreeCtrl().SetItem(item, TVIF_PARAM, NULL, 0, 0, 0, 0, (LPARAM)descriptor);
	setItemStyle(item, metadata);
}

// Lists a class's properties, functions and events.
void CMemberTreeView::showClass(const RBX::Reflection::ClassDescriptor* descriptor)
{
	using namespace RBX::Reflection;
	GetTreeCtrl().DeleteAllItems();
	current = descriptor;
	boost::recursive_mutex::scoped_lock lock(sync());
	std::for_each(descriptor->MemberDescriptorContainer<PropertyDescriptor>::descriptors_begin(),
	    descriptor->MemberDescriptorContainer<PropertyDescriptor>::descriptors_end(),
	    boost::bind(&CMemberTreeView::addProperty, this, _1));
	std::for_each(descriptor->MemberDescriptorContainer<FunctionDescriptor>::descriptors_begin(),
	    descriptor->MemberDescriptorContainer<FunctionDescriptor>::descriptors_end(),
	    boost::bind(&CMemberTreeView::addFunction, this, _1));
	std::for_each(descriptor->MemberDescriptorContainer<SignalDescriptor>::descriptors_begin(),
	    descriptor->MemberDescriptorContainer<SignalDescriptor>::descriptors_end(),
	    boost::bind(&CMemberTreeView::addSignal, this, _1));
	TVSORTCB sort;
	sort.hParent = TVI_ROOT;
	sort.lpfnCompare = CClassTreeView::compareItems;
	GetTreeCtrl().SortChildrenCB(&sort);
}

// Loads the class icon strip.
CClassImages::CClassImages()
{
	BOOL alpha = FALSE;
	HBITMAP handle = CXTPImageManagerIcon::LoadBitmapFromResource(MAKEINTRESOURCE(IDB_CLASSIMAGES), &alpha);
	CBitmap bitmap;
	bitmap.Attach(handle);
	if (alpha)
	{
		if (!Create(16, 16, ILC_COLOR32, 0, 0))
			throw std::runtime_error("Unable to create CClassImages");
		if (Add(&bitmap, &bitmap) == -1)
			throw std::runtime_error("Unable to add IDB_CLASSIMAGES");
	}
	else
	{
		if (!Create(16, 16, 0xff, 0, 0))
			throw std::runtime_error("Unable to create CClassImages");
		if (Add(&bitmap, RGB(255, 0, 255)) == -1)
			throw std::runtime_error("Unable to add IDB_CLASSIMAGES");
	}
}

CClassImages::~CClassImages() {}

IMPLEMENT_DYNAMIC(CRobloxReportView, CXTPReportView)

BEGIN_MESSAGE_MAP(CRobloxReportView, CXTPReportView)
ON_WM_CREATE()
ON_WM_TIMER()
END_MESSAGE_MAP()

CRobloxReportView::CRobloxReportView() : timer(0) {}

CRobloxReportView::~CRobloxReportView()
{
	setDataModel(boost::shared_ptr<RBX::DataModel>());
}

// Switches the stats view to a new data model, moving listeners and rebuilding records.
void CRobloxReportView::setDataModel(boost::shared_ptr<RBX::DataModel> dataModel)
{
	if (dataModel == this->dataModel)
		return;

	if (this->dataModel)
	{
		RBX::DataModel::Lock lock(this->dataModel);
		RBX::ServiceProvider::find<RBX::RunService>(this->dataModel.get());
		RBX::Notifier<RBX::Instance, RBX::ChildAdded>::disconnect(
		    stats, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
		RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::disconnect(
		    stats, static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
		RBX::MarshaledListener<RBX::Instance, RBX::ChildAdded>::detach();
		RBX::MarshaledListener<RBX::Instance, RBX::ChildRemoved>::detach();
		GetReportCtrl().GetRecords()->RemoveAll();
	}
	GetReportCtrl().Populate();

	stats.reset();
	this->dataModel = dataModel;

	if (this->dataModel)
	{
		RBX::DataModel::Lock lock(dataModel);
		stats = shared_from(RBX::ServiceProvider::create<RBX::Stats::StatsService>(this->dataModel.get()));
		timer = SetTimer(1, 333, NULL);
		RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::connect(
		    stats, static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
		RBX::Notifier<RBX::Instance, RBX::ChildAdded>::connect(
		    stats, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
		RBX::ServiceProvider::create<RBX::RunService>(this->dataModel.get());
	}
	else if (m_hWnd)
	{
		KillTimer(timer);
	}
}

// Two read-only columns ("Name" tree column, "Value"), no group-by box.
int CRobloxReportView::OnCreate(LPCREATESTRUCT cs)
{
	if (CXTPReportView::OnCreate(cs) == -1)
		return -1;
	CXTPReportControl& control = GetReportCtrl();
	control.ShowGroupBy(FALSE);
	control.GetReportHeader()->AllowColumnSort(FALSE);
	control.GetReportHeader()->AllowColumnRemove(FALSE);
	control.GetReportHeader()->SetAutoColumnSizing(TRUE);
	CXTPReportColumn* name = control.AddColumn(new CXTPReportColumn(0, _T("Name"), 200));
	name->SetTreeColumn(TRUE);
	name->SetEditable(FALSE);
	CXTPReportColumn* value = control.AddColumn(new CXTPReportColumn(1, _T("Value"), 200));
	value->SetEditable(FALSE);
	return 0;
}

void CRobloxReportView::OnTimer(UINT_PTR id)
{
	updateStats();
	CXTPReportView::OnTimer(id);
}

// Attaches the view to the document's data model on first update.
void CRobloxReportView::OnInitialUpdate()
{
	CXTPReportView::OnInitialUpdate();
	CRobloxDoc* document = static_cast<CRobloxDoc*>(m_pDocument);
	if (document)
		setDataModel(document->getDataModel());
	else
		setDataModel(boost::shared_ptr<RBX::DataModel>());
}

// Adds a grid row when a stats item is added.
void CRobloxReportView::onMarshaledEvent(const RBX::Instance* source, RBX::ChildAdded event)
{
	CXTPReportControl& control = GetReportCtrl();
	boost::shared_ptr<RBX::Stats::Item> item = boost::dynamic_pointer_cast<RBX::Stats::Item>(event.child);
	if (!item)
		return;
	CStatsItemRecord* record = new CStatsItemRecord(item, dataModel);
	record->SetExpanded(TRUE);
	control.AddRecord(record);
}

// File-local helpers: timestamp formatter and wall-clock seconds.
CString f(bool includeDate);
double getLocalTimeOfDay();

// INFERRED: benchmark log statics.
static bool benchmarkEnabled = false;
static double benchmarkStart = -1.0;
static float benchmarkInterval = 60.0f;
static FILE* benchmarkFile = NULL;

// Refreshes the grid and records benchmark output at intervals.
void CRobloxReportView::updateStats()
{
	RBX::DataModel::Lock lock(dataModel);
	GetReportCtrl().Populate();
	GetReportCtrl().RedrawControl();
	if (benchmarkEnabled)
	{
		if (benchmarkStart < 0)
			benchmarkStart = getLocalTimeOfDay();
		else if (getLocalTimeOfDay() - benchmarkStart > benchmarkInterval * 1.01)
		{
			if (!benchmarkFile)
			{
				CString name = "c:\\roblox_bench_" + f(false) + ".txt";
				benchmarkFile = fopen(name, "wt");
				if (!benchmarkFile)
					throw std::exception("Cannot open benchmark file " + name);
			}
			CXTPReportRecords* records = GetReportCtrl().GetRecords();
			fprintf(benchmarkFile, "WallTime = %s\n", f(false));
			logRecords(records, "");
			fflush(benchmarkFile);
		}
	}
}

// Recursively logs each stats record's name and value with indentation.
// INFERRED name: logRecords.
void CRobloxReportView::logRecords(CXTPReportRecords* records, CString indent)
{
	for (int i = 0; i < records->GetCount(); ++i)
	{
		CXTPReportRecord* record = records->GetAt(i);
		CStatsItemRecord::CNameItem* name;
		CStatsItemRecord::CValueItem* value;
		for (int j = 0; j < record->GetItemCount(); ++j)
		{
			CXTPReportRecordItem* item = record->GetItem(j);
			if (dynamic_cast<CStatsItemRecord::CNameItem*>(item))
				name = dynamic_cast<CStatsItemRecord::CNameItem*>(item);
			if (dynamic_cast<CStatsItemRecord::CValueItem*>(item))
				value = dynamic_cast<CStatsItemRecord::CValueItem*>(item);
		}
		if (value->GetCaption(NULL) != "" && name->GetCaption(NULL) != "Render" && name->GetCaption(NULL) != "Sound")
		{
			CString line = indent + name->GetCaption(NULL) + " = " + value->GetCaption(NULL) + "\n";
			fprintf(benchmarkFile, "%s", (LPCSTR)line);
		}
		if (name->GetCaption(NULL) != "Render" && name->GetCaption(NULL) != "Sound")
		{
			if (CXTPReportRecords* children = record->GetChilds())
				logRecords(children, indent + name->GetCaption(NULL) + "::");
		}
	}
}

// Removes the row for a deleted stats item.
void CRobloxReportView::onMarshaledEvent(const RBX::Instance*, RBX::ChildRemoved event)
{
	CXTPReportRecords* records = GetReportCtrl().GetRecords();
	for (int i = records->GetCount() - 1; i >= 0; --i)
	{
		if (static_cast<CStatsItemRecord*>(records->GetAt(i))->getItem() == event.child.get())
		{
			records->RemoveAt(i);
			break;
		}
	}
}

// Builds a timestamp string, optionally including the date.
CString f(bool includeDate)
{
	SYSTEMTIME time;
	char buffer[256];
	GetLocalTime(&time);
	CString result;
	if (includeDate)
	{
		sprintf(buffer, "%02u.%02u.%u", static_cast<unsigned>(time.wDay), static_cast<unsigned>(time.wMonth), static_cast<unsigned>(time.wYear));
		result = result + buffer;
	}
	sprintf(buffer, "%02u_%02u_%03u", static_cast<unsigned>(time.wHour), static_cast<unsigned>(time.wMinute), static_cast<unsigned>(time.wMilliseconds));
	result = result + buffer;
	return result;
}

MutexRef::MutexRef(boost::shared_ptr<RBX::DataModel> dataModel) : dataModel(dataModel) {}

// Creates a row for a stats item and listens for its children.
CRobloxReportView::CStatsItemRecord::CStatsItemRecord(
    boost::shared_ptr<RBX::Stats::Item> item, boost::shared_ptr<RBX::DataModel> dataModel)
    : MutexRef(dataModel),
      item(item)
{
	AddItem(new CNameItem(item.get(), dataModel));
	AddItem(new CValueItem(item.get(), dataModel));
	RBX::DataModel::Lock lock(dataModel);
	RBX::Notifier<RBX::Instance, RBX::ChildAdded>::connect(
	    item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
	RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::connect(
	    item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
}

CRobloxReportView::CStatsItemRecord::CNameItem::CNameItem(
    RBX::Stats::Item* item, boost::shared_ptr<RBX::DataModel> dataModel)
    : MutexRef(dataModel),
      item(item)
{
}

CRobloxReportView::CStatsItemRecord::CValueItem::CValueItem(
    RBX::Stats::Item* item, boost::shared_ptr<RBX::DataModel> dataModel)
    : MutexRef(dataModel),
      item(item)
{
}

// Adds a child row for a new child item.
void CRobloxReportView::CStatsItemRecord::onMarshaledEvent(const RBX::Instance*, RBX::ChildAdded event)
{
	boost::shared_ptr<RBX::Stats::Item> child = boost::shared_dynamic_cast<RBX::Stats::Item>(event.child);
	if (child)
		GetChilds()->Add(new CStatsItemRecord(child, dataModel));
}

// Removes the child row for a removed item.
void CRobloxReportView::CStatsItemRecord::onMarshaledEvent(const RBX::Instance*, RBX::ChildRemoved event)
{
	for (int i = GetChilds()->GetCount() - 1; i >= 0; --i)
	{
		if (static_cast<CStatsItemRecord*>(GetChilds()->GetAt(i))->getItem() == event.child.get())
		{
			GetChilds()->RemoveAt(i);
			break;
		}
	}
}

// Stops listening to the item.
CRobloxReportView::CStatsItemRecord::~CStatsItemRecord()
{
	RBX::DataModel::Lock lock(dataModel);
	RBX::Notifier<RBX::Instance, RBX::ChildAdded>::disconnect(
	    item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
	RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::disconnect(
	    item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
}

CString CRobloxReportView::CStatsItemRecord::CNameItem::GetCaption(CXTPReportColumn*)
{
	RBX::DataModel::Lock lock(dataModel);
	return CString(item->getName().c_str());
}

CString CRobloxReportView::CStatsItemRecord::CValueItem::GetCaption(CXTPReportColumn*)
{
	RBX::DataModel::Lock lock(dataModel);
	return CString(item->getStringValue().c_str());
}

#pragma float_control(precise, on, push)

// INFERRED: RBX::ServiceProvider::newIndex() is a static member (SAIXZ, no this), so a plain cdecl extern stands in for
// it.

#pragma float_control(pop)

IMPLEMENT_DYNCREATE(CRobloxReportDocView, CRobloxReportView)

// Marks this document active or inactive.
void CRobloxReportDocView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	CXTPReportView::OnActivateView(bActivate, pActivateView, pDeactiveView);
	if (bActivate)
		setActiveDocument(true, static_cast<CRobloxDoc*>(m_pDocument));
	else if (pActivateView != pDeactiveView)
		setActiveDocument(false, static_cast<CRobloxDoc*>(m_pDocument));
}

IMPLEMENT_DYNCREATE(CRobloxReportPaneView, CRobloxReportView)

BEGIN_MESSAGE_MAP(CRobloxReportPaneView, CRobloxReportView)
END_MESSAGE_MAP()

CRobloxReportPaneView::CRobloxReportPaneView() {}

// Binds the view to the document's data model.
void CRobloxReportPaneView::OnInitialUpdate()
{
	CXTPReportView::OnInitialUpdate();
	CRobloxDoc* document = static_cast<CRobloxDoc*>(m_pDocument);
	if (document)
		setDataModel(document->getDataModel());
	else
		setDataModel(boost::shared_ptr<RBX::DataModel>());
	ActiveDocView* view = this;
	view->update(activeDocDataModel, boost::shared_ptr<RBX::DataModel>());
}

void CRobloxReportPaneView::update(boost::shared_ptr<RBX::DataModel> current, boost::shared_ptr<RBX::DataModel>)
{
	setDataModel(current);
}

HRESULT __cdecl checkDialogUrl(const char* url);
bool __cdecl isAdSyndicator(const char* url);

IMPLEMENT_DYNAMIC(CSecureHtmlView, CHtmlView)

CSecureHtmlView::CSecureHtmlView()
{
	restrictDownloads = false;
}

CSecureHtmlView::~CSecureHtmlView() {}

// Restricts what the browser may download or run when the secure flag is set.
BOOL CSecureHtmlView::OnAmbientProperty(COleControlSite* site, DISPID dispid, VARIANT* var)
{
	if (dispid != DISPID_AMBIENT_DLCONTROL)
		return CHtmlView::OnAmbientProperty(site, dispid, var);
	if (restrictDownloads)
	{
		var->vt = VT_I4;
		var->lVal = DLCTL_DLIMAGES | DLCTL_VIDEOS | DLCTL_NO_JAVA | DLCTL_NO_RUNACTIVEXCTLS | DLCTL_NO_DLACTIVEXCTLS |
		            DLCTL_NO_FRAMEDOWNLOAD;
		return TRUE;
	}
	return CHtmlView::OnAmbientProperty(site, dispid, var);
}

// Registers the window class and clipping styles.
BOOL CSecureHtmlView::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.lpszClass = AfxRegisterWndClass(CS_DBLCLKS, ::LoadCursor(NULL, IDC_ARROW), NULL, NULL);
	cs.style |= WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
	return CHtmlView::PreCreateWindow(cs);
}

// Cancels navigation to untrusted top-level URLs.
void CSecureHtmlView::OnBeforeNavigate2(
    LPCTSTR url, DWORD flags, LPCTSTR targetFrameName, CByteArray& postedData, LPCTSTR headers, BOOL* cancel)
{
	CHtmlView::OnBeforeNavigate2(url, flags, targetFrameName, postedData, headers, cancel);
	if (strlen(targetFrameName) == 0 && checkDialogUrl(url) != S_OK && !isAdSyndicator(url))
		*cancel = TRUE;
}

// True if the site reports the host as an ad syndicator.
bool isAdSyndicator(const char* address)
{
	ATL::CUrl parsed;
	parsed.CrackUrl(address);
	ATL::ATL_URL_SCHEME scheme = parsed.GetScheme();
	if (scheme != ATL::ATL_URL_SCHEME_FTP &&
	    (scheme <= ATL::ATL_URL_SCHEME_GOPHER || scheme > ATL::ATL_URL_SCHEME_HTTPS))
		return false;
	CString host(parsed.GetHostName());
	host.MakeLower();
	static std::string query = static_cast<LPCSTR>(applicationBaseUrl() + "/IDE/IsAdSyndicator.ashx?site=%s");
	RBX::Http request(G3D::format(query.c_str(), static_cast<LPCSTR>(host)).c_str());
	try
	{
		std::string result;
		request.get(result);
		return result == "true";
	}
	catch (...)
	{
		return false;
	}
}

const RBX::Name& tag_LDraw2RobloxMap = RBX::Name::declare("LDraw2RobloxMap", -1);
const RBX::Name& tag_schema_version = RBX::Name::declare("schema_version", -1);
const RBX::Name& tag_color_map = RBX::Name::declare("color_map", -1);
const RBX::Name& tag_color = RBX::Name::declare("color", -1);
const RBX::Name& tag_ldraw_code = RBX::Name::declare("ldraw_code", -1);
const RBX::Name& tag_roblox_code = RBX::Name::declare("roblox_code", -1);
const RBX::Name& tag_part_map = RBX::Name::declare("part_map", -1);
const RBX::Name& tag_part = RBX::Name::declare("part", -1);
const RBX::Name& tag_name = RBX::Name::declare("name", -1);
const RBX::Name& tag_description = RBX::Name::declare("description", -1);
const RBX::Name& tag_ldraw_filename = RBX::Name::declare("ldraw_filename", -1);
const RBX::Name& tag_mapping_fidelity = RBX::Name::declare("mapping_fidelity", -1);
const RBX::Name& tag_roblox_part = RBX::Name::declare("roblox_part", -1);
const RBX::Name& tag_shape = RBX::Name::declare("shape", -1);
const RBX::Name& tag_form_factor = RBX::Name::declare("form_factor", -1);
const RBX::Name& tag_size_vect3 = RBX::Name::declare("size_vect3", -1);
const RBX::Name& tag_y_offset = RBX::Name::declare("y_offset", -1);

namespace RBX
{
	namespace LDraw2Lua
	{
		// Parses the XML map file into version, color and part mappings.
		LDraw2RobloxMapRoot::LDraw2RobloxMapRoot(std::string filename) : path(filename)
		{
			std::ifstream input(path.c_str());
			TextXmlParser parser(input.rdbuf());
			std::auto_ptr<XmlElement> root = parser.parse();
			const XmlElement* item = root->findFirstChildByTag(tag_schema_version);
			if (item)
				item->getValue(version);
			item = root->findFirstChildByTag(tag_color_map);
			if (item)
			{
				const XmlElement* color = item->findFirstChildByTag(tag_color);
				std::string text;
				while (color)
				{
					int found = 0;
					color->findFirstChildByTag(tag_name);
					item = color->findFirstChildByTag(tag_ldraw_code);
					int ldraw = -1;
					if (item)
					{
						++found;
						item->getValue(text);
						ldraw = atoi(text.c_str());
					}
					item = color->findFirstChildByTag(tag_roblox_code);
					int roblox = -1;
					if (item)
					{
						++found;
						item->getValue(text);
						roblox = atoi(text.c_str());
					}
					if (found == 2)
					{
						LDraw2RobloxColorMap* entry = new LDraw2RobloxColorMap(ldraw, roblox);
						LDraw2RobloxColorMap* previous = findColor(entry->getLDrawCode());
						if (previous)
							delete previous;
						colors[entry->getLDrawCode()] = entry;
					}
					color = color->nextSibling();
				}
			}
			item = root->findFirstChildByTag(tag_part_map);
			if (item)
			{
				const XmlElement* part = item->findFirstChildByTag(tag_part);
				while (part)
				{
					int found = 0;
					item = part->findFirstChildByTag(tag_name);
					std::string name("");
					if (item)
					{
						++found;
						item->getValue(name);
					}
					item = part->findFirstChildByTag(tag_description);
					std::string description("");
					if (item)
					{
						++found;
						item->getValue(description);
					}
					item = part->findFirstChildByTag(tag_ldraw_filename);
					std::string ldrawFilename("");
					if (item)
					{
						++found;
						item->getValue(ldrawFilename);
					}
					item = part->findFirstChildByTag(tag_mapping_fidelity);
					std::string fidelityText("");
					int fidelity = 2;
					if (item)
					{
						++found;
						item->getValue(fidelityText);
						fidelity = readFidelity(fidelityText);
					}
					LDraw2RobloxPartMap* entry = new LDraw2RobloxPartMap(name, description, ldrawFilename, fidelity);
					const XmlElement* child = part->findFirstChildByTag(tag_roblox_part);
					if (child)
					{
						++found;
						while (child)
						{
							int fields = 0;
							item = child->findFirstChildByTag(tag_shape);
							std::string text("");
							int shape = 999;
							if (item)
							{
								++fields;
								item->getValue(text);
								shape = readShape(text);
							}
							item = child->findFirstChildByTag(tag_form_factor);
							text = "";
							int formFactor = 0;
							if (item)
							{
								++fields;
								item->getValue(text);
								formFactor = readFormFactor(text);
							}
							item = child->findFirstChildByTag(tag_size_vect3);
							std::string size("");
							if (item)
							{
								++fields;
								item->getValue(size);
							}
							item = child->findFirstChildByTag(tag_y_offset);
							std::string offset("");
							if (item)
							{
								++fields;
								item->getValue(offset);
							}
							if (fields == 4)
								entry->addPart(NativeRobloxPart(shape, formFactor, size, offset));
							child = child->nextSibling();
						}
					}
					if (found == 5)
						addPartMap(entry);
					part = part->nextSibling();
				}
			}
		}

		// Frees all color and part mappings.
		LDraw2RobloxMapRoot::~LDraw2RobloxMapRoot()
		{
			std::map<int, LDraw2RobloxColorMap*>::iterator color;
			for (color = colors.begin(); color != colors.end(); ++color)
				delete color->second;
			std::map<std::string, LDraw2RobloxPartMap*>::iterator part;
			for (part = parts.begin(); part != parts.end(); ++part)
				delete part->second;
		}

		// Frees the queued object writers.
		LuaWriter::~LuaWriter()
		{
			unsigned int count = items.size();
			for (unsigned int i = 0; i < count; ++i)
			{
				LuaObjectWriter* p = items.at(i);
				if (p)
					delete p;
			}
			items.erase(items.begin(), items.end());
		}

		// Writes Lua that creates a model in the workspace containing the converted parts.
		void LuaWriter::writeLua(std::ostream& out) const
		{
			if (items.size() > 0)
			{
				out << "-- " << "Get the current workspace" << "\n";
				out << "local w = game:service(\"Workspace\")" << "\n";
				out << "\n";
				out << "-- " << "Create a new model" << "\n";
				out << "m = Instance.new(\"Model\")" << "\n";
				out << "m.Name = \"" << name.c_str() << "\"" << "\n";
				out << "m.Parent = w" << "\n";
				out << "\n";
				size_t count = items.size();
				for (size_t i = 0; i < count; ++i)
					items.at(i)->writeLua(out, "m");
			}
		}
	}
}

// Compares two strings ignoring case.
int stringCompareNoCase(const std::string& left, const std::string& right)
{
	std::string::const_iterator a = left.begin();
	std::string::const_iterator b = right.begin();
	while (a != left.end() && b != right.end())
	{
		if (::toupper(*a) != ::toupper(*b))
			return ::toupper(*a) < ::toupper(*b) ? -1 : 1;
		++a;
		++b;
	}
	unsigned int leftSize = left.size(), rightSize = right.size();
	if (leftSize == rightSize)
		return 0;
	return leftSize < rightSize ? -1 : 1;
}

namespace RBX
{
	namespace LDraw2Lua
	{
		// Converts a fidelity name to its code.
		int LDraw2RobloxMapRoot::readFidelity(std::string value)
		{
			if (stringCompareNoCase(value, "exact") == 0)
				return 0;
			if (stringCompareNoCase(value, "close") == 0)
				return 1;
			return 2;
		}

		// Converts a shape name to its code.
		int LDraw2RobloxMapRoot::readShape(std::string value)
		{
			if (stringCompareNoCase(value, "ball") == 0)
				return 0;
			if (stringCompareNoCase(value, "block") == 0)
				return 1;
			if (stringCompareNoCase(value, "cylinder") == 0)
				return 2;
			return 999;
		}

		// Converts a form factor name to its code.
		int LDraw2RobloxMapRoot::readFormFactor(std::string value)
		{
			if (stringCompareNoCase(value, "symmetric") == 0)
				return 0;
			if (stringCompareNoCase(value, "brick") == 0)
				return 1;
			return 2;
		}

		LDraw2RobloxColorMap* LDraw2RobloxMapRoot::findColor(int color)
		{
			std::map<int, LDraw2RobloxColorMap*>::iterator it = colors.find(color);
			return it != colors.end() ? it->second : NULL;
		}

		int LDraw2RobloxMapRoot::mapColor(int color)
		{
			LDraw2RobloxColorMap* map = findColor(color);
			return map ? map->robloxCode : 1;
		}

		LDraw2RobloxPartMap* LDraw2RobloxMapRoot::findPart(const std::string& name)
		{
			std::map<std::string, LDraw2RobloxPartMap*>::iterator it = parts.find(name);
			return it != parts.end() ? it->second : NULL;
		}

		// Finds a part mapping by lowercased name.
		LDraw2RobloxPartMap* LDraw2RobloxMapRoot::findPartCaseInsensitive(const std::string& name)
		{
			std::string lower(name);
			std::transform(lower.begin(), lower.end(), lower.begin(), tolower);
			return findPart(lower);
		}

		// Stores a part mapping by lowercased filename, replacing any earlier one.
		void LDraw2RobloxMapRoot::addPartMap(LDraw2RobloxPartMap* part)
		{
			std::string filename = part->getFilename();
			std::transform(filename.begin(), filename.end(), filename.begin(), tolower);
			LDraw2RobloxPartMap* previous = findPart(filename);
			if (previous)
				delete previous;
			parts[filename] = part;
		}

		LuaWriter::LuaWriter(const char* value) : name(value) {}

		void LuaWriter::add(LuaObjectWriter* item)
		{
			LuaObjectWriter* copy = item;
			items.push_back(copy);
		}
	}
}

#include "CScriptEditor.h"
#include "script/Script.h"
#include "util/ContentProvider.h"
#include <boost/iostreams/copy.hpp>

namespace RBX
{
	// INFERRED: inline copies of the PropertyChanged argument.
	inline Reflection::Property::Property(const Property& other) : ConstProperty(other) {}

	inline PropertyChanged::PropertyChanged(const PropertyChanged& other)
	    : property(Reflection::Property(other.property.getDescriptor(), other.property.getInstance()))
	{
	}
}

#define WM_SCRIPT_RELOAD (WM_USER + 0x65)

IMPLEMENT_DYNCREATE(CScriptEditor, Scintilla::CScintillaView)

BEGIN_MESSAGE_MAP(CScriptEditor, Scintilla::CScintillaView)
ON_WM_CREATE()
ON_COMMAND(ID_SCRIPT_ADDMARKER, &CScriptEditor::OnAddBookmark)
ON_COMMAND(ID_SCRIPT_DELETEMARKER, &CScriptEditor::OnRemoveBookmark)
ON_UPDATE_COMMAND_UI(ID_SCRIPT_DELETEMARKER, &CScriptEditor::OnUpdateRemoveBookmark)
ON_COMMAND(ID_SCRIPT_NEXTMARKER, &CScriptEditor::OnNextBookmark)
ON_COMMAND(ID_SCRIPT_PREVIOUSMARKER, &CScriptEditor::OnPreviousBookmark)
ON_COMMAND(ID_SCRIPT_FOLDINGMARGIN, &CScriptEditor::OnToggleFoldMargin)
ON_COMMAND(ID_SCRIPT_SELECTIONMARGIN, &CScriptEditor::OnToggleSelectionMargin)
ON_UPDATE_COMMAND_UI(ID_SCRIPT_SELECTIONMARGIN, &CScriptEditor::OnUpdateToggleSelectionMargin)
ON_COMMAND(ID_SCRIPT_LINENUMBERS, &CScriptEditor::OnToggleLineNumbers)
ON_UPDATE_COMMAND_UI(ID_SCRIPT_LINENUMBERS, &CScriptEditor::OnUpdateToggleLineNumbers)
ON_UPDATE_COMMAND_UI(ID_SCRIPT_ADDMARKER, &CScriptEditor::OnUpdateAddBookmark)
ON_UPDATE_COMMAND_UI(ID_SCRIPT_FOLDINGMARGIN, &CScriptEditor::OnUpdateToggleFoldMargin)
ON_UPDATE_COMMAND_UI(ID_INDICATOR_LINE, &CScriptEditor::OnUpdateLine)
ON_UPDATE_COMMAND_UI(ID_INDICATOR_STYLE, &CScriptEditor::OnUpdateStyle)
ON_UPDATE_COMMAND_UI(ID_INDICATOR_FOLD, &CScriptEditor::OnUpdateFold)
ON_UPDATE_COMMAND_UI(ID_INDICATOR_OVR, &CScriptEditor::OnUpdateInsert)
ON_WM_ACTIVATE()
ON_MESSAGE(WM_SCRIPT_RELOAD, &CScriptEditor::OnReload)
END_MESSAGE_MAP()

int CScriptEditor::instanceCount;
HMODULE CScriptEditor::sciLexer;

CScriptEditor::CScriptEditor() : frame(NULL), loading(false), running(false), embedded(false) {}

CScriptEditor::~CScriptEditor()
{
	setScript(boost::shared_ptr<RBX::Script>());
}

BOOL CScriptEditor::PreCreateWindow(CREATESTRUCT& cs)
{
	return CScintillaView::PreCreateWindow(cs) != FALSE;
}

// Unloads the Scintilla DLL when the last editor closes.
void CScriptEditor::PostNcDestroy()
{
	if (--instanceCount == 0)
		FreeLibrary(sciLexer);
	CScintillaView::PostNcDestroy();
}

// Loads the Scintilla DLL for the first editor, then creates the view.
int CScriptEditor::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (instanceCount == 0)
	{
		sciLexer = LoadLibrary("SciLexer.dll");
		if (sciLexer == NULL)
			return -1;
	}
	++instanceCount;
	if (CScintillaView::OnCreate(lpCreateStruct) == -1)
		return -1;
	return 0;
}

// Hides any call tip when the window loses focus.
void CScriptEditor::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CScintillaView::OnActivate(nState, pWndOther, bMinimized);
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	if (nState == WA_INACTIVE && ctrl.CallTipActive())
		ctrl.CallTipCancel();
}

// Hides the call tip when the mouse moves on.
void CScriptEditor::OnDwellEnd(Scintilla::SCNotification*)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	if (ctrl.CallTipActive())
		ctrl.CallTipCancel();
}

void CScriptEditor::OnKillFocus()
{
	saveScript();
}

void CScriptEditor::OnUpdate(CView*, LPARAM lHint, CObject*)
{
	if (lHint == 1)
		setScript(static_cast<CScriptDoc*>(GetDocument())->script);
}

// Closes the editor when its script is removed from the tree.
void CScriptEditor::onEvent(const RBX::Instance*, RBX::AncestorChanged event)
{
	if (event.newParent == NULL)
	{
		setScript(boost::shared_ptr<RBX::Script>());
		::PostMessage(frame->m_hWnd, WM_CLOSE, 0, 0);
	}
}

void CScriptEditor::onMarshaledEvent(const RBX::RunService*, RBX::RunState state)
{
	running = state != RBX::RS_NORMAL;
	GetCtrl().SetReadOnly(running || !embedded);
}

// Binds the editor to a script, moving the change listeners.
void CScriptEditor::setScript(boost::shared_ptr<RBX::Script> value)
{
	if (script)
	{
		boost::recursive_mutex::scoped_lock lock(*mutex);
		RBX::Notifier<RBX::Instance, RBX::AncestorChanged>::disconnect(script, this);
		RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::disconnect(script, this);
		RBX::Notifier<RBX::RunService, RBX::RunState>::disconnect(runService, this);
		script.reset();
		runService.reset();
		mutex.reset();
	}
	if (value)
	{
		mutex = RBX::DataModel::getMutex(value.get());
		script = value;
		boost::recursive_mutex::scoped_lock lock(*mutex);
		runService = RBX::shared_from(RBX::ServiceProvider::find<RBX::RunService>(value.get()));
		RBX::Notifier<RBX::RunService, RBX::RunState>::connect(runService, this);
		RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::connect(script, this);
		RBX::Notifier<RBX::Instance, RBX::AncestorChanged>::connect(script, this);
	}
	if (m_hWnd)
		::PostMessage(m_hWnd, WM_SCRIPT_RELOAD, 0, 0);
}

// Reloads on source changes and updates the title on rename.
void CScriptEditor::onMarshaledEvent(const RBX::Instance*, RBX::PropertyChanged event)
{
	if (&event.getDescriptor() == &RBX::Script::prop_EmbeddedSourceCode)
		reload();
	else if (&event.getDescriptor() == &RBX::Instance::desc_Name)
		updateTitle();
}

// Bookmarks the current line.
void CScriptEditor::OnAddBookmark()
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int line = ctrl.LineFromPosition(position);
	ctrl.MarkerAdd(line, 0);
}

// Enables adding a bookmark when the line has none.
void CScriptEditor::OnUpdateAddBookmark(CCmdUI* pCmdUI)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int line = ctrl.LineFromPosition(position);
	int markers = ctrl.MarkerGet(line);
	pCmdUI->Enable((markers & 1) == 0);
}

// Removes the current line's bookmark.
void CScriptEditor::OnRemoveBookmark()
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int line = ctrl.LineFromPosition(position);
	ctrl.MarkerDelete(line, 0);
}

// Enables removing a bookmark when the line has one.
void CScriptEditor::OnUpdateRemoveBookmark(CCmdUI* pCmdUI)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int line = ctrl.LineFromPosition(position);
	int markers = ctrl.MarkerGet(line);
	pCmdUI->Enable(markers & 1);
}

// Jumps to the next bookmark or beeps.
void CScriptEditor::OnNextBookmark()
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int current = ctrl.LineFromPosition(position);
	int line = ctrl.MarkerNext(current + 1, 1);
	if (line >= 0)
		ctrl.GotoLine(line);
	else
		MessageBeep(MB_ICONHAND);
}

// Jumps to the previous bookmark or beeps.
void CScriptEditor::OnPreviousBookmark()
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int current = ctrl.LineFromPosition(position);
	int line = ctrl.MarkerPrevious(current - 1, 1);
	if (line >= 0)
		ctrl.GotoLine(line);
	else
		MessageBeep(MB_ICONHAND);
}

// Shows or hides the fold margin.
void CScriptEditor::OnToggleFoldMargin()
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	if (ctrl.GetMarginWidthN(2))
		ctrl.SetMarginWidthN(2, 0);
	else
		ctrl.SetMarginWidthN(2, 16);
}

void CScriptEditor::OnUpdateToggleFoldMargin(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(GetCtrl().GetMarginWidthN(2) != 0);
}

// Shows or hides the selection margin.
void CScriptEditor::OnToggleSelectionMargin()
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	if (ctrl.GetMarginWidthN(1))
		ctrl.SetMarginWidthN(1, 0);
	else
		ctrl.SetMarginWidthN(1, 16);
}

void CScriptEditor::OnUpdateToggleSelectionMargin(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(GetCtrl().GetMarginWidthN(1) != 0);
}

// Shows or hides line numbers.
void CScriptEditor::OnToggleLineNumbers()
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	if (ctrl.GetMarginWidthN(0))
		ctrl.SetMarginWidthN(0, 0);
	else
		ctrl.SetMarginWidthN(0, 32);
}

void CScriptEditor::OnUpdateToggleLineNumbers(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(GetCtrl().GetMarginWidthN(0) != 0);
}

// Updates the overwrite mode indicator.
void CScriptEditor::OnUpdateInsert(CCmdUI* pCmdUI)
{
	CString text;
	if (GetCtrl().GetOvertype())
		text.LoadString(ID_INDICATOR_OVR);
	pCmdUI->SetText(text);
}

// Shows line, column and position in the status bar.
void CScriptEditor::OnUpdateLine(CCmdUI* pCmdUI)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int line = ctrl.LineFromPosition(position);
	int column = ctrl.GetColumn(position);
	CString text;
	text.Format(IDS_SCRIPT_LINEFORMAT, line, column, position);
	pCmdUI->SetText(text);
}

// Shows the current lexer style in the status bar.
void CScriptEditor::OnUpdateStyle(CCmdUI* pCmdUI)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int style = ctrl.GetStyleAt(position);
	CString text;
	text.Format(IDS_SCRIPT_STYLEFORMAT, style);
	pCmdUI->SetText(text);
}

// Shows the current fold level in the status bar.
void CScriptEditor::OnUpdateFold(CCmdUI* pCmdUI)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int line = ctrl.LineFromPosition(position);
	int level = (ctrl.GetFoldLevel(line) & SC_FOLDLEVELNUMBERMASK) - SC_FOLDLEVELBASE;
	CString text;
	text.Format(IDS_SCRIPT_FOLDFORMAT, level);
	pCmdUI->SetText(text);
}

// Sets the window title to the script's name.
void CScriptEditor::updateTitle()
{
	if (GetParentFrame())
	{
		if (!script)
			GetParentFrame()->SetWindowText("");
		else
			GetParentFrame()->SetWindowText(script->getName().c_str());
	}
}

// Updates the title and reloads the source.
LRESULT CScriptEditor::OnReload(WPARAM, LPARAM)
{
	updateTitle();
	reload();
	return 0;
}

// Configures the colors, size and font of one text style.
void CScriptEditor::SetAStyle(int style, COLORREF fore, COLORREF back, int size, const char* face)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	ctrl.StyleSetFore(style, fore);
	ctrl.StyleSetBack(style, back);
	if (size >= 1)
		ctrl.StyleSetSize(style, size);
	if (face)
		ctrl.StyleSetFont(style, face);
}

// Defines a margin marker and its colors.
void CScriptEditor::DefineMarker(int marker, int markerType, COLORREF fore, COLORREF back)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	ctrl.MarkerDefine(marker, markerType);
	ctrl.MarkerSetFore(marker, fore);
	ctrl.MarkerSetBack(marker, back);
}

// Sets up Lua highlighting, styles, margins and folding.
void CScriptEditor::OnInitialUpdate()
{
	CScintillaView::OnInitialUpdate();
	CFrameWnd* parentFrame = GetParentFrame();
	ENSURE(parentFrame != NULL);
	frame = parentFrame;

	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	ctrl.SetLexer(SCLEX_LUA);
	ctrl.SetKeyWords(0,
	    "and break do else elseif end false for function if in local nil not or repeat return then true until while");

	SetAStyle(STYLE_DEFAULT, RGB(0, 0, 0), RGB(0xff, 0xff, 0xff), 9, "Verdana");
	ctrl.StyleClearAll();
	SetAStyle(SCE_LUA_DEFAULT, RGB(0, 0, 0));
	SetAStyle(SCE_LUA_COMMENT, RGB(0, 0x80, 0));
	SetAStyle(SCE_LUA_COMMENTLINE, RGB(0, 0x80, 0));
	SetAStyle(SCE_LUA_COMMENTDOC, RGB(0, 0x80, 0));
	SetAStyle(SCE_LUA_NUMBER, RGB(0, 0x80, 0x80));
	SetAStyle(SCE_LUA_WORD, RGB(0, 0, 0x80));
	SetAStyle(SCE_LUA_WORD2, RGB(0, 0, 0x80));
	SetAStyle(SCE_LUA_WORD3, RGB(0, 0, 0x80));
	SetAStyle(SCE_LUA_WORD4, RGB(0, 0, 0x80));
	SetAStyle(SCE_LUA_WORD5, RGB(0, 0, 0x80));
	SetAStyle(SCE_LUA_WORD6, RGB(0, 0, 0x80));
	SetAStyle(SCE_LUA_WORD7, RGB(0, 0, 0x80));
	SetAStyle(SCE_LUA_WORD8, RGB(0, 0, 0x80));
	ctrl.StyleSetBold(SCE_LUA_WORD, 1);
	SetAStyle(SCE_LUA_STRING, RGB(0x80, 0, 0x80));
	SetAStyle(SCE_LUA_IDENTIFIER, RGB(0, 0, 0));
	SetAStyle(SCE_LUA_PREPROCESSOR, RGB(0x80, 0, 0));
	SetAStyle(SCE_LUA_OPERATOR, RGB(0x80, 0x80, 0));

	ctrl.SetMarginWidthN(2, 16);
	ctrl.SetMarginSensitiveN(2, TRUE);
	ctrl.SetMarginTypeN(2, SC_MARGIN_SYMBOL);
	ctrl.SetMarginMaskN(2, SC_MASK_FOLDERS);
	ctrl.SetProperty("fold", "1");

	DefineMarker(SC_MARKNUM_FOLDEROPEN, SC_MARK_MINUS, RGB(0xff, 0xff, 0xff), RGB(0, 0, 0xff));
	DefineMarker(SC_MARKNUM_FOLDER, SC_MARK_PLUS, RGB(0xff, 0xff, 0xff), RGB(0, 0, 0));
	DefineMarker(SC_MARKNUM_FOLDERSUB, SC_MARK_EMPTY, RGB(0xff, 0xff, 0xff), RGB(0, 0, 0));
	DefineMarker(SC_MARKNUM_FOLDERTAIL, SC_MARK_EMPTY, RGB(0xff, 0xff, 0xff), RGB(0, 0, 0));
	DefineMarker(SC_MARKNUM_FOLDEREND, SC_MARK_EMPTY, RGB(0xff, 0xff, 0xff), RGB(0, 0, 0));
	DefineMarker(SC_MARKNUM_FOLDEROPENMID, SC_MARK_EMPTY, RGB(0xff, 0xff, 0xff), RGB(0, 0, 0));
	DefineMarker(SC_MARKNUM_FOLDERMIDTAIL, SC_MARK_EMPTY, RGB(0xff, 0xff, 0xff), RGB(0, 0, 0));

	ctrl.AutoCSetSeparator(10);
	ctrl.SetMouseDwellTime(1000);
	ctrl.SetMarginWidthN(0, 32);
}

// Shows a demo autocomplete list after "scintilla is" is typed.
void CScriptEditor::OnCharAdded(Scintilla::SCNotification*)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long start = ctrl.GetSelectionStart();
	long end = ctrl.GetSelectionEnd();
	if (start == end && start > 12)
	{
		Scintilla::TextRange range;
		range.chrg.cpMin = start - 13;
		range.chrg.cpMax = end - 1;
		char text[14];
		range.lpstrText = text;
		ctrl.GetTextRange(&range);
		if (_stricmp(text, "scintilla is") == 0)
			ctrl.AutoCShow(0, "very cool\neasy to use\nway cool!!");
	}
}

// Shows a "PJ Naughter" call tip when the mouse rests on AUTHOR.
void CScriptEditor::OnDwellStart(Scintilla::SCNotification* pSCNotification)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	CWnd* focus = GetFocus();
	if (focus && focus->GetSafeHwnd() == ctrl.GetSafeHwnd())
	{
		Scintilla::TextRange range;
		range.chrg.cpMin = std::max(0, pSCNotification->position - 7);
		range.chrg.cpMax = std::min(pSCNotification->position + 7, ctrl.GetLength());
		char text[15];
		range.lpstrText = text;
		ctrl.GetTextRange(&range);
		_strupr(text);
		if (strstr(text, "AUTHOR "))
			ctrl.CallTipShow(pSCNotification->position, "PJ Naughter");
	}
}

// Writes modified editor text back to the script.
void CScriptEditor::saveScript()
{
	if (GetCtrl().GetModify() && !loading)
	{
		if (script)
		{
			boost::recursive_mutex::scoped_lock lock(*mutex);
			int length = GetCtrl().GetTextLength();
			CString text;
			GetCtrl().GetText(length + 1, text.GetBuffer(length + 1));
			text.ReleaseBuffer();
			std::string code(text);
			script->setEmbeddedCode(code);
		}
		GetCtrl().SetSavePoint();
	}
}

// Loads the script's embedded or linked source into the editor.
void CScriptEditor::reload()
{
	if (!m_hWnd)
		return;
	loading = true;
	if (script)
	{
		try
		{
			boost::recursive_mutex::scoped_lock lock(*mutex);
			embedded = script->getScriptId().toString().size() == 0;
			if (embedded)
			{
				GetCtrl().SetText(script->getEmbeddedCode().c_str());
			}
			else
			{
				std::auto_ptr<std::istream> input =
				    RBX::ServiceProvider::create<RBX::ContentProvider>(script.get())->getContent(script->getScriptId());
				std::ostringstream output;
				boost::iostreams::copy(*input, output, 4096);
				GetCtrl().SetText(output.str().c_str());
			}
			GetCtrl().SetReadOnly(running || !embedded);
		}
		catch (std::exception& e)
		{
			CString message;
			message.Format("An error occurred while getting the script\n\n%s", e.what());
			GetCtrl().SetText(message);
			GetCtrl().SetReadOnly(FALSE);
		}
	}
	else
	{
		GetCtrl().SetText("");
	}
	GetCtrl().SetSavePoint();
	loading = false;
}

// Forwards only source and name changes to the UI thread.
void CScriptEditor::marshal(const RBX::Instance* source, RBX::PropertyChanged event) throw()
{
	if (&event.getDescriptor() == &RBX::Script::prop_EmbeddedSourceCode)
		RBX::MarshaledListener<RBX::Instance, RBX::PropertyChanged>::marshal(source, event);
	else if (&event.getDescriptor() == &RBX::Instance::desc_Name)
		RBX::MarshaledListener<RBX::Instance, RBX::PropertyChanged>::marshal(source, event);
}

// CNullDoc::CNullDoc is inline in the original; CBrowserDoc.h declares it without a body, so it is supplied here.
inline CNullDoc::CNullDoc() {}

IMPLEMENT_DYNCREATE(CScriptDoc, CNullDoc)

namespace RBX
{
	boost::shared_ptr<boost::recursive_mutex> DataModel::getMutex() const
	{
		return mutex;
	}

	// Returns the lock mutex of the data model that contains an instance, or null.
	boost::shared_ptr<boost::recursive_mutex> __cdecl DataModel::getMutex(Instance* context)
	{
		if (!context)
			return boost::shared_ptr<boost::recursive_mutex>();

		Instance* root = context;
		if (context->getParent())
			root = context->getRootAncestor();

		DataModel* dataModel = dynamic_cast<DataModel*>(root);
		if (!dataModel)
			return boost::shared_ptr<boost::recursive_mutex>();

		return dataModel->getMutex();
	}
}

// Stores the script, sets the title and refreshes the view.
void CScriptDoc::setScript(boost::shared_ptr<RBX::Script> value)
{
	script = value;
	SetTitle(value->getName().c_str());
	UpdateAllViews(NULL, 1, NULL);
}
