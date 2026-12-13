// =============================================================================
// ToolsSurface__CloneTool.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/CloneTool.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "tool/BasicMouseTools.h"
#include "tool/PartDragTool.h"
#include "v8datamodel/Workspace.h"
#include "util/Sound.h"
#include "util/InsertMode.h"
#include "v8datamodel/DataModel.h"
#include "StandardVerbs.h"

namespace RBX {
char sCloneTool[] = "Clone";
CloneTool::CloneTool(Workspace* workspace) : Named<MouseCommand, sCloneTool>(workspace) {}

MouseCommand* CloneTool::isSticky() const { return new CloneTool(workspace); }

void CloneTool::onMouseIdle(const UIEvent& input)
{
    partInstance = shared_from(getUnlockedPartByLocalCharacter(input));
}

const std::string CloneTool::getCursorName() const
{
    if (partInstance) return "CloneOverCursor";
    return "CloneCursor";
}

MouseCommand* CloneTool::onMouseDown(const UIEvent& input)
{
    if (partInstance) {
        partInstance->getCoordinateFrame();
        boost::shared_ptr<PartInstance> part = boost::static_pointer_cast<PartInstance>(partInstance->clone());
        std::vector<boost::shared_ptr<Instance> > instances;
        instances.push_back(part);
        workspace->insertInstances(instances, workspace, INSERT_TO_TREE, SUPPRESS_PROMPTS);
        ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(PING_SOUND);
        return (new PartDragTool(part.get(), part->getCoordinateFrame().translation, workspace,
                                 boost::shared_ptr<Instance>()))->onMouseDown(input);
    }
    return NULL;
}

// dedup: RBX::Named<class RBX::MouseCommand,&char * RBX::sCloneTool>::getName defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj



// dedup: RBX::TToolVerb<class RBX::CloneTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj



}
