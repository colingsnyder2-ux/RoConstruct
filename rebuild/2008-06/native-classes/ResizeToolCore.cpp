#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ResizeTool.h"
#include "StandardVerbs.h"
namespace RBX {
char sResizeTool[] = "Resize";
ResizeTool::ResizeTool(Workspace* w) : Named<ArrowToolBase, sResizeTool>(w), overHandle(false), moveAxis(0), movePerp(0) {}

// dedup: RBX::TToolVerb<class RBX::ResizeTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj



// dedup: RBX::Named<class RBX::ArrowToolBase,&char * RBX::sResizeTool>::getName defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj


}
