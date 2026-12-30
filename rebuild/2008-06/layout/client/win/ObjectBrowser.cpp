// ObjectBrowser.cpp
// Object Browser (CDeclarationView, CObjectBrowser, CClassTreeView, CMemberTreeView, CClassImages).
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/Metadata.h"
#include "RobloxResource.h"
#include "CObjectBrowser.h"
#include "AuthoringSettings.h"
#include "CClassImages.h"
#include "CRobloxReportView.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Stats.h"
#include "CRobloxDoc.h"
#include "v8tree/ServiceFind.h"
#include "CSecureHtmlView.h"
#include <mshtmdid.h>
#include <atlutil.h>
#include "util/Http.h"
#include "v8xml/XmlSerializer.h"
#include "util/LDrawEntities.h"
#include "CScriptEditor.h"
#include "script/Script.h"
#include "util/ContentProvider.h"
#include <boost/iostreams/copy.hpp>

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
