// =============================================================================
// ToolVerbCheckedSurface.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/unclassified/ToolVerbCheckedSurface.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#undef _RELEASEASSERT
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/SurfaceTools.h"
#include "StandardVerbs.h"
#include <typeinfo>

namespace RBX
{
template<class Tool, class Base> bool TToolVerb<Tool, Base>::isChecked() const {
    MouseCommand* command = dataModel->getWorkspace()->getCurrentMouseCommand();
    if (command) return typeid(Tool) == typeid(*command);
    return false;
}
#define RBX_TOOL_CHECKED(T) template bool TToolVerb<T, RunStateVerb>::isChecked() const;
RBX_TOOL_CHECKED(GlueTool)
RBX_TOOL_CHECKED(WeldTool)
RBX_TOOL_CHECKED(StudsTool)
RBX_TOOL_CHECKED(InletTool)
RBX_TOOL_CHECKED(HingeTool)
RBX_TOOL_CHECKED(RightMotorTool)
RBX_TOOL_CHECKED(LeftMotorTool)
RBX_TOOL_CHECKED(OscillateMotorTool)
RBX_TOOL_CHECKED(ModelSetFrontTool)
#undef RBX_TOOL_CHECKED
}
