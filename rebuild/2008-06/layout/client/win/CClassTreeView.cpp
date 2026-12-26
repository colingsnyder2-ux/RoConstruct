// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CClassTreeView.h"
#include "reflection/Metadata.h"
#include "AuthoringSettings.h"
#include "CClassImages.h"
#include <XTToolkitPro.h>
#include <stdexcept>

void CReflectionTreeView::setItemStyle(HTREEITEM item, const RBX::Reflection::Metadata::Item* metadata)
{
	if (!metadata)
		return;
	if (metadata->unknown_131)
	{
		CXTLogFont font;
		if (GetFont()->GetObject(sizeof(LOGFONT), &font))
		{
			font.lfStrikeOut = TRUE;
			SetItemFont(item, font);
		}
	}
	if (metadata->unknown_132)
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

static BOOL createImageList(CImageList& list, UINT id)
{
	if (!list.Create(16, 16, ILC_COLOR24 | ILC_MASK, 0, 1))
		return FALSE;
	CBitmap bitmap;
	bitmap.Attach(::LoadBitmap(AfxFindResourceHandle(MAKEINTRESOURCE(id), RT_BITMAP), MAKEINTRESOURCE(id)));
	list.Add(&bitmap, CXTPImageManager::GetBitmapMaskColor(bitmap, CPoint(0, 0)));
	return TRUE;
}

int CClassTreeView::OnCreate(LPCREATESTRUCT cs)
{
	if (CXTTreeView::OnCreate(cs) == -1)
		return -1;
	if (!createImageList(images, 0xc4))
		return -1;
	GetTreeCtrl().SetImageList(&images, TVSIL_NORMAL);
	return 0;
}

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

void CClassTreeView::addEnum(const RBX::Reflection::EnumDescriptor* descriptor)
{
	CString text;
	text.Format("%s", descriptor->name.c_str());
	LPCTSTR label = text;
	HTREEITEM item =
	    GetTreeCtrl().InsertItem(TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, label, 9, 9, 0, 0, 0, TVI_ROOT, TVI_LAST);
	GetTreeCtrl().SetItem(item, TVIF_PARAM, NULL, 0, 0, 0, 0, (LPARAM)descriptor);
}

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

void CClassTreeView::addClass(const RBX::Reflection::ClassDescriptor* descriptor)
{
	RBX::Reflection::Metadata::Class* metadata = RBX::Metadata::Reflection::singleton()->lookup(*descriptor, false);
	bool show = true;
	if (metadata)
	{
		AuthoringSettings& settings = AuthoringSettings::singleton();
		show = (!metadata->unknown_131 || settings.showDepricatedObjects) &&
		       (!metadata->unknown_132 || settings.showPreliminaryObjects) && metadata->unknown_130;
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

template class boost::_bi::value<CClassTreeView*>;
template class std::_Vector_const_iterator<RBX::Reflection::EnumDescriptor const*,
    std::allocator<RBX::Reflection::EnumDescriptor const*> >;
template class std::_Vector_iterator<RBX::Reflection::EnumDescriptor const*,
    std::allocator<RBX::Reflection::EnumDescriptor const*> >;
template class std::vector<RBX::Reflection::EnumDescriptor const*,
    std::allocator<RBX::Reflection::EnumDescriptor const*> >;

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

int CMemberTreeView::OnCreate(LPCREATESTRUCT cs)
{
	if (CXTTreeView::OnCreate(cs) == -1)
		return -1;
	if (!createImageList(images, 0xc4))
		return -1;
	GetTreeCtrl().SetImageList(&images, TVSIL_NORMAL);
	return 0;
}

void CMemberTreeView::OnSelChanged(NMHDR* nm, LRESULT* result)
{
	if (declarationView)
		declarationView->showDescriptor(
		    reinterpret_cast<const RBX::Reflection::Descriptor*>(reinterpret_cast<NMTREEVIEW*>(nm)->itemNew.lParam));
	*result = 0;
}

void CMemberTreeView::addEnumItem(const RBX::Reflection::Descriptor* item)
{
	HTREEITEM handle = GetTreeCtrl().InsertItem(
	    TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, item->name.c_str(), 10, 10, 0, 0, 0, TVI_ROOT, TVI_LAST);
	GetTreeCtrl().SetItem(handle, TVIF_PARAM, NULL, 0, 0, 0, 0, (LPARAM)item);
}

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

void CMemberTreeView::addProperty(const RBX::Reflection::PropertyDescriptor* descriptor)
{
	if (!showInherited && &descriptor->owner != current)
		return;
	RBX::Reflection::Metadata::Member* metadata = RBX::Metadata::Reflection::singleton()->lookup(*descriptor);
	if (metadata)
	{
		AuthoringSettings& settings = AuthoringSettings::singleton();
		if (metadata->unknown_131 && !settings.showDepricatedObjects)
			return;
		if (metadata->unknown_132 && !settings.showPreliminaryObjects)
			return;
		if (!metadata->unknown_130)
			return;
	}
	// INFERRED: inline bIsPublic test (bit 0 of the byte at descriptor + 0x10, 0043536d); see the comment above.
	if (!(reinterpret_cast<const unsigned char*>(descriptor)[0x10] & 1))
		return;
	HTREEITEM item = GetTreeCtrl().InsertItem(
	    TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, descriptor->name.c_str(), 6, 6, 0, 0, 0, TVI_ROOT, TVI_LAST);
	GetTreeCtrl().SetItem(item, TVIF_PARAM, NULL, 0, 0, 0, 0, (LPARAM)descriptor);
	setItemStyle(item, metadata);
}

void CMemberTreeView::addSignal(const RBX::Reflection::SignalDescriptor* descriptor)
{
	if (!showInherited && &descriptor->owner != current)
		return;
	RBX::Reflection::Metadata::Member* metadata = RBX::Metadata::Reflection::singleton()->lookup(*descriptor);
	if (metadata)
	{
		AuthoringSettings& settings = AuthoringSettings::singleton();
		if (metadata->unknown_131 && !settings.showDepricatedObjects)
			return;
		if (metadata->unknown_132 && !settings.showPreliminaryObjects)
			return;
		if (!metadata->unknown_130)
			return;
	}
	HTREEITEM item = GetTreeCtrl().InsertItem(
	    TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, descriptor->name.c_str(), 8, 8, 0, 0, 0, TVI_ROOT, TVI_LAST);
	GetTreeCtrl().SetItem(item, TVIF_PARAM, NULL, 0, 0, 0, 0, (LPARAM)descriptor);
	setItemStyle(item, metadata);
}

static void appendArgument(int& count, std::string& text, const RBX::Reflection::SignatureDescriptor::Item& argument)
{
	if (count > 0)
		text += ", ";
	text += argument.name->c_str();
	++count;
}

void CMemberTreeView::addFunction(const RBX::Reflection::FunctionDescriptor* descriptor)
{
	if (!showInherited && &descriptor->owner != current)
		return;
	RBX::Reflection::Metadata::Member* metadata = RBX::Metadata::Reflection::singleton()->lookup(*descriptor);
	if (metadata)
	{
		AuthoringSettings& settings = AuthoringSettings::singleton();
		if (metadata->unknown_131 && !settings.showDepricatedObjects)
			return;
		if (metadata->unknown_132 && !settings.showPreliminaryObjects)
			return;
		if (!metadata->unknown_130)
			return;
	}
	std::string text(descriptor->name.toString());
	text += "(";
	int count = 0;
	std::for_each(descriptor->getSignature().arguments.begin(), descriptor->getSignature().arguments.end(),
	    boost::bind(&appendArgument, boost::ref(count), boost::ref(text), _1));
	text += ")";
	int image = (descriptor->security != RBX::Reflection::FunctionDescriptor::NeedTrustedCaller) + 4;
	LPCTSTR label = text.c_str();
	HTREEITEM item = GetTreeCtrl().InsertItem(
	    TVIF_TEXT | TVIF_IMAGE | TVIF_SELECTEDIMAGE, label, image, image, 0, 0, 0, TVI_ROOT, TVI_LAST);
	GetTreeCtrl().SetItem(item, TVIF_PARAM, NULL, 0, 0, 0, 0, (LPARAM)descriptor);
	setItemStyle(item, metadata);
}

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

template class boost::_bi::value<CMemberTreeView*>;

CClassImages::CClassImages()
{
	BOOL alpha = FALSE;
	HBITMAP handle = CXTPImageManagerIcon::LoadBitmapFromResource(MAKEINTRESOURCE(133), &alpha);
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
