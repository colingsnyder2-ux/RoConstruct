// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "PropertyGridItems2008.h"
#include "v8datamodel/DataModel.h"
#include "script/Script.h"
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "v8tree/PropertyChanged.h"
#include "CRobloxApp.h"
#include "DataModelLockInline.h"
#include "CPropertyGridItemBrickColor.h"
#include "CRobloxControlColorSelector.h"
#include "v8datamodel/BrickColor.h"
#include <afxdlgs.h>
#include <fstream>
#include <G3D/GImage.h>
#include "util/ContentProvider.h"
#include "util/ImageContent.h"
#include <boost/any.hpp>

namespace RBX
{
	namespace Reflection
	{
		// INFERRED: preserve original right-to-left BrickColor getter evaluation in equality.
		template<>
		bool TypedPropertyDescriptor<BrickColor>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
	}

	void recordCameraHistory(const char* name, const Instance* context);
}

template<>
BrickColorItemBase::XItem(const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>* property, CPropGrid* grid)
    : CPropertyGridItemBrickColor(property->name.c_str(), 0),
      CPropGrid::Item(property, grid),
      descriptor(property)
{
	m_bHidden = TRUE;
	SetReadOnly(property->isReadOnly());
}

XBrickColorItem::XBrickColorItem(
    const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>* property, CPropGrid* grid)
    : BrickColorItemBase(property, grid)
{
}

BOOL XBrickColorItem::OnDrawItemValue(CDC& dc, CRect rcValue)
{
	if (GetValue() == "")
		return FALSE;
	return CXTPPropertyGridItemColor::OnDrawItemValue(dc, rcValue);
}

Vector3Item::Vector3Item(const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>* property, CPropGrid* grid)
    : Vector3ItemBase(property, grid)
{
	components[0] = components[1] = components[2] = NULL;
}

void Vector3Item::update(RBX::SelectionGroup* group)
{
	Vector3ItemBase::update(group);
	for (int i = 0; i < 3; ++i)
		if (components[i])
			components[i]->update(group);
}

BOOL Vector3Item::OnAfterEdit(CString& strValue)
{
	G3D::Vector3 value(0.0f, 0.0f, 0.0f);
	std::string text(strValue);
	return RBX::StringConverter<G3D::Vector3>::convertToValue(text, value);
}

void Vector3Item::OnAddChildItem()
{
	CXTPPropertyGridItem::OnAddChildItem();
	for (int i = 0; i < 3; ++i)
	{
		components[i] = new Vector3ComponentItem(descriptor, grid, i);
		AddChildItem(components[i]);
	}
}

Vector3ComponentItem::Vector3ComponentItem(
    const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>* property, CPropGrid* grid, int component)
    : Vector3ItemBase(property, grid),
      component(component),
      value(0.0f, 0.0f, 0.0f)
{
	switch (component)
	{
	case 0:
		m_strCaption = "x";
		break;
	case 1:
		m_strCaption = "y";
		break;
	case 2:
		m_strCaption = "z";
		break;
	}
}

bool Vector3ComponentItem::equalValues(const G3D::Vector3& left, const G3D::Vector3& right)
{
	return left[component] == right[component];
}

void Vector3ComponentItem::displayValue(const G3D::Vector3& v)
{
	value = v;
	char text[32];
	sprintf(text, "%.3g", v[component]);
	SetValue(CString(text));
}

G3D::Vector3 Vector3ComponentItem::readValue()
{
	G3D::Vector3 result = value;
	if (RBX::StringConverter<float>::convertToValue((LPCTSTR)GetValue(), result[component]))
		return result;
	return value;
}

void Vector3ComponentItem::writeValue(RBX::Instance* instance, const G3D::Vector3& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	G3D::Vector3 current = descriptor->getValue(instance);
	current[component] = v[component];
	descriptor->setValue(instance, current);
}

EnumItem::EnumItem(const RBX::Reflection::EnumPropertyDescriptor* property, CPropGrid* grid)
    : EnumItemBase(property, grid)
{
	std::vector<const RBX::Reflection::EnumDescriptor::Item*>::const_iterator end, it;
	it = property->enumDescriptor.begin();
	end = property->enumDescriptor.end();
	for (; it != end; ++it)
		GetConstraints()->AddConstraint((*it)->name.c_str(), (*it)->value);
}

RefItem::RefItem(const RBX::Reflection::RefPropertyDescriptor* property, CPropGrid* grid)
    : StringItemBase(property, grid),
      refDescriptor(property)
{
	SetReadOnly(TRUE);
}

ScriptItem::ScriptItem(const RBX::Reflection::PropertyDescriptor* property, CPropGrid* grid)
    : StringItemBase(property, grid)
{
	SetFlags(GetFlags() | xtpGridItemHasExpandButton);
	SetFlags(GetFlags() & ~xtpGridItemHasEdit);
	SetValue("(Script)");
}

TextureItem::TextureItem(const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>* property, CPropGrid* grid)
    : ContentItem<RBX::TextureId>(property, grid)
{
	SetValue("(Texture)");
}

SoundItem::SoundItem(
    const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>* property, CPropGrid* grid)
    : ContentItem<RBX::Soundscape::SoundId>(property, grid)
{
	SetValue("(Sound)");
}

// Type-specific XItem operations (explicit specializations; the generic template declares them only).
template<>
RBX::BrickColor BrickColorItemBase::readValue()
{
	COLORREF clr = GetColor();
	const float scale = 1.0f / 255.0f;
	return RBX::BrickColor::closest(
	    G3D::Color3(GetRValue(clr) * scale, GetGValue(clr) * scale, GetBValue(clr) * scale));
}

template<>
void BrickColorItemBase::displayValue(const RBX::BrickColor& value)
{
	G3D::Color4uint8 color = value.color4uint8();
	SetColor(RGB(color.r, color.g, color.b));
}

template<>
void BrickColorItemBase::writeValue(RBX::Instance* instance, const RBX::BrickColor& value)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, value);
}

template<>
G3D::Vector3 Vector3ItemBase::readValue()
{
	G3D::Vector3 value(0.0f, 0.0f, 0.0f);
	if (RBX::StringConverter<G3D::Vector3>::convertToValue((LPCTSTR)GetValue(), value))
		return value;
	return G3D::Vector3(0.0f, 0.0f, 0.0f);
}

template<>
void Vector3ItemBase::displayValue(const G3D::Vector3& value)
{
	char text[256];
	sprintf(text, "%.3g, %.3g, %.3g", value.x, value.y, value.z);
	SetValue(CString(text));
}

template<>
int EnumItemBase::readValue()
{
	return GetEnum();
}

template<>
void EnumItemBase::displayValue(const int& value)
{
	SetEnum(value);
}

template<>
void EnumItemBase::writeValue(RBX::Instance* instance, const int& value)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setEnumValue(instance, value);
}

template<>
RBX::TextureId XItem<RBX::TextureId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> >::readValue()
{
	return RBX::TextureId((LPCTSTR)GetValue());
}

template<>
void XItem<RBX::TextureId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> >::displayValue(const RBX::TextureId& value)
{
	SetValue(CString(value.c_str()));
}

template<>
RBX::Soundscape::SoundId XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::readValue()
{
	return RBX::Soundscape::SoundId((LPCTSTR)GetValue());
}

template<>
void XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::displayValue(const RBX::Soundscape::SoundId&
        value)
{
	SetValue(CString(value.c_str()));
}

void ScriptItem::update(RBX::SelectionGroup* selection)
{
	if (selection == 0)
		_invalid_parameter_noinfo();
	for (std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator c = classes.begin(), ce = classes.end();
	    c != ce; ++c)
	{
		const RBX::Reflection::ClassDescriptor* key = *c;
		RBX::SelectionGroup::iterator selected = selection->find(key);
		size_t n = selected != selection->end() ? selected->second.size() : 0;
		if (n > 0)
		{
			SetHidden(0);
			return;
		}
	}
	SetHidden(1);
}

void RefItem::update(RBX::SelectionGroup* group)
{
	bool found = false;
	RBX::Instance* first;
	const RBX::SelectionGroup::iterator groupEnd = group->end();
	for (std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator it = classes.begin(), end = classes.end();
	    it != end; ++it)
	{
		const RBX::Reflection::ClassDescriptor* descriptor = *it;
		RBX::SelectionGroup::iterator instances = group->find(descriptor);
		if (instances != groupEnd)
		{
			for (std::vector<boost::shared_ptr<RBX::Instance> >::iterator i = instances->second.begin(),
			                                                              end = instances->second.end();
			    i != end; ++i)
			{
				if (!found)
				{
					first = static_cast<RBX::Instance*>(refDescriptor->getRefValue(i->get()));
					displayValue(first ? first->getName() : std::string(""));
				}
				else if (first != refDescriptor->getRefValue(i->get()))
				{
					CXTPPropertyGridItem::SetValue(CString(""));
					SetHidden(0);
					return;
				}
				found = true;
			}
		}
	}
	SetHidden(!found);
}

template<>
std::string XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::readValue()
{
	return std::string((LPCTSTR)GetValue());
}

template<>
void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::displayValue(std::string const& v)
{
	SetValue(v.c_str());
}

template<>
void XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::writeValue(RBX::Instance* instance,
    RBX::Soundscape::SoundId const& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, v);
}

template<>
void XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::writeValue(
    RBX::Instance* instance, int const& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, v);
}

template<>
void XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >::writeValue(
    RBX::Instance* instance, G3D::Color3 const& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, v);
}

template<>
void XItem<RBX::TextureId, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> >::writeValue(
    RBX::Instance* instance, RBX::TextureId const& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, v);
}

template<>
void XItem<G3D::Vector3, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::writeValue(
    RBX::Instance* instance, G3D::Vector3 const& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, v);
}

template<class T, class GridItem, class Descriptor>
void XItem<T, GridItem, Descriptor>::applyValue(const T& value)
{
	try
	{
		std::vector<boost::shared_ptr<RBX::Instance> > instances;
		const RBX::SelectionGroup::iterator groupEnd = grid->groups.end();
		const std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator end = classes.end();
		for (std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator it = classes.begin(); it != end;)
		{
			const RBX::Reflection::ClassDescriptor* descriptor = *it;
			RBX::SelectionGroup& groups = grid->groups;
			RBX::SelectionGroup::iterator found = groups.find(descriptor);
			if (found != groupEnd)
			{
				for (std::vector<boost::shared_ptr<RBX::Instance> >::iterator i = found->second.begin(),
				                                                              iend = found->second.end();
				    i != iend; ++i)
					instances.push_back(*i);
			}
			++it;
		}
		std::for_each(instances.begin(), instances.end(),
		    boost::bind(&XItem::writeValue, this, boost::bind(&boost::shared_ptr<RBX::Instance>::get, _1), value));
		if (grid->dataModel)
		{
			RBX::DataModel::Lock lock(grid->dataModel);
			RBX::recordCameraHistory(descriptor->name.c_str(), grid->dataModel);
			grid->dataModel->setDirty(true);
		}
	}
	catch (std::exception& e)
	{
		AfxMessageBox(e.what());
	}
}

template void XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::applyValue(
    const bool&);
template void XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::applyValue(
    const float&);
template void XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::applyValue(const int&);
template void XItem<G3D::Color3, CXTPPropertyGridItemColor,
    RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >::applyValue(const G3D::Color3&);

// 0042b950: boost machinery instantiated for the functor whose typeid the binary names here
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('ctor', 'functionN', 'void')]

typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, CLuaHtmlView::Binder>,
    boost::_bi::list1<boost::_bi::value<boost::shared_ptr<CLuaHtmlView::Binder> > > >
    F;
// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF)
#pragma auto_inline(off)
#pragma inline_depth(0)

void c2770_FunctorInst_0042b950_1(F g)
{
	boost::function0<void, std::allocator<boost::function_base> > f(g);
}

#pragma inline_depth()
#pragma auto_inline(on)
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

typedef XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >
    PropGridSoundItem;
typedef boost::_bi::value<PropGridSoundItem*> PropGridSoundItemValue;
typedef boost::_bi::list3<PropGridSoundItemValue, PropGridInstanceGetBind, boost::_bi::value<RBX::Soundscape::SoundId> >
    PropGridSoundWriteList;
typedef boost::_bi::bind_t<void,
    boost::_mfi::mf2<void, PropGridSoundItem, RBX::Instance*, const RBX::Soundscape::SoundId&>, PropGridSoundWriteList>
    PropGridSoundWrite;

typedef XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >
    PropGridColor3Item;
typedef boost::_bi::bind_t<void, boost::_mfi::mf2<void, PropGridColor3Item, RBX::Instance*, const G3D::Color3&>,
    boost::_bi::list3<boost::_bi::value<PropGridColor3Item*>, PropGridInstanceGetBind,
        boost::_bi::value<G3D::Color3> > >
    PropGridColor3Write;

template float XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::getValue(
    RBX::Instance*);
template int XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::getValue(RBX::Instance*);
template G3D::Vector3 XItem<G3D::Vector3, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::getValue(RBX::Instance*);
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
template void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::update(
    RBX::SelectionGroup*);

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

template<>
bool XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::readValue()
{
	return GetBool() ? true : false;
}

template<>
void XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::displayValue(
    const bool& value)
{
	SetBool(value);
}

typedef XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >
    Color3ItemBase;

template<>
G3D::Color3 Color3ItemBase::readValue()
{
	COLORREF c = GetColor();
	const float scale = 1.0f / 255.0f;
	return G3D::Color3(GetRValue(c) * scale, GetGValue(c) * scale, GetBValue(c) * scale);
}

template<>
void Color3ItemBase::displayValue(const G3D::Color3& value)
{
	SetColor(RGB((BYTE)(value.r * 255.0), (BYTE)(value.g * 255.0), (BYTE)(value.b * 255.0)));
}

typedef XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> > BoolItemT;

template<>
void BoolItemT::writeValue(RBX::Instance* instance, const bool& value)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, value);
}

template<>
void XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::displayValue(
    const float& value)
{
	char text[32];
	sprintf(text, "%.3g", value);
	SetValue(CString(text));
}

template<>
void XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::displayValue(const int& value)
{
	char text[32];
	sprintf(text, "%d", value);
	SetValue(CString(text));
}

template<>
float XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::readValue()
{
	float value;
	if (RBX::StringConverter<float>::convertToValue((LPCTSTR)GetValue(), value))
		return value;
	return 0.0f;
}

template<>
int XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::readValue()
{
	int value;
	if (RBX::StringConverter<int>::convertToValue((LPCTSTR)GetValue(), value))
		return value;
	return 0;
}

void CPropertyGridItemBrickColor::SetColor(COLORREF clr)
{
	m_clrValue = clr;
	CXTPPropertyGridItem::SetValue(brickColorName(clr));
}

CPropertyGridItemBrickColor::CPropertyGridItemBrickColor(CString strCaption, COLORREF clr)
    : CXTPPropertyGridItemColor(strCaption, clr)
{
	m_nFlags = xtpGridItemHasComboButton;
	SetColor(clr);
	m_strDefaultValue = m_strValue;
}

COLORREF CPropertyGridItemBrickColor::brickColorRef(CString strName)
{
	G3D::Color3uint8 color = RBX::BrickColor::parse(strName).color3uint8();
	return RGB(color.r, color.g, color.b);
}

void CPropertyGridItemBrickColor::SetValue(CString strValue)
{
	if (strValue != _T(""))
	{
		SetColor(brickColorRef(strValue));
	}
	else
	{
		m_clrValue = (COLORREF)-1;
		CXTPPropertyGridItem::SetValue(_T(""));
	}
}

void CPropertyGridItemBrickColor::OnInplaceButtonDown(CXTPPropertyGridInplaceButton* pButton)
{
	if (m_pGrid->SendNotifyMessage(XTP_PGN_INPLACEBUTTONDOWN, (LPARAM)pButton) == TRUE)
		return;
	if (!OnRequestEdit())
		return;

	CRect rcItem = GetItemRect();
	m_pGrid->ClientToScreen(&rcItem);
	rcItem.left = rcItem.right - 158;

	CXTPPopupBar* pPopup =
	    CXTPPopupToolBar::CreatePopupToolBar(0); // 006ee720 (CreateObject of CXTPPopupToolBar 0097e038)
	CRobloxControlColorSelector* pSelector = new CRobloxControlColorSelector;
	pPopup->GetControls()->Add(pSelector, 0);
	if (GetValue() != _T(""))
		pSelector->SetColor(GetColor());

	if (CXTPCommandBars::TrackPopupMenu(
	        pPopup, TPM_RIGHTALIGN | TPM_NONOTIFY, rcItem.right, rcItem.bottom, AfxGetMainWnd()) &&
	    pSelector->m_bColorPicked)
		OnValueChanged(brickColorName(pSelector->GetColor()));
	pPopup->InternalRelease();
}

CString CPropertyGridItemBrickColor::brickColorName(COLORREF clr)
{
	const float scale = 1.0f / 255.0f;
	RBX::BrickColor color =
	    RBX::BrickColor::closest(G3D::Color3(GetRValue(clr) * scale, GetGValue(clr) * scale, GetBValue(clr) * scale));
	return color.name().c_str();
}

namespace RBX
{
	const Name& getMimeType(const char* filename)
	{
		switch (G3D::GImage::resolveFormat(filename))
		{
		case G3D::GImage::JPEG:
			return Name::declare("image/jpeg", -1);
		case G3D::GImage::BMP:
			return Name::declare("image/bmp", -1);
		case G3D::GImage::ICO:
			return Name::declare("image/vnd.microsoft.icon", -1);
		case G3D::GImage::PNG:
			return Name::declare("image/png", -1);
		default:
			return Name::getNullName();
		}
	}
}

void SoundItem::browse()
{
	CString filter;
	filter.LoadString(0x86);
	CFileDialog dialog(TRUE, NULL, NULL, 0, filter, NULL, 0, TRUE);
	if (dialog.DoModal() == IDOK)
	{
		if (grid->dataModel)
			RBX::ServiceProvider::create<RBX::ContentProvider>(
			    static_cast<const RBX::ServiceProvider*>(grid->dataModel));
		RBX::Soundscape::SoundId id =
		    RBX::registerImageContent(std::ifstream(dialog.GetPathName(), std::ios::in | std::ios::binary),
		        RBX::Name::declare("audio/x-wav", -1));
		applyValue(id);
	}
}

void TextureItem::browse()
{
	CString filter;
	filter.LoadString(0x84);
	CFileDialog dialog(TRUE, NULL, NULL, 0, filter, NULL, 0, TRUE);
	if (dialog.DoModal() == IDOK)
	{
		std::ifstream stream(dialog.GetPathName(), std::ios::in | std::ios::binary);
		if (grid->dataModel)
			RBX::ServiceProvider::create<RBX::ContentProvider>(
			    static_cast<const RBX::ServiceProvider*>(grid->dataModel));
		RBX::TextureId id = RBX::registerImageContent(stream, RBX::getMimeType(dialog.GetPathName()));
		applyValue(id);
	}
}
