// =============================================================================
// Commands__WeldSnapActions.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Commands__WeldSnapActions.cpp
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
#include "Network/Players.h"
#include "util/Sound.h"
#include <stdexcept>
#include <boost/bind.hpp>

namespace RBX
{

inline const Name& Verb::getName() const { return name; }
void recordCameraHistory(const char*, const Instance*);
void weldInstance(boost::shared_ptr<Instance>);
void snapInstance(boost::shared_ptr<Instance>);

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

void WeldSelectionVerb::doIt(IDataState* state) {
    checkRunPermissions(dataModel);
    ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
    std::for_each(selection->selection->begin(), selection->selection->end(), boost::bind(weldInstance, _1));
    Soundscape::SoundService* sound = ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel));
    sound->playSound(PING_SOUND);
    recordCameraHistory(getName().c_str(), workspace.get());
    state->setDirty(true);
}

void SnapSelectionVerb::doIt(IDataState* state) {
    checkRunPermissions(dataModel);
    ServiceProvider::create<Selection>(static_cast<const ServiceProvider*>(dataModel));
    std::for_each(selection->selection->begin(), selection->selection->end(), boost::bind(snapInstance, _1));
    Soundscape::SoundService* sound = ServiceProvider::create<Soundscape::SoundService>(static_cast<const ServiceProvider*>(dataModel));
    sound->playSound(PING_SOUND);
    recordCameraHistory(getName().c_str(), workspace.get());
    state->setDirty(true);
}

}
