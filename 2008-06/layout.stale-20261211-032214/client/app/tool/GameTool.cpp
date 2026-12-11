#include "tool/BasicMouseTools.h"

namespace RBX {
bool GameTool::canDrag(PartInstance* part, const G3D::Vector3& point)
{
    return !part->getPartLocked() && !part->lockedInPlace() && characterCanReach(point);
}
}

#include "tool/PartDragTool.h"
#include "v8datamodel/DataModel.h"
#include "StandardVerbs.h"

namespace RBX {
char sGameTool[] = "GameTool";
GameTool::GameTool(Workspace* workspace) : Named<MouseCommand, sGameTool>(workspace) {}
GameTool::~GameTool() {}

template<> const Name& Named<MouseCommand, sGameTool>::getName() const
{
    return NativeToolName<GameTool>::get();
}
template<> MouseCommand* TToolVerb<GameTool, RunStateVerb>::newMouseCommand()
{
    return new GameTool(dataModel->getWorkspace());
}

MouseCommand* GameTool::isSticky() const { return new GameTool(workspace); }
void GameTool::onMouseIdle(const UIEvent& event) { onMouseHover(event); }

void GameTool::onMouseHover(const UIEvent& event)
{
    if (event.windowSize.x && event.windowSize.y) {
        G3D::Vector3 point;
        PartInstance* part = getUnlockedPartByLocalCharacter(event, point);
        if (!part) cursor = "ArrowFarCursor";
        else if (!canDrag(part, point)) cursor = "ArrowCursor";
        else cursor = "DragCursor";
    }
}

MouseCommand* GameTool::onMouseDown(const UIEvent& event)
{
    G3D::Vector3 point;
    PartInstance* part = getUnlockedPartByLocalCharacter(event, point);
    if (part && !part->getPartLocked() && !part->lockedInPlace() && characterCanReach(point))
        return (new PartDragTool(part, point, workspace, boost::shared_ptr<Instance>()))->onMouseDown(event);
    return NULL;
}
}


#include "tool/ToolsArrow.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/PartInstance.h"
#include "util/ILocation.h"
#include "util/ISelectable3d.h"
#include "RbxGraphics/Adorn.h"
#include <G3D/Rect2D.h>
#include <G3D/Color3.h>

namespace RBX {
// dedup: BoxSelectCommand::getMouseInstances defined in client_app_tool_ToolMiscA.cpp.obj
}

namespace RBX {
// dedup: BoxSelectCommand::render2d defined in client_app_tool_ToolMiscA.cpp.obj
}

namespace RBX {
// dedup: BoxSelectCommand::onMouseMove defined in client_app_tool_ToolMiscA.cpp.obj
}

namespace RBX {
// dedup: BoxSelectCommand::onMouseDown defined in client_app_tool_ToolMiscA.cpp.obj
}

namespace RBX {
// dedup: RBX::BoxSelectCommand::BoxSelectCommand defined in client_app_tool_ToolMiscA.cpp.obj




}

namespace RBX {
// dedup: BoxSelectCommand::selectReverse defined in client_app_tool_ToolMiscA.cpp.obj
// 00616d80: Named<MouseCommand, sBoxSelectCommand>::getName call_once's callDoDeclare 006162a0 then returns doDeclare 006161d0.
template<> const Name& Named<MouseCommand, sBoxSelectCommand>::getName() const
{
	return Name::declare<sBoxSelectCommand>();
}
}
