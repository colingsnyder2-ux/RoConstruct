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
