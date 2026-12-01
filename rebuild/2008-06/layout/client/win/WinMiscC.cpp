// 2008-06 native rows of the reflection-metadata unit inside the application range 00440000..00444000 (inactive).
// Verified by tests/record_native_app_unit440.py. Every header is read-only here: reflection/Metadata.h (Reflection
// 0x134 with the Classes child at +0x130), v8tree/Instance.h (findFirstChildOfType, findFirstChildByName 00557950)
// and reflection/reflection.h (MemberDescriptor: name +4, owner +0xc).
//
// The original unit runs 00442f90..0044521f: askAddChild bodies, the FactoryProduct<Reflection> constructor and
// destructor, Classes::lookup 00443140, Reflection::lookup 00443210, the reflection descriptor instances of the
// metadata properties, findFirstChildOfType<C> 004436e0 / 00443780 / 00443820 / 004438c0 and the member lookups
// 00443ab0 / 00443b00 / 00443b50, then the MergeBinder rows and Reflection::load / singleton.
//
// This file adds what the committed Metadata*.cpp sources do not define:
//   * the member lookups Reflection::lookup(const PropertyDescriptor& / FunctionDescriptor& / SignalDescriptor&),
//     which reflection/Metadata.h declares: the owner class (descriptor.owner.name, +0xc then +4) is looked up in the
//     Classes child (+0x130), then its Properties / Functions / Events child (findFirstChildOfType), then the member
//     by its own name (+4). Each body is 73 bytes and ends in a tail call;
//   * the explicit instantiations of Instance::findFirstChildOfType<Classes / Properties / Functions / Events>, which
//     the original emits in this unit (the RTTI each one dynamic_casts to names the class).
#include "reflection/Metadata.h"
#include "reflection/reflection.h"

namespace RBX { namespace Metadata {

// The class lookup is Reflection::lookup(owner, false) 00443210 with Classes::lookup 00443140 inlined (the recorder
// compiles this file after the committed MetadataClassesLookup.cpp / MetadataReflectionLookup.cpp in one generated
// unit, as in the original): the classes == NULL branch materializes NULL before the shared test (xor eax, eax;
// test eax, eax), which a direct `classes ? classes->findFirstChildByName(...) : NULL` does not reproduce.
RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::PropertyDescriptor& descriptor) const
{
    if (RBX::Reflection::Metadata::Class* item = lookup(descriptor.owner, false))
        if (RBX::Reflection::Metadata::Properties* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Properties>())
            return static_cast<RBX::Reflection::Metadata::Member*>(members->findFirstChildByName(descriptor.name.toString()));
    return NULL;
}

RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::FunctionDescriptor& descriptor) const
{
    if (RBX::Reflection::Metadata::Class* item = lookup(descriptor.owner, false))
        if (RBX::Reflection::Metadata::Functions* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Functions>())
            return static_cast<RBX::Reflection::Metadata::Member*>(members->findFirstChildByName(descriptor.name.toString()));
    return NULL;
}

RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::SignalDescriptor& descriptor) const
{
    if (RBX::Reflection::Metadata::Class* item = lookup(descriptor.owner, false))
        if (RBX::Reflection::Metadata::Events* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Events>())
            return static_cast<RBX::Reflection::Metadata::Member*>(members->findFirstChildByName(descriptor.name.toString()));
    return NULL;
}

}} // namespace RBX::Metadata

template RBX::Reflection::Metadata::Classes* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Classes>() const;
template RBX::Reflection::Metadata::Properties* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Properties>() const;
template RBX::Reflection::Metadata::Functions* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Functions>() const;
template RBX::Reflection::Metadata::Events* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Events>() const;

// Inactive 2008-06 recovery of the CPropGrid translation unit rows in 00438000..0043c000
// (one TU, as the original lays them out: CPropGrid members, CPropGrid::Item, SelectionGroup::remove,
// the addItem<Editor> attachments and the XItem<T> constructors).
// Built against the committed native headers, all included read-only: CPropGrid.h, SelectionGroup.h,
// PropertyGridItems.h, v8datamodel/DataModel.h, v8tree/Instance.h, v8tree/PropertyChanged.h.
// Other emitted rows remain useful near matches, not proof.
// Flags: the XItem constructors call std::string::c_str through its import (0043a119), hence std-noinline-string.
#include "PropertyGridItems.h"
#include "CPropertyGridItemBrickColor.h"
#include "v8datamodel/BrickColor.h"
#include "util/TextureId.h"
#include "util/Sound.h"
#include "SelectionGroup.h"
#include "reflection/object.h"
#include "util/Name.h"
#include "v8tree/Instance.h"
#include "v8tree/PropertyChanged.h"
#include "v8datamodel/DataModel.h"
#include "../../../native-classes/DataModelLock.cpp"
#include <G3D/Color3.h>
#include <G3D/Vector3.h>
#include <algorithm>
#include <functional>
#include <boost/bind.hpp>

BEGIN_MESSAGE_MAP(CPropGrid, CXTPPropertyGrid)
    ON_WM_CREATE()
    ON_MESSAGE(WM_USER + 101, OnUpdate)
END_MESSAGE_MAP()

// 004385f0: WM_CREATE handler (message map 008145dc).
int CPropGrid::OnCreate(LPCREATESTRUCT)
{
    if (Default() == -1) return -1;
    SetTheme((XTPPropertyGridPaintTheme)6);
    XTPImageManager()->InternalAddRef();
    SetImageManager(XTPImageManager());
    return 0;
}

// 00438630
CXTPPropertyGridItem* CPropGrid::getCategory(const RBX::Name& name)
{
    CXTPPropertyGridItem* category = FindItem(name.c_str());
    if (!category) {
        category = AddCategory(name.c_str());
        category->Expand();
    }
    return category;
}

// 004391d0 (and the virtual-call thunk 00438010 for &CPropGrid::addProperty, slot 90)
void CPropGrid::rebuild(const RBX::Reflection::ClassDescriptor* descriptor)
{
    boost::recursive_mutex::scoped_lock lock(RBX::Reflection::sync());
    std::for_each(descriptor->derivedClasses_begin(), descriptor->derivedClasses_end(),
                  boost::bind(&CPropGrid::rebuild, this, _1));
    std::for_each(descriptor->RBX::Reflection::PropertyContainer::descriptors_begin(),
                  descriptor->RBX::Reflection::PropertyContainer::descriptors_end(),
                  boost::bind(&CPropGrid::addProperty, this, descriptor, _1));
}

// 00439370
void CPropGrid::onEvent(const RBX::Instance*, RBX::PropertyChanged event)
{
    boost::recursive_mutex::scoped_lock lock(mutex);
    if (!dirty) {
        std::map<const RBX::Reflection::PropertyDescriptor*, Item*>::const_iterator found =
            propertyItems.find(&event.getDescriptor());
        if (found != propertyItems.end()) pendingItems.insert(found->second);
        requestUpdate();
    }
}

// 00439cd0
void CPropGrid::removeInstance(boost::shared_ptr<RBX::Instance> instance)
{
    RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::disconnect(instance, this);
    groups.remove(instance.get());
}

// 00439d70: WM_USER+101 handler.
LRESULT CPropGrid::OnUpdate(WPARAM, LPARAM)
{
    if (items.size() == 0) {
        CXTPPropertyGridUpdateContext context;
        BeginUpdate(context);
        rebuild(&RBX::Reflection::ClassDescriptor::rootDescriptor());
        EndUpdate(context);
    }
    std::vector<Item*> all;
    std::set<Item*> pending;
    {
        boost::recursive_mutex::scoped_lock lock(mutex);
        if (dirty) {
            all = items;
            dirty = false;
        } else {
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
    for (int i = 0; i < GetCategories()->GetCount(); ++i) {
        CXTPPropertyGridItem* category = GetCategories()->GetAt(i);
        CXTPPropertyGridItems* children = category->GetChilds();
        bool hidden = true;
        for (int j = 0; j < children->GetCount(); ++j) {
            if (!children->GetAt(j)->IsHidden()) {
                hidden = false;
                break;
            }
        }
        category->SetHidden(hidden);
    }
    // The original calls 0x6fb910, CXTPPropertyGrid::Refresh (the XTP recipe body is exact there), not
    // RedrawControl: both are 5-byte calls, so a relocation-masked compare cannot tell them apart.
    Refresh();
    return 0;
}

// 0043a070
CPropGrid::Item::Item(const RBX::Reflection::PropertyDescriptor* descriptor, CPropGrid* owner)
    : grid(owner)
{
    addClass(&descriptor->owner);
}

// 00439600
void CPropGrid::Item::addClass(const RBX::Reflection::ClassDescriptor* descriptor)
{
    classes.push_back(descriptor);
    std::for_each(descriptor->derivedClasses_begin(), descriptor->derivedClasses_end(),
                  boost::bind(&Item::addClass, this, _1));
}

namespace RBX {
// 00439660
void SelectionGroup::remove(Instance* instance)
{
    const Reflection::ClassDescriptor* key = &instance->getDescriptor();
    iterator found = find(key);
    if (found != end()) {
        std::vector<boost::shared_ptr<Instance> >::iterator current =
            std::find(found->second.begin(), found->second.end(), shared_from(instance));
        if (current != found->second.end()) found->second.erase(current);
    }
}
}

// XItem<T> constructors 0043a0f0 (bool), 0043a650 (float), 0043ab10 (int), 0043af00 (Color3), 0043b860 (string).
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
// 0043c020 (Vector3), 0043c440 (enum), 0043c9b0 (SoundId), 0043cfa0 (TextureId); BrickColor 0043b400 is the explicit
// specialization in PropertyGridItems2008.cpp.
template XItem<G3D::Vector3, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::XItem(
    const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>*, CPropGrid*);
template XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor>::XItem(
    const RBX::Reflection::EnumPropertyDescriptor*, CPropGrid*);
template XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::XItem(
    const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>*, CPropGrid*);
template XItem<RBX::TextureId, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> >::XItem(
    const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>*, CPropGrid*);

// CPropGrid::addItem<Editor> 00439810 (XBoolItem), 00439940 (Color3), 00439a70 (enum), 00439ba0 (float).
template void CPropGrid::addItem(XBoolItem*);
template void CPropGrid::addItem(XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >*);
template void CPropGrid::addItem(XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor>*);
template void CPropGrid::addItem(XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >*);

// XItem<T>::getValue (non-virtual): the selected instance's value under the DataModel lock.
// 0043a1e0 (bool), 0043a730 (float), 0043abc0 (int), 0043c0d0 (Vector3), 0043b510 (Color3; the BrickColor update
// 0043b5b0 calls the same folded body); enum 0043c510 and string 0043b930 are specialized below.
template<class T, class GridItem, class Descriptor>
T XItem<T, GridItem, Descriptor>::getValue(RBX::Instance* instance)
{
    RBX::DataModel::Lock lock(grid->dataModel);
    return descriptor->getValue(instance);
}

// 0043c510: EnumPropertyDescriptor::getEnumValue (descriptor slot 14).
template<>
int XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor>::getValue(RBX::Instance* instance)
{
    RBX::DataModel::Lock lock(grid->dataModel);
    return descriptor->getEnumValue(instance);
}

// 0043b930: string rows read through PropertyDescriptor::getStringValue (descriptor slot 7).
template<>
std::string XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::getValue(RBX::Instance* instance)
{
    RBX::DataModel::Lock lock(grid->dataModel);
    return descriptor->getStringValue(instance);
}

// 0043b9d0: string rows write through PropertyDescriptor::setStringValue (descriptor slot 8).
template<>
void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::writeValue(RBX::Instance* instance, const std::string& value)
{
    RBX::DataModel::Lock lock(grid->dataModel);
    descriptor->setStringValue(instance, value);
}

// XItem<T>::update (CPropGrid::Item slot 0): shows the common value of every selected instance of the
// row's classes, or an empty value when they differ; hides the row when nothing is selected.
// 0043a3b0 (bool), 0043a870 (float), 0043ac60 (int), 0043b0d0 (Color3), 0043b5b0 (BrickColor),
// 0043bc20 (string), 0043c170 (Vector3), 0043c6a0 (enum).
template<class T, class GridItem, class Descriptor>
void XItem<T, GridItem, Descriptor>::update(RBX::SelectionGroup* group)
{
    // value is constructed before found is cleared (0043b5d1: BrickColor 0xc2 store, then found = 0).
    T value;
    bool found = false;
    // The originals read group's end iterator once, before the loop (0043a3c2).
    const RBX::SelectionGroup::iterator groupEnd = group->end();
    // Iterator constness is codegen evidence: const outer / non-const inner is the only combination that
    // reproduces the outer-loop reload order (this, then end) of all eight instantiations (0043a5e1, 0043b319).
    for (std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator it = classes.begin(), end = classes.end(); it != end; ++it) {
        // The class key is copied to a local first (0043a43a: mov ecx, [ebx]; find takes its address).
        const RBX::Reflection::ClassDescriptor* descriptor = *it;
        RBX::SelectionGroup::iterator instances = group->find(descriptor);
        if (instances == groupEnd)
            continue;
        for (std::vector<boost::shared_ptr<RBX::Instance> >::iterator i = instances->second.begin(), iend = instances->second.end(); i != iend; ++i) {
            if (!found) {
                value = getValue(i->get());
                displayValue(value);
            } else if (!equalValues(value, getValue(i->get()))) {
                // Non-virtual SDK call in every instantiation (0043a618, 0043b350, 0043bf0f: call 007119f0).
                CXTPPropertyGridItem::SetValue("");
                SetHidden(FALSE);
                return;
            }
            found = true;
        }
    }
    SetHidden(!found);
}

template bool XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::getValue(RBX::Instance*);
template float XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::getValue(RBX::Instance*);
template int XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::getValue(RBX::Instance*);
template G3D::Vector3 XItem<G3D::Vector3, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::getValue(RBX::Instance*);
template RBX::Soundscape::SoundId XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::getValue(RBX::Instance*);   // 0043cb00, byte-proved

template void XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::update(RBX::SelectionGroup*);
template void XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::update(RBX::SelectionGroup*);
template void XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::update(RBX::SelectionGroup*);
template void XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor>::update(RBX::SelectionGroup*);
template void XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >::update(RBX::SelectionGroup*);
template void XItem<G3D::Vector3, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::update(RBX::SelectionGroup*);
template void XItem<RBX::BrickColor, CPropertyGridItemBrickColor, RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor> >::update(RBX::SelectionGroup*);

// XItem<T>::OnValueChanged (primary slot 25, inline in PropertyGridItems.h): 004414e0 (Color3), 00441560 (BrickColor),
// 004415d0 (string), 00441660 (Vector3).
template void XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >::OnValueChanged(CString);
template void XItem<RBX::BrickColor, CPropertyGridItemBrickColor, RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor> >::OnValueChanged(CString);
template void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::OnValueChanged(CString);
template void XItem<G3D::Vector3, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::OnValueChanged(CString);
template void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::update(RBX::SelectionGroup*);

// XItem<T>::applyValue writes the value to every selected instance with
//   std::for_each(instances.begin(), instances.end(),
//                 boost::bind(&XItem::writeValue, this, boost::bind(&boost::shared_ptr<RBX::Instance>::get, _1), value));
// (PropertyGridItems2008.cpp). The string, SoundId and Color3 instantiations of that call's helpers lie in this unit's
// address range; callers: string applyValue 0043fc00 (bind 0043fe5d, for_each 0043fe9e), SoundId 0043e4c0 (bind
// 0043e730, for_each 0043e771), Color3 0043f530 / 0043ff70 (for_each 0043f7cb / 0044020b).
// Layout evidence: bind_t = { mf2 member pointer (8 B, multiple-inheritance XItem), value<XItem*>, the inner
// bind_t<Instance*, cmf0<Instance*, shared_ptr<Instance> >, list1<arg<1> > > (8 B), value<T> } and checked vector
// iterators of 8 B (for_each reads first/last at +0x24/+0x2c).
typedef boost::_bi::bind_t<RBX::Instance*, boost::_mfi::cmf0<RBX::Instance*, boost::shared_ptr<RBX::Instance> >,
                           boost::_bi::list1<boost::arg<1> > > PropGridInstanceGetBind;
typedef std::vector<boost::shared_ptr<RBX::Instance> >::iterator PropGridInstanceIterator;

typedef XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor> PropGridStringItem;
typedef boost::_bi::value<PropGridStringItem*> PropGridStringItemValue;
typedef boost::_bi::list3<PropGridStringItemValue, PropGridInstanceGetBind, boost::_bi::value<std::string> > PropGridStringWriteList;
typedef boost::_bi::bind_t<void, boost::_mfi::mf2<void, PropGridStringItem, RBX::Instance*, const std::string&>,
                           PropGridStringWriteList> PropGridStringWrite;
// 0043ba60: storage3 constructor; 0043bad0: list3 constructor; 0043bb50: boost::bind; 0043bf60: std::for_each.
template boost::_bi::storage3<PropGridStringItemValue, PropGridInstanceGetBind, boost::_bi::value<std::string> >::storage3(
    PropGridStringItemValue, PropGridInstanceGetBind, boost::_bi::value<std::string>);
template PropGridStringWriteList::list3(PropGridStringItemValue, PropGridInstanceGetBind, boost::_bi::value<std::string>);
template PropGridStringWrite boost::bind<void, PropGridStringItem, RBX::Instance*, const std::string&,
                                        PropGridStringItem*, PropGridInstanceGetBind, std::string>(
    void (PropGridStringItem::*)(RBX::Instance*, const std::string&), PropGridStringItem*, PropGridInstanceGetBind, std::string);
template PropGridStringWrite std::for_each<PropGridInstanceIterator, PropGridStringWrite>(
    PropGridInstanceIterator, PropGridInstanceIterator, PropGridStringWrite);

typedef XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> > PropGridSoundItem;
typedef boost::_bi::value<PropGridSoundItem*> PropGridSoundItemValue;
typedef boost::_bi::list3<PropGridSoundItemValue, PropGridInstanceGetBind, boost::_bi::value<RBX::Soundscape::SoundId> > PropGridSoundWriteList;
typedef boost::_bi::bind_t<void, boost::_mfi::mf2<void, PropGridSoundItem, RBX::Instance*, const RBX::Soundscape::SoundId&>,
                           PropGridSoundWriteList> PropGridSoundWrite;
// 0043ca80: storage3 constructor; 0043cba0: list3 constructor; 0043d0e0: boost::bind; 0043d1d0: std::for_each.
template boost::_bi::storage3<PropGridSoundItemValue, PropGridInstanceGetBind, boost::_bi::value<RBX::Soundscape::SoundId> >::storage3(
    PropGridSoundItemValue, PropGridInstanceGetBind, boost::_bi::value<RBX::Soundscape::SoundId>);
template PropGridSoundWriteList::list3(PropGridSoundItemValue, PropGridInstanceGetBind, boost::_bi::value<RBX::Soundscape::SoundId>);
template PropGridSoundWrite boost::bind<void, PropGridSoundItem, RBX::Instance*, const RBX::Soundscape::SoundId&,
                                       PropGridSoundItem*, PropGridInstanceGetBind, RBX::Soundscape::SoundId>(
    void (PropGridSoundItem::*)(RBX::Instance*, const RBX::Soundscape::SoundId&), PropGridSoundItem*, PropGridInstanceGetBind,
    RBX::Soundscape::SoundId);
template PropGridSoundWrite std::for_each<PropGridInstanceIterator, PropGridSoundWrite>(
    PropGridInstanceIterator, PropGridInstanceIterator, PropGridSoundWrite);

typedef XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> > PropGridColor3Item;
typedef boost::_bi::bind_t<void, boost::_mfi::mf2<void, PropGridColor3Item, RBX::Instance*, const G3D::Color3&>,
                           boost::_bi::list3<boost::_bi::value<PropGridColor3Item*>, PropGridInstanceGetBind,
                                             boost::_bi::value<G3D::Color3> > > PropGridColor3Write;
// 0043b390: std::for_each (its bind/list3 helpers are inlined into the callers).
template PropGridColor3Write std::for_each<PropGridInstanceIterator, PropGridColor3Write>(
    PropGridInstanceIterator, PropGridInstanceIterator, PropGridColor3Write);
