// =============================================================================
// Commands__ControllerApply.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Commands__ControllerApply.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "StandardVerbs.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/PVInstance.h"

namespace RBX
{
struct DifferentController {
    Controller::ControllerType value;
    explicit DifferentController(Controller::ControllerType value) : value(value) {}
    bool operator()(PVInstance* item) const { return item->getControllerType() != value; }
};

static __declspec(noinline) void setController(Controller::ControllerType value, PVInstance* item)
{
    item->setControllerType(value);
}

struct ApplyController {
    void (*fn)(Controller::ControllerType, PVInstance*);
    Controller::ControllerType value;
    explicit ApplyController(Controller::ControllerType value) : fn(setController), value(value) {}
    void operator()(PVInstance* item) const { fn(value, item); }
};

template<class T> T* FilteredSelection<T>::findDifferent(Controller::ControllerType value)
{
    typename std::vector<T*>::iterator found = std::find_if(
        filteredSelection.begin(), filteredSelection.end(), DifferentController(value));
    return found != filteredSelection.end() ? *found : NULL;
}

template PVInstance* FilteredSelection<PVInstance>::findDifferent(Controller::ControllerType);

void ControllerCommand::applyController(int type)
{
    FilteredSelection<PVInstance>* selected = ServiceProvider::create<FilteredSelection<PVInstance> >(
        static_cast<const ServiceProvider*>(dataModel));
    Controller::ControllerType desired = static_cast<Controller::ControllerType>(type);
    Controller::ControllerType value = selected->findDifferent(desired) ? desired : Controller::NO_CONTROLLER;
    std::for_each(selected->items().begin(), selected->items().end(), ApplyController(value));
}
}
