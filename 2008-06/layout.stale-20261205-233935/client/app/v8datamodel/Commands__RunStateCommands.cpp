// =============================================================================
// Commands__RunStateCommands.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Commands__RunStateCommands.cpp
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
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/PartInstance.h"
#include "Network/Players.h"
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

void SelectAllCommand::doIt(IDataState*) {
    checkRunPermissions(dataModel);
    dataModel->getWorkspace()->selectAll();
}

void AllCanSelectCommand::doIt(IDataState* state) {
    checkRunPermissions(dataModel);
    Workspace* workspace = dataModel->getWorkspace();
    PartInstance::setLocked(workspace, false);
    recordCameraHistory(getName().c_str(), workspace);
    state->setDirty(true);
}

bool RunCommand::isEnabled() const {
    RunState state = runService->getRunState();
    return !Network::Client::clientIsPresent(dataModel, true) && state != RS_RUNNING;
}

bool ResetCommand::isEnabled() const {
    RunState state = runService->getRunState();
    return (state == RS_RUNNING || state == RS_PAUSED) && !Network::Players::findLocalPlayer(dataModel);
}

bool StopCommand::isEnabled() const {
    return runService->getRunState() == RS_RUNNING;
}

bool FirstPersonCommand::isEnabled() const {
    return dataModel->getWorkspace()->getCamera()->isFirstPersonCamera();
}

void RunCommand::doIt(IDataState*) {
    checkRunPermissions(dataModel);
    RunService* service = runService.operator->();
    service->setRunState(RS_RUNNING);
}

void StopCommand::doIt(IDataState*) {
    checkRunPermissions(dataModel);
    RunService* service = runService.operator->();
    service->setRunState(RS_PAUSED);
}

void ResetCommand::doIt(IDataState*) {
    checkRunPermissions(dataModel);
    RunService* service = runService.operator->();
    service->setRunState(RS_NORMAL);
}

}
