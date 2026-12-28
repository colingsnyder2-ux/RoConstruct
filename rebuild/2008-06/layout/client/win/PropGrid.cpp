// PropGrid.cpp
// Property grid item types for vectors, enums, colors, bools, references and content files.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "PropertyGridItems2008.h"
#include "RobloxResource.h"
#include "script/Script.h"
#include "CRobloxApp.h"
#include "DataModelLockInline.h"
#include "CRobloxControlColorSelector.h"
#include <G3D/GImage.h>
#include "util/ImageContent.h"
#include "CSettingsPropGrid.h"
#include "v8datamodel/Selection.h"
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"
#include "v8tree/PropertyChanged.h"
#include "CameraHistory.h"
#include "v8tree/ServiceFind.h"
#include "CDataModelPropGrid.h"

namespace RBX
{
	namespace Reflection
	{
		// INFERRED: preserve original right-to-left BrickColor getter evaluation in equality.
		template <>
		bool TypedPropertyDescriptor<BrickColor>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
	}
}

template <>
BrickColorItemBase::XItem(const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>* property, CPropGrid* grid)
    : CPropertyGridItemBrickColor(property->name.c_str(), 0), CPropGrid::Item(property, grid), descriptor(property)
{
	m_bHidden = TRUE;
	SetReadOnly(property->isReadOnly());
}

XBrickColorItem::XBrickColorItem(
    const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>* property, CPropGrid* grid)
    : BrickColorItemBase(property, grid)
{
}

// Draws the color swatch only when the item has a value.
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

// Refreshes the vector item and its components.
void Vector3Item::update(RBX::SelectionGroup* group)
{
	Vector3ItemBase::update(group);
	for (int i = 0; i < 3; ++i)
		if (components[i])
			components[i]->update(group);
}

// Parses the edited text as a vector and reports success.
BOOL Vector3Item::OnAfterEdit(CString& strValue)
{
	G3D::Vector3 value(0.0f, 0.0f, 0.0f);
	std::string text(strValue);
	return RBX::StringConverter<G3D::Vector3>::convertToValue(text, value);
}

// Adds x, y and z child items.
void Vector3Item::OnAddChildItem()
{
	CXTPPropertyGridItem::OnAddChildItem();
	for (int i = 0; i < 3; ++i)
	{
		components[i] = new Vector3ComponentItem(descriptor, grid, i);
		AddChildItem(components[i]);
	}
}

// Creates one component item captioned x, y or z.
Vector3ComponentItem::Vector3ComponentItem(
    const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>* property, CPropGrid* grid, int component)
    : Vector3ItemBase(property, grid), component(component), value(0.0f, 0.0f, 0.0f)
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

// Shows one component of the vector.
void Vector3ComponentItem::displayValue(const G3D::Vector3& v)
{
	value = v;
	char text[32];
	sprintf(text, "%.3g", v[component]);
	SetValue(CString(text));
}

// Returns the vector with the edited component substituted.
G3D::Vector3 Vector3ComponentItem::readValue()
{
	G3D::Vector3 result = value;
	if (RBX::StringConverter<float>::convertToValue((LPCTSTR)GetValue(), result[component]))
		return result;
	return value;
}

// Writes only this component to the instance's property.
void Vector3ComponentItem::writeValue(RBX::Instance* instance, const G3D::Vector3& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	G3D::Vector3 current = descriptor->getValue(instance);
	current[component] = v[component];
	descriptor->setValue(instance, current);
}

// Fills the drop-down with the enum's names and values.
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
    : StringItemBase(property, grid), refDescriptor(property)
{
	SetReadOnly(TRUE);
}

// Sets up a read-only item with a button for editing a script.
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
template <>
RBX::BrickColor BrickColorItemBase::readValue()
{
	COLORREF clr = GetColor();
	const float scale = 1.0f / 255.0f;
	return RBX::BrickColor::closest(
	    G3D::Color3(GetRValue(clr) * scale, GetGValue(clr) * scale, GetBValue(clr) * scale));
}

template <>
void BrickColorItemBase::displayValue(const RBX::BrickColor& value)
{
	G3D::Color4uint8 color = value.color4uint8();
	SetColor(RGB(color.r, color.g, color.b));
}

template <>
void BrickColorItemBase::writeValue(RBX::Instance* instance, const RBX::BrickColor& value)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, value);
}

// Parses the item text as a vector, or zero.
template <>
G3D::Vector3 Vector3ItemBase::readValue()
{
	G3D::Vector3 value(0.0f, 0.0f, 0.0f);
	if (RBX::StringConverter<G3D::Vector3>::convertToValue((LPCTSTR)GetValue(), value))
		return value;
	return G3D::Vector3(0.0f, 0.0f, 0.0f);
}

// Shows the vector as comma-separated numbers.
template <>
void Vector3ItemBase::displayValue(const G3D::Vector3& value)
{
	char text[256];
	sprintf(text, "%.3g, %.3g, %.3g", value.x, value.y, value.z);
	SetValue(CString(text));
}

template <>
int EnumItemBase::readValue()
{
	return GetEnum();
}

template <>
void EnumItemBase::displayValue(const int& value)
{
	SetEnum(value);
}

template <>
void EnumItemBase::writeValue(RBX::Instance* instance, const int& value)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setEnumValue(instance, value);
}

template <>
RBX::TextureId
XItem<RBX::TextureId, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> >::readValue()
{
	return RBX::TextureId((LPCTSTR)GetValue());
}

template <>
void XItem<RBX::TextureId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> >::displayValue(const RBX::TextureId& value)
{
	SetValue(CString(value.c_str()));
}

template <>
RBX::Soundscape::SoundId XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::readValue()
{
	return RBX::Soundscape::SoundId((LPCTSTR)GetValue());
}

template <>
void XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::displayValue(const RBX::Soundscape::SoundId&
        value)
{
	SetValue(CString(value.c_str()));
}

// Shows the script item only when the selection has matching instances.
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

// Shows the common referenced object's name, or blank when they differ.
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

template <>
std::string XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::readValue()
{
	return std::string((LPCTSTR)GetValue());
}

template <>
void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::displayValue(std::string const& v)
{
	SetValue(v.c_str());
}

template <>
void XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem,
    RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::writeValue(RBX::Instance* instance,
    RBX::Soundscape::SoundId const& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, v);
}

template <>
void XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::writeValue(
    RBX::Instance* instance, int const& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, v);
}

template <>
void XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >::writeValue(
    RBX::Instance* instance, G3D::Color3 const& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, v);
}

template <>
void XItem<RBX::TextureId, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> >::writeValue(
    RBX::Instance* instance, RBX::TextureId const& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, v);
}

template <>
void XItem<G3D::Vector3, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::writeValue(
    RBX::Instance* instance, G3D::Vector3 const& v)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, v);
}

// Writes a value to every selected instance that has the property.
template <class T, class GridItem, class Descriptor>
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

BEGIN_MESSAGE_MAP(CPropGrid, CXTPPropertyGrid)
ON_WM_CREATE()
ON_MESSAGE(WM_USER + 101, OnUpdate)
END_MESSAGE_MAP()

// Returns the category row with this name, creating it if needed.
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

// Builds the grid on first use and refreshes pending items.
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

// Records a class and all its derived classes as having the property.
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

template <class T, class GridItem, class Descriptor>
T XItem<T, GridItem, Descriptor>::getValue(RBX::Instance* instance)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	return descriptor->getValue(instance);
}

template <>
int XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor>::getValue(RBX::Instance* instance)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	return descriptor->getEnumValue(instance);
}

template <>
std::string XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::getValue(
    RBX::Instance* instance)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	return descriptor->getStringValue(instance);
}

template <>
void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::writeValue(
    RBX::Instance* instance, const std::string& value)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setStringValue(instance, value);
}

// Shows the value shared by the selection, or blank when they differ.
template <class T, class GridItem, class Descriptor>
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

// Shows the sound ID shared by the selection, or blank when they differ.
template <>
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

template <>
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

// Draws a themed checkbox for a boolean value.
int XBoolItem::OnDrawItemValue(CDC& dc, CRect rcValue)
{
	if (!m_bCheckBoxStyle)
		return FALSE;

	CRect rcSample(rcValue.left - 1, rcValue.CenterPoint().y - 6, rcValue.left - 1 + 13, rcValue.CenterPoint().y + 7);

	CXTPPropertyGridPaintManager* pPaintManager = m_pGrid->GetPaintManager();

	if (pPaintManager->m_buttonsStyle == xtpGridButtonsThemed && pPaintManager->m_themeButton.IsAppThemed())
	{
		pPaintManager->m_themeButton.DrawThemeBackground(dc, BP_CHECKBOX,
		    GetReadOnly() ? (emptyValue()       ? CBS_MIXEDDISABLED
		                            : GetBool() ? CBS_CHECKEDDISABLED
		                                        : CBS_UNCHECKEDDISABLED)
		                  : (emptyValue()       ? CBS_MIXEDNORMAL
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

// Opens the script editor for each selected instance with this property.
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

template <>
bool XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::readValue()
{
	return GetBool() ? true : false;
}

template <>
void XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::displayValue(
    const bool& value)
{
	SetBool(value);
}

typedef XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >
    Color3ItemBase;

// Converts the grid color to a Color3.
template <>
G3D::Color3 Color3ItemBase::readValue()
{
	COLORREF c = GetColor();
	const float scale = 1.0f / 255.0f;
	return G3D::Color3(GetRValue(c) * scale, GetGValue(c) * scale, GetBValue(c) * scale);
}

template <>
void Color3ItemBase::displayValue(const G3D::Color3& value)
{
	SetColor(RGB(static_cast<BYTE>(value.r * 255.0), static_cast<BYTE>(value.g * 255.0), static_cast<BYTE>(value.b * 255.0)));
}

typedef XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> > BoolItemT;

template <>
void BoolItemT::writeValue(RBX::Instance* instance, const bool& value)
{
	RBX::DataModel::Lock lock(grid->dataModel);
	descriptor->setValue(instance, value);
}

// Shows a float value.
template <>
void XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::displayValue(
    const float& value)
{
	char text[32];
	sprintf(text, "%.3g", value);
	SetValue(CString(text));
}

// Shows an integer value.
template <>
void XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::displayValue(const int& value)
{
	char text[32];
	sprintf(text, "%d", value);
	SetValue(CString(text));
}

// Parses a float, or zero.
template <>
float XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::readValue()
{
	float value;
	if (RBX::StringConverter<float>::convertToValue((LPCTSTR)GetValue(), value))
		return value;
	return 0.0f;
}

// Parses an integer, or zero.
template <>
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

// Sets up a brick color item with a drop-down button.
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

// Sets the swatch from a color name, or clears it when empty.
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

// Opens the brick color popup under the item.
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
	    CXTPPopupToolBar::CreatePopupToolBar(0);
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

// Returns the name of the closest brick color.
CString CPropertyGridItemBrickColor::brickColorName(COLORREF clr)
{
	const float scale = 1.0f / 255.0f;
	RBX::BrickColor color =
	    RBX::BrickColor::closest(G3D::Color3(GetRValue(clr) * scale, GetGValue(clr) * scale, GetBValue(clr) * scale));
	return color.name().c_str();
}

namespace RBX
{
	// Returns the MIME type for an image filename.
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

// Picks a sound file and applies it to the selection.
void SoundItem::browse()
{
	CString filter;
	filter.LoadString(IDS_SOUNDFILTER);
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

// Picks an image file and applies it to the selection.
void TextureItem::browse()
{
	CString filter;
	filter.LoadString(IDS_IMAGEFILTER);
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

// Creates the grid item that suits a public property's type.
void CPropGrid::addProperty(
    const RBX::Reflection::ClassDescriptor* descriptor, const RBX::Reflection::PropertyDescriptor* property)
{
	if (property->owner != *descriptor)
		return;
	// INFERRED: inline bIsPublic test (bit 0 of the byte at +0x10).
	if (!(reinterpret_cast<const unsigned char*>(property)[0x10] & 1))
		return;

	if (const RBX::Reflection::TypedPropertyDescriptor<bool>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<bool>*>(property))
	{
		addItem(new XBoolItem(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<float>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<float>*>(property))
	{
		addItem(new XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<int>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<int>*>(property))
	{
		addItem(new XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<G3D::Color3>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<G3D::Color3>*>(property))
	{
		addItem(
		    new XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >(
		        typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>*>(property))
	{
		addItem(new XBrickColorItem(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>*>(property))
	{
		addItem(new Vector3Item(typed, this));
		return;
	}
	if (const RBX::Reflection::EnumPropertyDescriptor* typed =
	        dynamic_cast<const RBX::Reflection::EnumPropertyDescriptor*>(property))
	{
		addItem(new EnumItem(typed, this));
		return;
	}
	if (const RBX::Reflection::RefPropertyDescriptor* typed =
	        dynamic_cast<const RBX::Reflection::RefPropertyDescriptor*>(property))
	{
		addItem(new RefItem(typed, this));
		return;
	}
	if (property == &RBX::Script::prop_EmbeddedSourceCode)
	{
		addItem(new ScriptItem(property, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>*>(property))
	{
		addItem(new TextureItem(typed, this));
		return;
	}
	if (const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>* typed =
	        dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>*>(property))
	{
		addItem(new SoundItem(typed, this));
		return;
	}
	if (property->hasStringValue())
		addItem(new XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>(property, this));
}

IMPLEMENT_DYNAMIC(CPropGrid, CXTPPropertyGrid)

CPropGrid::CPropGrid() : dataModel(NULL), posted(false), dirty(false)
{
	m_bHelpVisible = FALSE;
}

CPropGrid::~CPropGrid() {}

void CPropGrid::addInstance(boost::shared_ptr<RBX::Instance> instance)
{
	groups.add(instance.get());
	RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::connect(instance, this);
}

// Sets the grid theme and shared icons.
int CPropGrid::OnCreate(LPCREATESTRUCT)
{
	if (Default() == -1)
		return -1;
	SetTheme((XTPPropertyGridPaintTheme)6);
	XTPImageManager()->InternalAddRef();
	SetImageManager(XTPImageManager());
	return 0;
}

// Adds items for the public properties of a class and all its derived classes.
void CPropGrid::rebuild(const RBX::Reflection::ClassDescriptor* descriptor)
{
	boost::recursive_mutex::scoped_lock lock(RBX::Reflection::sync());
	std::for_each(descriptor->derivedClasses_begin(), descriptor->derivedClasses_end(),
	    boost::bind(&CPropGrid::rebuild, this, _1));
	std::for_each(descriptor->RBX::Reflection::PropertyContainer::descriptors_begin(),
	    descriptor->RBX::Reflection::PropertyContainer::descriptors_end(),
	    boost::bind(&CPropGrid::addProperty, this, descriptor, _1));
}

// Marks a changed property's item for refresh.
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

#pragma float_control(precise, on, push)

IMPLEMENT_DYNAMIC(CSelectionPropGrid, CPropGrid)

CSelectionPropGrid::~CSelectionPropGrid()
{
	setSelection(NULL);
}

// Adds and removes instances as the selection changes and requests a refresh.
void CSelectionPropGrid::onEvent(const RBX::Selection*, RBX::SelectionChanged change)
{
	boost::shared_ptr<RBX::Instance>* p = reinterpret_cast<boost::shared_ptr<RBX::Instance>*>(&change);
	if (p[0])
		addInstance(p[0]);
	if (p[1])
		removeInstance(p[1]);
	boost::recursive_mutex::scoped_lock lock(mutex);
	dirty = true;
	pendingItems.clear();
	requestUpdate();
}

// Switches to a new selection, unhooking the old one and resetting the groups.
void CSelectionPropGrid::setSelection(RBX::Selection* value)
{
	boost::recursive_mutex::scoped_lock lock(mutex);
	if (selection)
	{
		RBX::Notifier<RBX::Selection, RBX::SelectionChanged>::disconnect(selection, this);
		std::for_each(selection->selection->begin(), selection->selection->end(),
		    boost::bind(&CPropGrid::removeInstance, this, _1));
	}
	pendingItems.clear();
	groups.clear();
	selection = RBX::shared_from(value);
	if (selection)
	{
		std::for_each(
		    selection->selection->begin(), selection->selection->end(), boost::bind(&CPropGrid::addInstance, this, _1));
		RBX::Notifier<RBX::Selection, RBX::SelectionChanged>::connect(selection, this);
	}
	dirty = true;
	requestUpdate();
}

#pragma float_control(pop)

#pragma float_control(precise, on, push)

namespace
{
	typedef CLuaHtmlView::Binder Binder;
	typedef CLuaHtmlView::Binder::PropBinding PropBinding;
	typedef RBX::Reflection::PropertyDescriptor PropertyDescriptor;

	typedef boost::_bi::bind_t<bool, boost::_mfi::mf0<bool, Binder>, boost::_bi::list1<boost::_bi::value<Binder*> > >
	    OnChangeCall;
	typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, Binder>,
	    boost::_bi::list1<boost::_bi::value<boost::shared_ptr<Binder> > > >
	    UpdateCall;
	typedef boost::_bi::bind_t<void, void (*)(const PropertyDescriptor*, const PropertyDescriptor&, Binder*),
	    boost::_bi::list3<boost::arg<1>, boost::reference_wrapper<const PropertyDescriptor>,
	        boost::_bi::value<Binder*> > >
	    PropertyChangedCall;
	typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, PropBinding, const std::string*>,
	    boost::_bi::list2<boost::arg<1>, boost::_bi::value<std::string*> > >
	    SetValueCall;
}

void AppUnit428_instantiateFunction0Ctors(const void* onChange, const void* update)
{
	boost::function0<bool, std::allocator<boost::function_base> > a(*static_cast<const OnChangeCall*>(onChange));
	boost::function0<void, std::allocator<boost::function_base> > b(*static_cast<const UpdateCall*>(update));
}

#pragma float_control(pop)

namespace RBX
{
	// Removes an instance from the selection grouped by class.
	void SelectionGroup::remove(Instance* instance)
	{
		const Reflection::ClassDescriptor* key = &instance->getDescriptor();
		iterator found = find(key);
		if (found != end())
		{
			std::vector<boost::shared_ptr<Instance> >::iterator current =
			    std::find(found->second.begin(), found->second.end(), shared_from(instance));
			if (current != found->second.end())
				found->second.erase(current);
		}
	}
}

IMPLEMENT_DYNAMIC(CDataModelPropGrid, CSelectionPropGrid)

CDataModelPropGrid::CDataModelPropGrid() {}

// Points the property grid at a new data model.
void CDataModelPropGrid::update(boost::shared_ptr<RBX::DataModel> model, boost::shared_ptr<RBX::DataModel>)
{
	if (dataModel)
	{
		RBX::DataModel::Lock lock(dataModel);
		setSelection(NULL);
	}
	dataModel = model.get();
	if (dataModel)
	{
		RBX::DataModel::Lock lock(dataModel);
		setSelection(RBX::ServiceProvider::create<RBX::Selection>(dataModel));
	}
}
