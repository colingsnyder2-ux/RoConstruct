// =============================================================================
// ModelSetFrontTool.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ModelSetFrontTool.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
#include "tool/SurfaceTools.h"
#include "v8datamodel/Surface.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/DataModel.h"
#include "StandardVerbs.h"
#include "util/Math.h"

namespace RBX {
char sModelSetFrontTool[] = "ModelSetFront";
const std::string ModelSetFrontTool::getCursorName() const { return "DirectionCursor"; }
MouseCommand* ModelSetFrontTool::isSticky() const { return NULL; }
void ModelSetFrontTool::applyToSurface(Surface* surface)
{
    PartInstance* part = surface->getPartInstance();
    if (ModelInstance* model = dynamic_cast<ModelInstance*>(part->getTopLevelPVParent()))
        model->setFrontAndTop(Math::getWorldNormal(surface->getNormalId(), part->getCoordinateFrame()));
}
// dedup: RBX::Named<class RBX::SurfaceTool,&char * RBX::sModelSetFrontTool>::getName defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj



// dedup: RBX::TToolVerb<class RBX::ModelSetFrontTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj



}
