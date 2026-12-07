// =============================================================================
// ToolsSurface__GrabTool.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/ToolsSurface__GrabTool.cpp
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
#include "tool/DragTool.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/DataModel.h"
#include "StandardVerbs.h"

namespace RBX
{
char sGrabTool[] = "Grab";
GrabTool::GrabTool(Workspace* workspace)
    : Named<MouseCommand, sGrabTool>(workspace), cursor("ArrowCursor") {}
GrabTool::~GrabTool() {}

void GrabTool::onMouseIdle(const UIEvent& input) { onMouseHover(input); }

void GrabTool::onMouseHover(const UIEvent& input)
{
    PartInstance* part = getUnlockedPartByLocalCharacter(input);
    if (!part) cursor = "ArrowFarCursor";
    else if (part->getPartLocked()) cursor = "ArrowCursor";
    else cursor = "DragCursor";
}

MouseCommand* GrabTool::onMouseDown(const UIEvent& input)
{
    G3D::Vector3 point;
    PartInstance* part = getUnlockedPartByLocalCharacter(input, point);
    if (part) {
        std::vector<Instance*> dragInstances;
        dragInstances.push_back(getTopSelectable3d(part));
        return DragTool::onMouseDown(part, point, dragInstances, input, workspace,
                                     boost::shared_ptr<Instance>());
    }
    return NULL;
}

MouseCommand* GrabTool::isSticky() const { return new GrabTool(workspace); }

template<> const Name& Named<MouseCommand, sGrabTool>::getName() const
{
    return NativeToolName<GrabTool>::get();
}
// dedup: RBX::TToolVerb<class RBX::GrabTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj



}

template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Instance *> >;
template class std::_Vector_const_iterator<RBX::Instance *,std::allocator<RBX::Instance *> >;
template class std::_Vector_iterator<RBX::Instance *,std::allocator<RBX::Instance *> >;
