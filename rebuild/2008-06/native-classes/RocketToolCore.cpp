#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ShootTools.h"
#include "StandardVerbs.h"
namespace RBX {
char sRocketTool[] = "Rocket";
// dedup: RBX::TToolVerb<class RBX::RocketTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj
// dedup: RBX::Named<class RBX::ShootTool,&char * RBX::sRocketTool>::getName defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj
MouseCommand* RocketTool::isSticky() const { return new RocketTool(workspace); }
int RocketTool::getShootSound() { return 8; }
}
