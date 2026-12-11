// =============================================================================
// Commands__BoolPropertyVerb.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Commands__BoolPropertyVerb.cpp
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

#include "StandardVerbs.h"
#include "v8datamodel/Workspace.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "Network/Players.h"
#include "util/Sound.h"
#include <stdexcept>
#include <boost/bind.hpp>

namespace RBX
{

inline const Name& Verb::getName() const { return name; }
void recordCameraHistory(const char*, const Instance*);

namespace Network
{
class Client { public: static bool clientIsPresent(const Instance*, bool); };
class Server { public: static bool serverIsPresent(const Instance*, bool); };
}

static __declspec(noinline) void checkRunPermissions(Instance* instance) {
    if (Network::Client::clientIsPresent(instance, true) && !Network::Server::serverIsPresent(instance, true)) {
        std::string message("Insufficinet permissions");
        throw std::runtime_error(message);
    }
}

bool __cdecl testBooleanProperty(const Name* name, boost::shared_ptr<Instance> item) {
    Reflection::PropertyIterator iter = item->findProperty(*name);
    if (iter != item->properties_end() && dynamic_cast<const Reflection::TypedPropertyDescriptor<bool>*>(&iter.getDescriptor()))
        if ((*iter).getValue<bool>()) return true;
    return false;
}

struct SetBooleanProperty {
    const Name* name;
    bool value;
    SetBooleanProperty(const Name* n, bool v) : name(n), value(v) {}
    void operator()(boost::shared_ptr<Instance>) const;
};

void SetBooleanProperty::operator()(boost::shared_ptr<Instance> item) const {
    Reflection::PropertyIterator iter = item->findProperty(*name);
    if (iter != item->properties_end() && dynamic_cast<const Reflection::TypedPropertyDescriptor<bool>*>(&iter.getDescriptor()))
        if ((*iter).getValue<bool>() != value) (*iter).setValue<bool>(value);
}

void BoolPropertyVerb::doIt(IDataState* state) {
    checkRunPermissions(dataModel);
    bool value = !isChecked();
    std::for_each(selection->selection->begin(), selection->selection->end(), SetBooleanProperty(&propertyName, value));
    recordCameraHistory(propertyName.c_str(), dataModel);
    state->setDirty(true);
}

bool BoolPropertyVerb::isChecked() const {
    return std::find_if(selection->selection->begin(), selection->selection->end(), boost::bind(testBooleanProperty, &propertyName, _1)) != selection->selection->end();
}

}

template class boost::_bi::value<RBX::Name const *>;
