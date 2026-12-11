// =============================================================================
// PropGrid__AppUnit438PropGrid.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/PropGrid__AppUnit438PropGrid.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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

int CPropGrid::OnCreate(LPCREATESTRUCT)
{
    if (Default() == -1) return -1;
    SetTheme((XTPPropertyGridPaintTheme)6);
    XTPImageManager()->InternalAddRef();
    SetImageManager(XTPImageManager());
    return 0;
}

CXTPPropertyGridItem* CPropGrid::getCategory(const RBX::Name& name)
{
    CXTPPropertyGridItem* category = FindItem(name.c_str());
    if (!category) {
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
    if (!dirty) {
        std::map<const RBX::Reflection::PropertyDescriptor*, Item*>::const_iterator found =
            propertyItems.find(&event.getDescriptor());
        if (found != propertyItems.end()) pendingItems.insert(found->second);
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

CPropGrid::Item::Item(const RBX::Reflection::PropertyDescriptor* descriptor, CPropGrid* owner)
    : grid(owner)
{
    addClass(&descriptor->owner);
}

void CPropGrid::Item::addClass(const RBX::Reflection::ClassDescriptor* descriptor)
{
    classes.push_back(descriptor);
    std::for_each(descriptor->derivedClasses_begin(), descriptor->derivedClasses_end(),
                  boost::bind(&Item::addClass, this, _1));
}

namespace RBX
{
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
template XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::XItem(
    const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>*, CPropGrid*);
template XItem<RBX::TextureId, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId> >::XItem(
    const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>*, CPropGrid*);

template void CPropGrid::addItem(XBoolItem*);
template void CPropGrid::addItem(XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >*);
template void CPropGrid::addItem(XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor>*);
template void CPropGrid::addItem(XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >*);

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
std::string XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::getValue(RBX::Instance* instance)
{
    RBX::DataModel::Lock lock(grid->dataModel);
    return descriptor->getStringValue(instance);
}

template<>
void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::writeValue(RBX::Instance* instance, const std::string& value)
{
    RBX::DataModel::Lock lock(grid->dataModel);
    descriptor->setStringValue(instance, value);
}

template<class T, class GridItem, class Descriptor>
void XItem<T, GridItem, Descriptor>::update(RBX::SelectionGroup* group)
{
    T value;
    bool found = false;
    const RBX::SelectionGroup::iterator groupEnd = group->end();
    for (std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator it = classes.begin(), end = classes.end(); it != end; ++it) {
        const RBX::Reflection::ClassDescriptor* descriptor = *it;
        RBX::SelectionGroup::iterator instances = group->find(descriptor);
        if (instances == groupEnd)
            continue;
        for (std::vector<boost::shared_ptr<RBX::Instance> >::iterator i = instances->second.begin(), iend = instances->second.end(); i != iend; ++i) {
            if (!found) {
                value = getValue(i->get());
                displayValue(value);
            } else if (!equalValues(value, getValue(i->get()))) {
                CXTPPropertyGridItem::SetValue("");
                SetHidden(FALSE);
                return;
            }
            found = true;
        }
    }
    SetHidden(!found);
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template bool XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::getValue(RBX::Instance*);
template float XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::getValue(RBX::Instance*);
template int XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::getValue(RBX::Instance*);
template G3D::Vector3 XItem<G3D::Vector3, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::getValue(RBX::Instance*);
template RBX::Soundscape::SoundId XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::getValue(RBX::Instance*);   // 0043cb00, byte-proved

template<>
void XItem<RBX::Soundscape::SoundId, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId> >::update(RBX::SelectionGroup* group)
{
    RBX::Soundscape::SoundId value;
    bool found = false;
    const RBX::SelectionGroup::iterator groupEnd = group->end();
    for (std::vector<const RBX::Reflection::ClassDescriptor*>::iterator it = classes.begin(), end = classes.end(); it != end; ++it) {
        const RBX::Reflection::ClassDescriptor* descriptor = *it;
        RBX::SelectionGroup::iterator instances = group->find(descriptor);
        if (instances == groupEnd)
            continue;
        for (std::vector<boost::shared_ptr<RBX::Instance> >::iterator i = instances->second.begin(), iend = instances->second.end(); i != iend; ++i) {
            if (!found) {
                value = getValue(i->get());
                displayValue(value);
            } else if (!equalValues(value, getValue(i->get()))) {
                CXTPPropertyGridItem::SetValue("");
                SetHidden(FALSE);
                return;
            }
            found = true;
        }
    }
    SetHidden(!found);
}

template void XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::update(RBX::SelectionGroup*);
template void XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >::update(RBX::SelectionGroup*);
template void XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >::update(RBX::SelectionGroup*);
template void XItem<int, CXTPPropertyGridItemEnum, RBX::Reflection::EnumPropertyDescriptor>::update(RBX::SelectionGroup*);
template void XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >::update(RBX::SelectionGroup*);
template void XItem<G3D::Vector3, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::update(RBX::SelectionGroup*);
template void XItem<RBX::BrickColor, CPropertyGridItemBrickColor, RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor> >::update(RBX::SelectionGroup*);

template void XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >::OnValueChanged(CString);
template void XItem<RBX::BrickColor, CPropertyGridItemBrickColor, RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor> >::OnValueChanged(CString);
template void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::OnValueChanged(CString);
template void XItem<G3D::Vector3, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3> >::OnValueChanged(CString);
template void XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>::update(RBX::SelectionGroup*);

typedef boost::_bi::bind_t<RBX::Instance*, boost::_mfi::cmf0<RBX::Instance*, boost::shared_ptr<RBX::Instance> >,
                           boost::_bi::list1<boost::arg<1> > > PropGridInstanceGetBind;
typedef std::vector<boost::shared_ptr<RBX::Instance> >::iterator PropGridInstanceIterator;

typedef XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor> PropGridStringItem;
typedef boost::_bi::value<PropGridStringItem*> PropGridStringItemValue;
typedef boost::_bi::list3<PropGridStringItemValue, PropGridInstanceGetBind, boost::_bi::value<std::string> > PropGridStringWriteList;
typedef boost::_bi::bind_t<void, boost::_mfi::mf2<void, PropGridStringItem, RBX::Instance*, const std::string&>,
                           PropGridStringWriteList> PropGridStringWrite;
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
template PropGridColor3Write std::for_each<PropGridInstanceIterator, PropGridColor3Write>(
    PropGridInstanceIterator, PropGridInstanceIterator, PropGridColor3Write);
