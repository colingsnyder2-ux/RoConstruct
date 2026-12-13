// =============================================================================
// ToolsSurface__LaserTool.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/LaserTool.cpp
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
#include "humanoid/Humanoid.h"
#include "util/Sound.h"
#include "v8datamodel/DataModel.h"
#include "StandardVerbs.h"

namespace RBX {
char sLaserTool[] = "Laser";
const std::string LaserTool::getCursorName() const { return "GunCursor"; }
MouseCommand* LaserTool::isSticky() const { return new LaserTool(workspace); }

void LaserTool::render3dAdorn(Adorn* adorn)
{
    if (frames > 0) {
        --frames;
        adorn->setObjectToWorldMatrix(G3D::CoordinateFrame());
        G3D::Color4 color(G3D::Color3::red(), 1.0f);
        adorn->lineSegment(G3D::LineSegment::fromTwoPoints(origin, target), color, 5.0f);
    }
}

MouseCommand* LaserTool::onMouseDown(const UIEvent& input)
{
    PartInstance* torso = Humanoid::getLocalHeadFromContext(workspace);
    if (torso) {
        origin = torso->getCoordinateFrame().translation;
        G3D::Vector3 hit(0, 0, 0);
        PartInstance* part = getPart(input, NULL, hit);
        if (part) {
            boost::shared_ptr<Explosion> explosion = Creatable<Instance>::create<Explosion>();
            Explosion::propPosition.setValue(explosion.get(), hit);
            Explosion::propBlastPressure.setValue(explosion.get(), 0.0f);
            explosion->setParent(workspace);
            if (!part->getPartLocked()) part->remove();
            ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(SNAP_SOUND);
        }
        frames = 4;
    }
    return this;
}

// dedup: RBX::Named<class RBX::MouseCommand,&char * RBX::sLaserTool>::getName defined in client_app_v8datamodel_ToolVerbFactories.cpp.obj



// dedup: RBX::TToolVerb<class RBX::LaserTool,class RBX::RunStateVerb>::newMouseCommand defined in client_app_v8datamodel_workspace.cpp.obj



}
