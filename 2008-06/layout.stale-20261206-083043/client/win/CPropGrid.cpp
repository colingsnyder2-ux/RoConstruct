// =============================================================================
// CPropGrid.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/CPropGrid.cpp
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

#include "PropertyGridItems2008.h"
#include "script/Script.h"
#include "v8datamodel/DataModel.h"
#include "../../../../native-classes/DataModelLock.cpp"
#include <algorithm>
#include <functional>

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
    Refresh();
    return 0;
}

void CPropGrid::addProperty(const RBX::Reflection::ClassDescriptor* descriptor,
                            const RBX::Reflection::PropertyDescriptor* property)
{
    if (property->owner != *descriptor)
        return;
    // INFERRED: inline bIsPublic test (bit 0 of the byte at +0x10, 00440e64), the same codegen analog as
    if (!(reinterpret_cast<const unsigned char*>(property)[0x10] & 1))
        return;

    if (const RBX::Reflection::TypedPropertyDescriptor<bool>* typed =
            dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<bool>*>(property)) {
        addItem(new XBoolItem(typed, this));
        return;
    }
    if (const RBX::Reflection::TypedPropertyDescriptor<float>* typed =
            dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<float>*>(property)) {
        addItem(new XItem<float, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<float> >(typed, this));
        return;
    }
    if (const RBX::Reflection::TypedPropertyDescriptor<int>* typed =
            dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<int>*>(property)) {
        addItem(new XItem<int, CXTPPropertyGridItem, RBX::Reflection::TypedPropertyDescriptor<int> >(typed, this));
        return;
    }
    if (const RBX::Reflection::TypedPropertyDescriptor<G3D::Color3>* typed =
            dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<G3D::Color3>*>(property)) {
        addItem(new XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >(typed, this));
        return;
    }
    if (const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>* typed =
            dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<RBX::BrickColor>*>(property)) {
        addItem(new XBrickColorItem(typed, this));
        return;
    }
    if (const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>* typed =
            dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>*>(property)) {
        addItem(new Vector3Item(typed, this));
        return;
    }
    if (const RBX::Reflection::EnumPropertyDescriptor* typed =
            dynamic_cast<const RBX::Reflection::EnumPropertyDescriptor*>(property)) {
        addItem(new EnumItem(typed, this));
        return;
    }
    if (const RBX::Reflection::RefPropertyDescriptor* typed =
            dynamic_cast<const RBX::Reflection::RefPropertyDescriptor*>(property)) {
        addItem(new RefItem(typed, this));
        return;
    }
    if (property == &RBX::Script::prop_EmbeddedSourceCode) {
        addItem(new ScriptItem(property, this));
        return;
    }
    if (const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>* typed =
            dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<RBX::TextureId>*>(property)) {
        addItem(new TextureItem(typed, this));
        return;
    }
    if (const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>* typed =
            dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<RBX::Soundscape::SoundId>*>(property)) {
        addItem(new SoundItem(typed, this));
        return;
    }
    if (property->hasStringValue())
        addItem(new XItem<std::string, CXTPPropertyGridItem, RBX::Reflection::PropertyDescriptor>(property, this));
}
