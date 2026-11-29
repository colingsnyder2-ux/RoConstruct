// =============================================================================
// Instance__InstanceChildListener.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/Instance__InstanceChildListener.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8tree/InstanceEvents.h"

namespace RBX
{
class RaiseDescendentAdded2 {
    const Instance* notifier;
    Listener<Instance, DescendantAdded>* listener;
public:
    RaiseDescendentAdded2(const Instance* notifier, Listener<Instance, DescendantAdded>* listener)
        : notifier(notifier), listener(listener) {}
    void operator()(Instance* instance) {
        const Instance* receiver = notifier;
        Instance* parent = instance->parent;
        receiver->Notifier<Instance, DescendantAdded>::raise(DescendantAdded(instance, parent), listener);
        instance->for_eachChild(*this);
    }
};

void Instance::onAddListener(Listener<Instance, DescendantAdded>* listener) const {
    for_eachChild(RaiseDescendentAdded2(this, listener));
}

void Instance::onAddListener(Listener<Instance, ChildAdded>* listener) const {
    if (children) {
        boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > values = children.read();
        std::vector<boost::shared_ptr<Instance> >::const_iterator end = values->end();
        std::vector<boost::shared_ptr<Instance> >::const_iterator it = values->begin();
        for (; it != end; ++it)
            Notifier<Instance, ChildAdded>::raise(ChildAdded(it->get()), listener);
    }
}
}
