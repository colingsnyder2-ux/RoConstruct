// =============================================================================
// HistoryItemState.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/HistoryItemState.cpp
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

#include "v8datamodel/HistoryRecord.h"
#include "v8tree/Instance.h"
#include <algorithm>
#include <boost/bind.hpp>

template<>
inline RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator&
RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator::operator++()
{
    ++iter;
    return *this;
}

void RBX::HistoryItem::reset()
{
    parent.reset();
    properties.clear();
    kind = kind == 1 ? 0 : 3;
}

void RBX::HistoryItem::update(const Reflection::PropertyDescriptor* property)
{
    captureProperty(property);
    if (kind != 1) {
        kind = 2;
        return;
    }
    if (property == &Instance::propParent) parent = shared_from(object->getParent());
}

void RBX::HistoryItem::captureAll()
{
    std::for_each(object->properties_begin(), object->properties_end(), boost::bind(&HistoryItem::capture, this, _1));
    parent = shared_from(object->getParent());
    kind = 1;
}

void RBX::HistoryItem::capture(const Reflection::Property& property)
{
    const Reflection::PropertyDescriptor* descriptor = &property.getDescriptor();
    if (descriptor != &Instance::propParent) captureProperty(descriptor);
}

template class boost::_mfi::mf1<void,RBX::HistoryItem,RBX::Reflection::Property const &>;
