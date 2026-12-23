// =============================================================================
// ToolVerbChecked.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ToolVerbChecked.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#undef _RELEASEASSERT
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ToolsArrow.h"
#include "StandardVerbs.h"
#include "../../../../tests/NativeAxisMoveToolTrial.h"
#include "../../../../tests/NativeCloneToolTrial.h"
#include "../../../../tests/NativeFlatToolTrial.h"
#include "../../../../tests/NativeGameToolTrial.h"
#include "../../../../tests/NativeSurfaceSiblingsTrial.h"
#include "../../../../tests/NativeGrabToolTrial.h"
#include "../../../../tests/NativeHammerWorkerTrial.h"
#include "../../../../tests/NativeLaserTrial.h"
#include "../../../../tests/NativeModelToolsTrial.h"
#include "tool/NullTool.h"
#include "v8datamodel/ToolsPart.h"
#include "../../../../tests/NativeResizeToolTrial.h"
#include "../../../../tests/NativeRocketWorkerTrial.h"
#include "../../../../tests/NativeSlingshotWorkerTrial.h"
#include "tool/GroupDragTool.h"
#include "v8datamodel/PartInstance.h"
#include "tool/PartDragTool.h"
#include <typeinfo>

namespace RBX
{
template<class Tool, class Base> bool TToolVerb<Tool, Base>::isChecked() const
{
    MouseCommand* command = this->dataModel->getWorkspace()->getCurrentMouseCommand();
    if (command) return typeid(Tool) == typeid(*command);
    return false;
}

#define TOOL_VERBS(M) \
    M(ArrowTool) M(ResizeTool) M(AxisMoveTool) M(FlatTool) M(GlueTool) M(WeldTool) \
    M(StudsTool) M(InletTool) M(HingeTool) M(RightMotorTool) M(LeftMotorTool) \
    M(OscillateMotorTool) M(ModelSetFrontTool) M(ModelSetPrimaryPartTool) M(AnchorTool) \
    M(LockTool) M(FillTool) M(DropperTool) M(NullTool) M(GameTool) M(GrabTool) \
    M(CloneTool) M(HammerTool) M(SlingshotTool) M(RocketTool) M(LaserTool)
#define INSTANTIATE(T) template bool TToolVerb<T, RunStateVerb>::isChecked() const;
TOOL_VERBS(INSTANTIATE)
#undef INSTANTIATE
#undef TOOL_VERBS
}
