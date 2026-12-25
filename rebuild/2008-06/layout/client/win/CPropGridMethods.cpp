// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "PropertyGridItems2008.h"
#include "v8tree/PropertyChanged.h"
#include "v8datamodel/DataModel.h"
#include "script/Script.h"
#include "CRobloxApp.h"

namespace RBX
{
	inline DataModel::Lock::Lock(const DataModel* dataModel) : lock(0)
	{
		doLock(dataModel);
	}

	inline DataModel::Lock::Lock(boost::shared_ptr<const DataModel> dataModel) : lock(0)
	{
		doLock(dataModel.get());
	}

	inline void DataModel::Lock::doLock(const DataModel* dataModel)
	{
		if (dataModel)
		{
			mutex = dataModel->mutex;
			lock = new boost::recursive_mutex::scoped_lock(*mutex);
		}
	}

	inline DataModel::Lock::~Lock()
	{
		delete lock;
	}
}

BEGIN_MESSAGE_MAP(CPropGrid, CXTPPropertyGrid)
ON_WM_CREATE()
ON_MESSAGE(WM_USER + 101, OnUpdate)
END_MESSAGE_MAP()

int CPropGrid::OnCreate(LPCREATESTRUCT)
{
	if (Default() == -1)
		return -1;
	SetTheme((XTPPropertyGridPaintTheme)6);
	XTPImageManager()->InternalAddRef();
	SetImageManager(XTPImageManager());
	return 0;
}

CXTPPropertyGridItem* CPropGrid::getCategory(const RBX::Name& name)
{
	CXTPPropertyGridItem* category = FindItem(name.c_str());
	if (!category)
	{
		category = AddCategory(name.c_str());
		category->Expand();
	}
	return category;
}

void CPropGrid::rebuild(const RBX::Reflection::ClassDescriptor* descriptor)
{
	boost::recursive_mutex::scoped_lock lock(RBX::Reflection::sync());
	std::for_each(descriptor->derivedClasses_begin(), descriptor->derivedClasses_end(),
	    boost::bind(&CPropGrid::rebuild, this, _1));
	std::for_each(descriptor->RBX::Reflection::PropertyContainer::descriptors_begin(),
	    descriptor->RBX::Reflection::PropertyContainer::descriptors_end(),
	    boost::bind(&CPropGrid::addProperty, this, descriptor, _1));
}

void CPropGrid::onEvent(const RBX::Instance*, RBX::PropertyChanged event)
{
	boost::recursive_mutex::scoped_lock lock(mutex);
	if (!dirty)
	{
		std::map<const RBX::Reflection::PropertyDescriptor*, Item*>::const_iterator found =
		    propertyItems.find(&event.getDescriptor());
		if (found != propertyItems.end())
			pendingItems.insert(found->second);
		requestUpdate();
	}
}

void CPropGrid::removeInstance(boost::shared_ptr<RBX::Instance> instance)
{
	RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::disconnect(instance, this);
	groups.remove(instance.get());
}

LRESULT CPropGrid::OnUpdate(WPARAM, LPARAM)
{
	if (items.size() == 0)
	{
		CXTPPropertyGridUpdateContext context;
		BeginUpdate(context);
		rebuild(&RBX::Reflection::ClassDescriptor::rootDescriptor());
		EndUpdate(context);
	}
	std::vector<Item*> all;
	std::set<Item*> pending;
	{
		boost::recursive_mutex::scoped_lock lock(mutex);
		if (dirty)
		{
			all = items;
			dirty = false;
		}
		else
		{
			pending = pendingItems;
			pendingItems.clear();
		}
		posted = false;
	}
	{
		RBX::DataModel::Lock lock(dataModel);
		std::for_each(all.begin(), all.end(), std::bind2nd(std::mem_fun(&Item::update), &groups));
		std::for_each(pending.begin(), pending.end(), std::bind2nd(std::mem_fun(&Item::update), &groups));
	}
	for (int i = 0; i < GetCategories()->GetCount(); ++i)
	{
		CXTPPropertyGridItem* category = GetCategories()->GetAt(i);
		CXTPPropertyGridItems* children = category->GetChilds();
		bool hidden = true;
		for (int j = 0; j < children->GetCount(); ++j)
		{
			if (!children->GetAt(j)->IsHidden())
			{
				hidden = false;
				break;
			}
		}
		category->SetHidden(hidden);
	}
	Refresh();
	return 0;
}

CPropGrid::Item::Item(const RBX::Reflection::PropertyDescriptor* descriptor, CPropGrid* owner) : grid(owner)
{
	addClass(&descriptor->owner);
}

void CPropGrid::Item::addClass(const RBX::Reflection::ClassDescriptor* descriptor)
{
	classes.push_back(descriptor);
	std::for_each(
	    descriptor->derivedClasses_begin(), descriptor->derivedClasses_end(), boost::bind(&Item::addClass, this, _1));
}

template XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::XItem(
    const RBX::Reflection::TypedPropertyDescriptor<bool>*, CPropGrid*);
template XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::XItem(
    const RBX::Reflection::TypedPropertyDescriptor<float>*, CPropGrid*);
template XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::XItem(
    const RBX::Reflection::TypedPropertyDescriptor<int>*, CPropGrid*);
template XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >::XItem(
    const RBX::Reflection::TypedPropertyDescriptor<G3D::Color3>*, CPropGrid*);
template XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::XItem(
    const RBX::Reflection::PropertyDescriptor*, CPropGrid*);
template XItem<G3D::Vector3, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::XItem(
    const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>*, CPropGrid*);
template XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor>::XItem(
    const RBX::Reflection::EnumPropertyDescriptor*, CPropGrid*);
template XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::
    XItem(const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>*, CPropGrid*);
template XItem<RBX::TextureId, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> >::XItem(
    const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>*, CPropGrid*);

template<class T, class GridItem, class Descriptor>
T XItem<T, GridItem, Descriptor>::getValue(RBX::Instance* instance)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	return descriptor->getValue(instance);
}

template<>
int XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor>::getValue(RBX::Instance* instance)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	return descriptor->getEnumValue(instance);
}

template<>
std::string XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::getValue(
    RBX::Instance* instance)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	return descriptor->getStringValue(instance);
}

template<>
void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::writeValue(
    RBX::Instance* instance, const std::string& value)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setStringValue(instance, value);
}

template<class T, class GridItem, class Descriptor>
inline void XItem<T, GridItem, Descriptor>::update(RBX::SelectionGroup* group)
{
	T value;
	bool found = false;
	const RBX::SelectionGroup::iterator groupEnd = group->end();
	for (std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator it = classes.begin(), end = classes.end();
	    it != end; ++it)
	{
		const RBX::Reflection::ClassDescriptor* descriptor = *it;
		RBX::SelectionGroup::iterator instances = group->find(descriptor);
		if (instances == groupEnd)
			continue;
		for (std::vector<boost::shared_ptr<RBX::Instance> >::iterator i = instances->second.begin(),
		                                                              iend = instances->second.end();
		    i != iend; ++i)
		{
			if (!found)
			{
				value = getValue(i->get());
				displayValue(value);
			}
			else if (!equalValues(value, getValue(i->get())))
			{
				CXTPPropertyGridItem::SetValue("");
				SetHidden(FALSE);
				return;
			}
			found = true;
		}
	}
	SetHidden(!found);
}

template RBX::Soundscape::SoundId XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::getValue(RBX::Instance*);

template<>
void XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::update(RBX::SelectionGroup* group)
{
	RBX::Soundscape::SoundId value;
	bool found = false;
	const RBX::SelectionGroup::iterator groupEnd = group->end();
	for (std::vector<const RBX::Reflection::ClassDescriptor*>::iterator it = classes.begin(), end = classes.end();
	    it != end; ++it)
	{
		const RBX::Reflection::ClassDescriptor* descriptor = *it;
		RBX::SelectionGroup::iterator instances = group->find(descriptor);
		if (instances == groupEnd)
			continue;
		for (std::vector<boost::shared_ptr<RBX::Instance> >::iterator i = instances->second.begin(),
		                                                              iend = instances->second.end();
		    i != iend; ++i)
		{
			if (!found)
			{
				value = getValue(i->get());
				displayValue(value);
			}
			else if (!equalValues(value, getValue(i->get())))
			{
				CXTPPropertyGridItem::SetValue("");
				SetHidden(FALSE);
				return;
			}
			found = true;
		}
	}
	SetHidden(!found);
}

typedef boost::_bi::bind_t<RBX::Instance*, boost::_mfi::cmf0<RBX::Instance*, boost::shared_ptr<RBX::Instance> >,
    boost::_bi::list1<boost::arg<1> > >
    PropGridInstanceGetBind;
typedef std::vector<boost::shared_ptr<RBX::Instance> >::iterator PropGridInstanceIterator;

typedef XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor> PropGridStringItem;
typedef boost::_bi::value<PropGridStringItem*> PropGridStringItemValue;
typedef boost::_bi::list3<PropGridStringItemValue, PropGridInstanceGetBind, boost::_bi::value<std::string> >
    PropGridStringWriteList;
typedef boost::_bi::bind_t<void, boost::_mfi::mf2<void, PropGridStringItem, RBX::Instance*, const std::string&>,
    PropGridStringWriteList>
    PropGridStringWrite;
template boost::_bi::storage3<PropGridStringItemValue, PropGridInstanceGetBind,
    boost::_bi::value<std::string> >::storage3(PropGridStringItemValue, PropGridInstanceGetBind,
    boost::_bi::value<std::string>);
template PropGridStringWrite boost::bind<void, PropGridStringItem, RBX::Instance*, const std::string&,
    PropGridStringItem*, PropGridInstanceGetBind, std::string>(
    void (PropGridStringItem::*)(RBX::Instance*, const std::string&), PropGridStringItem*, PropGridInstanceGetBind,
    std::string);
template PropGridStringWrite std::for_each<PropGridInstanceIterator, PropGridStringWrite>(
    PropGridInstanceIterator, PropGridInstanceIterator, PropGridStringWrite);

typedef XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >
    PropGridSoundItem;
typedef boost::_bi::value<PropGridSoundItem*> PropGridSoundItemValue;
typedef boost::_bi::list3<PropGridSoundItemValue, PropGridInstanceGetBind, boost::_bi::value<RBX::Soundscape::SoundId> >
    PropGridSoundWriteList;
typedef boost::_bi::bind_t<void,
    boost::_mfi::mf2<void, PropGridSoundItem, RBX::Instance*, const RBX::Soundscape::SoundId&>, PropGridSoundWriteList>
    PropGridSoundWrite;
template boost::_bi::storage3<PropGridSoundItemValue, PropGridInstanceGetBind,
    boost::_bi::value<RBX::Soundscape::SoundId> >::storage3(PropGridSoundItemValue, PropGridInstanceGetBind,
    boost::_bi::value<RBX::Soundscape::SoundId>);
template PropGridSoundWrite boost::bind<void, PropGridSoundItem, RBX::Instance*, const RBX::Soundscape::SoundId&,
    PropGridSoundItem*, PropGridInstanceGetBind, RBX::Soundscape::SoundId>(
    void (PropGridSoundItem::*)(RBX::Instance*, const RBX::Soundscape::SoundId&), PropGridSoundItem*,
    PropGridInstanceGetBind, RBX::Soundscape::SoundId);
template PropGridSoundWrite std::for_each<PropGridInstanceIterator, PropGridSoundWrite>(
    PropGridInstanceIterator, PropGridInstanceIterator, PropGridSoundWrite);

typedef XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >
    PropGridColor3Item;
typedef boost::_bi::bind_t<void, boost::_mfi::mf2<void, PropGridColor3Item, RBX::Instance*, const G3D::Color3&>,
    boost::_bi::list3<boost::_bi::value<PropGridColor3Item*>, PropGridInstanceGetBind,
        boost::_bi::value<G3D::Color3> > >
    PropGridColor3Write;
template PropGridColor3Write std::for_each<PropGridInstanceIterator, PropGridColor3Write>(
    PropGridInstanceIterator, PropGridInstanceIterator, PropGridColor3Write);

template void CPropGrid::addItem(
    XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >*);
template void CPropGrid::addItem(XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor>*);
template void CPropGrid::addItem(XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >*);
template bool XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::getValue(
    RBX::Instance*);
template float XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::getValue(
    RBX::Instance*);
template int XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::getValue(RBX::Instance*);
template G3D::Vector3 XItem<G3D::Vector3, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::getValue(RBX::Instance*);
template void XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::update(
    RBX::SelectionGroup*);
template void XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::update(
    RBX::SelectionGroup*);
template void XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::update(
    RBX::SelectionGroup*);
template void XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor>::update(
    RBX::SelectionGroup*);
template void XItem<G3D::Color3, CXTPPropertyGridItemColor,
    RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >::update(RBX::SelectionGroup*);
template void XItem<G3D::Vector3, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::update(RBX::SelectionGroup*);
template void XItem<RBX::BrickColor, CPropertyGridItemBrickColor,
    RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor> >::update(RBX::SelectionGroup*);
template void XItem<G3D::Color3, CXTPPropertyGridItemColor,
    RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >::OnValueChanged(CString);
template void XItem<RBX::BrickColor, CPropertyGridItemBrickColor,
    RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor> >::OnValueChanged(CString);
template void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::OnValueChanged(CString);
template void XItem<G3D::Vector3, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::OnValueChanged(CString);
template void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::update(
    RBX::SelectionGroup*);
template PropGridStringWriteList::list3(
    PropGridStringItemValue, PropGridInstanceGetBind, boost::_bi::value<std::string>);
template PropGridSoundWriteList::list3(
    PropGridSoundItemValue, PropGridInstanceGetBind, boost::_bi::value<RBX::Soundscape::SoundId>);

template class boost::shared_ptr<boost::recursive_mutex>;
template void CPropGrid::addItem(XBoolItem*);

template<>
void XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::writeValue(
    RBX::Instance* instance, const float& value)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, value);
}

template class XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >;

XBoolItem::XBoolItem(const RBX::Reflection::TypedPropertyDescriptor<bool>* property, CPropGrid* grid)
    : BoolItemBase(property, grid)
{
	SetCheckBoxStyle(TRUE);
}

XBoolItem::~XBoolItem() {}

int XBoolItem::OnDrawItemValue(CDC& dc, CRect rcValue)
{
	if (!m_bCheckBoxStyle)
		return FALSE;

	CRect rcSample(rcValue.left - 1, rcValue.CenterPoint().y - 6, rcValue.left - 1 + 13, rcValue.CenterPoint().y + 7);

	CXTPPropertyGridPaintManager* pPaintManager = m_pGrid->GetPaintManager();

	if (pPaintManager->m_buttonsStyle == xtpGridButtonsThemed && pPaintManager->m_themeButton.IsAppThemed())
	{
		pPaintManager->m_themeButton.DrawThemeBackground(dc, BP_CHECKBOX,
		    GetReadOnly() ? (emptyValue()   ? CBS_MIXEDDISABLED
			                    : GetBool() ? CBS_CHECKEDDISABLED
			                                : CBS_UNCHECKEDDISABLED)
			              : (emptyValue()   ? CBS_MIXEDNORMAL
			                    : GetBool() ? CBS_CHECKEDNORMAL
			                                : CBS_UNCHECKEDNORMAL),
		    rcSample, 0);
	}
	else
	{
		dc.DrawFrameControl(rcSample, DFC_BUTTON,
		    DFCS_BUTTONCHECK | (GetReadOnly() ? DFCS_INACTIVE : 0) | (GetBool() ? DFCS_CHECKED : 0));
	}

	return TRUE;
}

// ---- merged from ScriptItemOnInplaceButtonDown.cpp ----
void ScriptItem::OnInplaceButtonDown(CXTPPropertyGridInplaceButton*)
{
	const RBX::SelectionGroup::iterator groupEnd = grid->groups.end();
	for (std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator it = classes.begin(), end = classes.end();
	    it != end; it++)
	{
		const RBX::Reflection::ClassDescriptor* descriptor = *it;
		RBX::SelectionGroup& groups = grid->groups;
		RBX::SelectionGroup::iterator instances = groups.find(descriptor);
		if (instances != groupEnd)
		{
			for (std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator i = instances->second.begin(),
			                                                                    iend = instances->second.end();
			    i != iend; ++i)
				if (RBX::Script* script = dynamic_cast<RBX::Script*>(i->get()))
					static_cast<CRobloxApp*>(AfxGetApp())->openScript(RBX::shared_from(script));
		}
	}
}
