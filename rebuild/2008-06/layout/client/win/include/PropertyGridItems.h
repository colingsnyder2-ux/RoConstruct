// PropertyGridItems.h
// Declares XItem, XBoolItem, XBrickColorItem, Vector3ComponentItem.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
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
