// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /GS-
#include "../native-headers/v8datamodel/DataModel.h"
#include "../native-headers/StandardVerbs.h"

namespace RBX {

FirstPersonCommand::FirstPersonCommand(DataModel* model) : Verb(model, "FirstPersonIndicator"), dataModel(model) {}
StatsCommand::StatsCommand(DataModel* model) : Verb(model, "Stats"), dataModel(model) {}
EngineStatsCommand::EngineStatsCommand(DataModel* model) : Verb(model, "EngineStats"), dataModel(model) {}
JoinCommand::JoinCommand(DataModel* model) : Verb(model, "JoinCommand"), dataModel(model) {}
// dedup: RBX::ClearStarterpack::ClearStarterpack defined in client_app_v8datamodel_ClearStarterpack.cpp.obj
// dedup: RBX::ClearBackpack::ClearBackpack defined in client_app_v8datamodel_ClearBackpack.cpp.obj
ForceAssertionCommand::ForceAssertionCommand(DataModel* model) : Verb(model, "ForceAssertion") {}
DeleteBase::DeleteBase(DataModel* model, std::string name, bool reward) : EditSelectionVerb(name, model), rewardHopper(reward) {}
inline MoveUpSelectionVerb::MoveUpSelectionVerb(DataModel* dm, const std::string& name, float height)
    : EditSelectionVerb(name, dm), moveUpHeight(height) {}
MoveUpPlateVerb::MoveUpPlateVerb(DataModel* dm)
    : MoveUpSelectionVerb(dm, "SelectionUpPlate", 0.4f)
{
}
MoveUpBrickVerb::MoveUpBrickVerb(DataModel* dm) : MoveUpSelectionVerb(dm, "SelectionUpBrick", 1.2f) {}

}
