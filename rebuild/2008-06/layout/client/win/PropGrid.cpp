// PropGrid.cpp
// Property grid item types for vectors, enums, colors, bools, references and content files.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CPropGrid.h"
#include "reflection/property.h"

// Native RTTI proves this three-parameter family and both bases. Constructor
// recovery only: editor overrides and their full virtual bindings remain open.
template<class T, class GridItem, class Descriptor>
class XItem : public GridItem, public CPropGrid::Item {
public:
    const Descriptor* descriptor;

    XItem(const Descriptor* property, CPropGrid* grid)
        : GridItem(property->name.c_str(), 0, 0),
          CPropGrid::Item(property, grid), descriptor(property)
    {
        m_bHidden = TRUE;
        SetReadOnly(property->isReadOnly());
    }
    virtual void update(RBX::SelectionGroup*);
    virtual void OnValueChanged(CString value)
    {
        GridItem::OnValueChanged(value);
        // The temporary goes straight to applyValue: 004414e0/00441660 push readValue's returned address.
        applyValue(readValue());
    }
    void applyValue(const T&);
    // INFERRED: name. Non-virtual reader of one selected instance, called only from update
    // (0043a1e0 bool, 0043a730 float, 0043abc0 int, 0043c510 enum, 0043c0d0 Vector3): DataModel lock, then the
    // descriptor's getter on the instance.
    T getValue(RBX::Instance* instance);
    virtual T readValue();
    virtual void displayValue(const T&);
    virtual bool equalValues(const T& left, const T& right) { return left == right; }
    virtual void writeValue(RBX::Instance*, const T&);
    virtual bool emptyValue() { return GetValue().IsEmpty(); }
};

typedef XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> > BoolItemBase;
class XBoolItem : public BoolItemBase {
public:
    XBoolItem(const RBX::Reflection::TypedPropertyDescriptor<bool>* property, CPropGrid* grid); // defined in XBoolItemRecovery_0043d330.cpp
    virtual ~XBoolItem(); // INFERRED: binary evidence shows no custom cleanup required; base class handles destruction
    virtual int OnDrawItemValue(CDC& dc, CRect rect); // INFERRED: vftable slot 26 (+0x68) from vtable 0x81469c; 325 bytes; primary virtual override
};

// Native attachment algorithm; use the real descriptor map and SDK ownership.
template<class Editor>
void CPropGrid::addItem(Editor* item)
{
    CXTPPropertyGridItem* category = getCategory(item->descriptor->category);
    int index = 0;
    for (; index < category->GetChilds()->GetCount(); ++index) {
        CXTPPropertyGridItem* other = category->GetChilds()->GetAt(index);
        if (item->GetCaption().Compare(other->GetCaption()) < 0) break;
    }
    category->InsertChildItem(index, item);
    propertyItems[&*item->descriptor] = item;
    items.push_back(item);
}

// Inactive recovery of the remaining Studio property-grid editor rows (2008-06).
// Extends PropertyGridItems.h (XItem<T, GridItem, Descriptor>) without changing it.
// Every layout below comes from the original editor factory 00440e30 (operator new sizes),
// the constructors (vptr and field stores) and the RTTI hierarchies of the primary vtables.
#ifndef _XTP_EXCLUDE_CALENDAR
#define _XTP_EXCLUDE_CALENDAR // only the one Calendar TU needs xtp_wm_* initializers
#endif
#include <XTToolkitPro.h>

// Inactive layout recovery of the BrickColor property-grid row.
// RTTI (vtable 00813644 COL): CPropertyGridItemBrickColor : CXTPPropertyGridItemColor : CXTPPropertyGridItem
// : CCmdTarget, CXTPAccessible at +0x20 (second vtable 008135e4, 23 slots).
// No DECLARE_DYNAMIC: primary slot 0 is CXTPPropertyGridItemColor::GetRuntimeClass (00713750).
// Size 0x118 == sizeof(CXTPPropertyGridItemColor): the only constructing site, the
// XItem<RBX::BrickColor, CPropertyGridItemBrickColor, ...> constructor 0043b400, builds the
// CPropGrid::Item base at +0x118 right after calling constructor 00437ae0, and 0043d560 allocates
// 0x13c for that editor (Item 0x20 + descriptor 4). No member of this class has a destructor
// (deleting destructor 00438290, folded with CXTPPropertyGridItemColor's, calls only 00713760).
// Constructor 00437ae0 (ret 8): CString caption by value + COLORREF, calls
// CXTPPropertyGridItemColor(LPCTSTR, clr, NULL) (00713b80), then m_nFlags (+0x8c) = 4 and
// m_clrValue (+0x10c), m_strDefaultValue (+0xa8) = m_strValue (+0xa4).
class CPropertyGridItemBrickColor : public CXTPPropertyGridItemColor {
public:
    CPropertyGridItemBrickColor(CString strCaption, COLORREF clr);

    virtual void SetColor(COLORREF clr);            // primary slot 57: 00437ab0
    virtual void SetValue(CString strValue);        // primary slot 24: 004381f0

protected:
    virtual void OnInplaceButtonDown(CXTPPropertyGridInplaceButton* pButton);  // slot 52: 004382b0

private:
    static CString brickColorName(COLORREF clr);    // 00437a20: closest BrickColor name
    static COLORREF brickColorRef(CString strName); // 00437b90: parsed BrickColor as COLORREF
};
#include "v8datamodel/BrickColor.h"
#include "util/TextureId.h"
#include "util/Sound.h"
#include <G3D/Vector3.h>

// RTTI 0081480c: XBrickColorItem : XItem<RBX::BrickColor, CPropertyGridItemBrickColor, ...>, Item at +0x118.
// Factory 00440e30 allocates 0x13c (== the XItem base, no own fields); constructor 0043d560 only
// calls XItem constructor 0043b400 and stores the three vptrs.
typedef XItem<RBX::BrickColor, CPropertyGridItemBrickColor, RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor> >
    BrickColorItemBase;
// CPropertyGridItemBrickColor takes (CString caption, COLORREF): 0043b400 passes the descriptor name and 0,
// so this XItem constructor is an explicit specialization (generic body passes three SDK arguments).
template<>
BrickColorItemBase::XItem(const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>* property, CPropGrid* grid);
class XBrickColorItem : public BrickColorItemBase {
public:
    XBrickColorItem(const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>* property, CPropGrid* grid);
    // Primary slot 26 (0043d5b0): only override of the XItem table 00813dc4.
    virtual BOOL OnDrawItemValue(CDC& dc, CRect rcValue);
};

typedef XItem<G3D::Vector3, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> > Vector3ItemBase;

// RTTI 00814ae4: Vector3ComponentItem : XItem<G3D::Vector3, CXTPPropertyGridItem, ...>, Item at +0x10c.
// Vector3Item::OnAddChildItem 0043dae0 allocates 0x140; constructor 0043d7d0 (ret 0xc) stores the
// component index at +0x130 and zeroes the cached vector at +0x134/+0x138/+0x13c (fldz), then sets
// the caption (+0xac) to "x"/"y"/"z" by index. Slots 57-60 (0043d930/0043d8c0/0043d890/0043da10)
// override the XItem<G3D::Vector3> table 0081409c.
class Vector3ComponentItem : public Vector3ItemBase {
public:
    int component;
    G3D::Vector3 value;

    Vector3ComponentItem(const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>* property, CPropGrid* grid, int component);
    virtual G3D::Vector3 readValue();
    virtual void displayValue(const G3D::Vector3& v);
    virtual bool equalValues(const G3D::Vector3& left, const G3D::Vector3& right);
    virtual void writeValue(RBX::Instance*, const G3D::Vector3&);
};

// RTTI 0081497c: Vector3Item : XItem<G3D::Vector3, CXTPPropertyGridItem, ...>, Item at +0x10c.
// Factory allocates 0x13c: XItem base 0x130 + three Vector3ComponentItem pointers +0x130..+0x138
// (constructor 0043d6c0 zeroes them; OnAddChildItem 0043dae0 fills them; update 0043d790 walks them).
class Vector3Item : public Vector3ItemBase {
public:
    Vector3ComponentItem* components[3];

    Vector3Item(const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>* property, CPropGrid* grid);
    virtual void update(RBX::SelectionGroup* group);    // Item slot 0: 0043d790
protected:
    virtual BOOL OnAfterEdit(CString& strValue);       // primary slot 37: 0043d710
    virtual void OnAddChildItem();                     // primary slot 51: 0043dae0
};

// RTTI 00814f24: EnumItem : XItem<int, CXTPPropertyGridItemEnum, EnumPropertyDescriptor>, Item at +0x114.
// Factory allocates 0x138 (== the XItem base); constructor 0043e3a0 adds one constraint per enum item.
typedef XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor> EnumItemBase;
class EnumItem : public EnumItemBase {
public:
    EnumItem(const RBX::Reflection::EnumPropertyDescriptor* property, CPropGrid* grid);
};

typedef XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor> StringItemBase;

// RTTI 00814c4c: RefItem : XItem<std::string, CXTPPropertyGridItem, PropertyDescriptor>, Item at +0x10c.
// Factory allocates 0x134 for a dynamic_cast RefPropertyDescriptor; constructor 0043db80 stores that
// descriptor again at +0x130 and makes the row read-only.
class RefItem : public StringItemBase {
public:
    const RBX::Reflection::RefPropertyDescriptor* refDescriptor;

    RefItem(const RBX::Reflection::RefPropertyDescriptor* property, CPropGrid* grid);
    virtual void OnValueChanged(CString value) {}       // primary slot 25: 0043dbf0
    virtual void update(RBX::SelectionGroup* group);   // Item slot 0: 0043dc00
};

// RTTI 00814dbc: ScriptItem : XItem<std::string, CXTPPropertyGridItem, PropertyDescriptor>, Item at +0x10c.
// Factory allocates 0x130 (== the XItem base) for one specific descriptor (00975770); constructor
// 0043df50 adds the expand button, removes the edit box and shows "(Script)".
class ScriptItem : public StringItemBase {
public:
    ScriptItem(const RBX::Reflection::PropertyDescriptor* property, CPropGrid* grid);
    virtual void OnValueChanged(CString value) {}       // primary slot 25: 0043dbf0 (folded with RefItem)
    virtual void update(RBX::SelectionGroup* group);   // Item slot 0: 0043dff0
protected:
    virtual void OnInplaceButtonDown(CXTPPropertyGridInplaceButton* pButton);  // primary slot 52: 0043e140
};

// RTTI 00815214 / 008150ac: ContentItem<T> : XItem<T, CXTPPropertyGridItem, TypedPropertyDescriptor<T> >.
// No own fields (Texture/Sound rows allocate 0x130 == the XItem base). Constructors 0043ea20 / 0043e840
// add a combo button and the constraints "Browse..." (image ID_FILE_OPEN) and "Clear" (data 1,
// image ID_EDIT_CLEAR). Slot 25 (0043e960, shared) dispatches on the chosen constraint; slot 62 is a
// new pure virtual (_purecall in both tables) implemented by TextureItem 00441d60 / SoundItem 00441bc0.
template<class T>
class ContentItem : public XItem<T, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<T> > {
    typedef XItem<T, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<T> > Base;
public:
    ContentItem(const RBX::Reflection::TypedPropertyDescriptor<T>* property, CPropGrid* grid)
        : Base(property, grid)
    {
        this->SetFlags(this->GetFlags() | xtpGridItemHasComboButton);
        this->GetConstraints()->AddConstraint("Browse...", 0, ID_FILE_OPEN);
        this->GetConstraints()->AddConstraint("Clear", 1, ID_EDIT_CLEAR);
    }
    virtual void OnValueChanged(CString value)
    {
        // 0043e960 numbers the T(value) temporary's unwind state before T()'s: default precedes case 1.
        switch (this->GetConstraints()->GetCurrent()) {
        case 0:
            browse();
            break;
        default:
            this->applyValue(T(value));
            break;
        case 1:
            this->applyValue(T());
            break;
        }
    }
    virtual void browse() = 0;
};

// RTTI 00815524: TextureItem : ContentItem<RBX::TextureId>; constructor 00440db0 shows "(Texture)".
class TextureItem : public ContentItem<RBX::TextureId> {
public:
    TextureItem(const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>* property, CPropGrid* grid);
    virtual void browse();                              // slot 62: 00441d60
};

// RTTI 008153b4: SoundItem : ContentItem<RBX::Soundscape::SoundId>; constructor 00440d30 shows "(Sound)".
class SoundItem : public ContentItem<RBX::Soundscape::SoundId> {
public:
    SoundItem(const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>* property, CPropGrid* grid);
    virtual void browse();                              // slot 62: 00441bc0
};
#include "RobloxResource.h"
#include "script/Script.h"
#include "CRobloxApp.h"
#include "v8datamodel/DataModel.h"
namespace RBX {
inline DataModel::Lock::Lock(const DataModel* dataModel) : lock(0) { doLock(dataModel); }
inline DataModel::Lock::Lock(boost::shared_ptr<const DataModel> dataModel) : lock(0) { doLock(dataModel.get()); }
inline void DataModel::Lock::doLock(const DataModel* dataModel) {
    if (dataModel) {
        mutex = dataModel->mutex;
        lock = new boost::recursive_mutex::scoped_lock(*mutex);
    }
}
inline DataModel::Lock::~Lock() { delete lock; }
}
template class boost::shared_ptr<boost::recursive_mutex>;
#include "CRobloxControlColorSelector.h"
#include <G3D/GImage.h>
#include "util/ImageContent.h"
#include "CSettingsPropGrid.h"
#include "v8datamodel/Selection.h"
#include "LuaHtmlBinder.h"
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
	if (change.addedItem)
		addInstance(change.addedItem);
	if (change.removedItem)
		removeInstance(change.removedItem);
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
	typedef boost::_bi::bind_t<bool, boost::_mfi::mf0<bool, Binder>, boost::_bi::list1<boost::_bi::value<Binder*> > >
	    OnChangeCall;
	typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, Binder>,
	    boost::_bi::list1<boost::_bi::value<boost::shared_ptr<Binder> > > >
	    UpdateCall;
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
