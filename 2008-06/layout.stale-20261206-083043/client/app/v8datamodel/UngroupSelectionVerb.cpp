// =============================================================================
// Commands__UngroupSelectionVerb.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Commands__UngroupSelectionVerb.cpp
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
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/ModelInstance.h"
#include "Network/Players.h"
#include "util/Sound.h"
#include <boost/bind.hpp>
#include <stdexcept>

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
struct UngroupOperation {
    std::vector<Instance*>* children;
    bool* changed;
    UngroupOperation(std::vector<Instance*>& c, bool& b) : children(&c), changed(&b) {}
    void operator()(const boost::shared_ptr<Instance>&) const;
};

// INFERRED: implementation shape consistent with ungroup semantics (move children up, clear model, mark changed); see experiments/overlays/studio-verbs-ungroup evidence copy.
void UngroupOperation::operator()(const boost::shared_ptr<Instance>& item) const {
    if (item->numChildren() > 0) {
        for (unsigned int i = 0; i < item->numChildren(); ++i) {
            Instance* child = item->getChild(i);
            children->push_back(child);
        }
        item->removeAllChildren();
        item->setParent(NULL);
        *changed = true;
    }
}

void UngroupSelectionVerb::doIt(IDataState* state) {
    checkRunPermissions(dataModel);
    FilteredSelection<ModelInstance>* models = ServiceProvider::create<FilteredSelection<ModelInstance> >(static_cast<const ServiceProvider*>(dataModel));
    std::vector<boost::shared_ptr<Instance> > stable;
    for (std::vector<ModelInstance*>::const_iterator iter = models->items().begin(); iter != models->items().end(); ++iter) {
        Instance* current = *iter;
        stable.push_back(current->shared_from_this());
    }
    std::vector<Instance*> children;
    bool changed = false;
    std::for_each(stable.begin(), stable.end(), UngroupOperation(children, changed));
    if (changed) {
        models->rootSelection->setSelection(children.begin(), children.end());
        ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel))->playSound(PING_SOUND);
    }
    recordCameraHistory(getName().c_str(), workspace.get());
    state->setDirty(true);
}
}
