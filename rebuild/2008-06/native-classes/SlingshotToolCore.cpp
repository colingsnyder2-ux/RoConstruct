#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ShootTools.h"
#include "StandardVerbs.h"
namespace RBX {
char sSlingshotTool[] = "Slingshot";
ShootTool::ShootTool(Workspace* w, bool enabled, int delay) : MouseCommand(w), enabled(enabled), delay(delay), remaining(0) {}
// dedup: RBX::TToolVerb<class RBX::SlingshotTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj
// dedup: RBX::Named<class RBX::ShootTool,&char * RBX::sSlingshotTool>::getName defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj
}
