// =============================================================================
// ToolsSurface__GameTool.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/ToolsSurface__GameTool.cpp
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

#include "tool/BasicMouseTools.h"
#include "tool/PartDragTool.h"
#include "v8datamodel/DataModel.h"
#include "StandardVerbs.h"

namespace RBX
{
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

namespace RBX
{
bool GameTool::canDrag(PartInstance* part, const G3D::Vector3& hitPoint)
{
    return !part->getPartLocked() && !part->lockedInPlace() && characterCanReach(hitPoint);
}
}
