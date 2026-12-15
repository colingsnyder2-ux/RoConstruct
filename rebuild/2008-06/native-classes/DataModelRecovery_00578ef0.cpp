// Typed DataModel::clearContents (00578ef0, exact 100.00 via nc_build) + ~DataModel; real class declarations, not a shim.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Hopper.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/Lighting2008.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/ChangeHistoryService.h"

namespace RBX {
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
