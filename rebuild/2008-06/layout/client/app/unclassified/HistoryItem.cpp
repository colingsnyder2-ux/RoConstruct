#include "v8datamodel/HistoryRecord.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8tree/Instance.h"
#include <boost/bind.hpp>
#include <algorithm>
#include <deque>

static __forceinline RBX::HistoryItem* lookup(RBX::HistoryRecord* record, RBX::Instance* object)
{
    RBX::HistoryRecord::iterator it = record->find(object);
    if (it == record->end()) return NULL;
    return &it->second;
}

void RBX::HistoryItem::play()
{
    switch (kind) {
    case 1:
        std::for_each(properties.begin(), properties.end(), boost::bind(&HistoryItem::applyProperty, this, _1));
        object->setParent(parent.get());
        break;
    case 2:
        std::for_each(properties.begin(), properties.end(), boost::bind(&HistoryItem::applyProperty, this, _1));
        break;
    case 3:
        object->setParent(NULL);
        break;
    }
}

void RBX::HistoryItem::unplay()
{
    std::deque<HistoryItem*> pending;
    std::list<HistoryRecord*>::iterator it = service->backward;
    while (it != service->history.begin()) {
        --it;
        HistoryItem* item = lookup(*it, object.get());
        if (item) {
            if (item->kind == 1) {
                item->play();
                break;
            }
            pending.push_back(item);
        }
    }
    while (!pending.empty()) {
        pending.back()->play();
        pending.pop_back();
    }
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::HistoryItem *> >;
template class std::_Deque_const_iterator<RBX::HistoryItem *,std::allocator<RBX::HistoryItem *>,1>;
template class std::_Deque_iterator<RBX::HistoryItem *,std::allocator<RBX::HistoryItem *>,1>;
template class std::deque<RBX::HistoryItem *,std::allocator<RBX::HistoryItem *> >;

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

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::_mfi::mf1<void,RBX::HistoryItem,RBX::Reflection::Property const &>;
