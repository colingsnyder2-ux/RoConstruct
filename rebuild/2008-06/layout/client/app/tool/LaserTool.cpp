// =============================================================================
// ToolsSurface__LaserTool.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/tool/ToolsSurface__LaserTool.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "tool/BasicMouseTools.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Explosion.h"
#include "humanoid/Humanoid.h"
#include "util/Sound.h"
#include "v8datamodel/DataModel.h"
#include "StandardVerbs.h"

namespace RBX
{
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

template<> const Name& Named<MouseCommand, sLaserTool>::getName() const
{
    return NativeToolName<LaserTool>::get();
}
template<> MouseCommand* TToolVerb<LaserTool, RunStateVerb>::newMouseCommand()
{
    return new LaserTool(dataModel->getWorkspace());
}
}
