// =============================================================================
// DataModel__DataModelRecovery_00578ef0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/DataModel__DataModelRecovery_00578ef0.cpp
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

#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Hopper.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/Lighting2008.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/ChangeHistoryService.h"

namespace RBX
{
void DataModel::clearContents()
{
    workspace->setMouseCommand(NULL);
    workspace->removeAllChildren();
    workspace->setCamera(NULL);
    starterPackService->removeAllChildren();
    if (Teams* teams = find<Teams>())
        teams->removeAllChildren();
    if (SpawnerService* spawners = find<SpawnerService>())
        spawners->ClearSpawners();
    if (ChangeHistoryService* history = find<ChangeHistoryService>())
        history->reset();
    if (Lighting* lighting = find<Lighting>())
        lighting->removeAllChildren();
    if (ScriptContext* script = find<ScriptContext>())
    {
        script->closeState();
        ScriptContext::propScriptsDisabled.setValue(script, false);
    }
}

DataModel::~DataModel()
{
    if (runService)
        runService->Notifier<RunService, RunTransition>::removeListener(this);
}

template<> const Name& NonFactoryProduct<ServiceProvider, sDataModel>::getClassName() const
{
    return Name::declare<sDataModel>();
}
}
