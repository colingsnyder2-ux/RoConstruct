// =============================================================================
// ToolsSurface__HammerTool.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/HammerTool.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#include "tool/BasicMouseTools.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Explosion.h"
#include "util/Sound.h"
#include "v8datamodel/DataModel.h"
#include "StandardVerbs.h"

namespace RBX {
char sHammerTool[] = "Hammer";
void HammerTool::onMouseIdle(const UIEvent& input)
{
    partInstance = shared_from(getUnlockedPartByLocalCharacter(input));
}

void HammerTool::render3dAdorn(Adorn* adorn)
{
    if (partInstance) partInstance->render3dSelect(adorn, static_cast<SelectState>(1));
}

const std::string HammerTool::getCursorName() const
{
    return partInstance ? "HammerOverCursor" : "HammerCursor";
}

MouseCommand* HammerTool::isSticky() const { return new HammerTool(workspace); }

MouseCommand* HammerTool::onMouseDown(const UIEvent&)
{
    if (partInstance) {
        boost::shared_ptr<Explosion> explosion = Creatable<Instance>::create<Explosion>();
        Explosion::propPosition.setValue(explosion.get(), partInstance->getCoordinateFrame().translation);
        Explosion::propBlastPressure.setValue(explosion.get(), 0.0f);
        explosion->setParent(workspace);
        partInstance->setParent(NULL);
        ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(BOMB_SOUND);
    }
    return NULL;
}

// dedup: RBX::Named<class RBX::MouseCommand,&char * RBX::sHammerTool>::getName defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj



// dedup: RBX::TToolVerb<class RBX::HammerTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj



}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>;
template class RBX::Reflection::TypedPropertyDescriptor<float>;
template class boost::shared_ptr<RBX::Explosion>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<G3D::Vector3>::GetSet>;
template class std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<float>::GetSet>;
