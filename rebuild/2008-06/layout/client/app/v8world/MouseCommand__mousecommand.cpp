// 00615820 ?capture@MouseCommand@RBX@@MAEXXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "v8datamodel/MouseCommand.h"

void RBX::MouseCommand::capture()
{
    capturedMouse = (char)1;
}

#undef _RELEASEASSERT
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Surface.h"
#include "v8datamodel/Decal.h"

namespace RBX {
inline NormalId FaceInstance::getFace() const { return face; }

Decal* MouseCommand::getDecal(PartInstance* part, const UIEvent& input)
{
    int normal;
    Surface* surface = getSurface(input, part, normal);
    if (surface && part->children) {
        std::vector<boost::shared_ptr<Instance> >::const_iterator end = part->children->end();
        std::vector<boost::shared_ptr<Instance> >::const_iterator it = part->children->begin();
        for (; it != end; ++it) {
            Decal* decal = dynamic_cast<Decal*>(it->get());
            if (decal && decal->getFace() == surface->getNormalId()) return decal;
        }
    }
    return NULL;
}
}

#include "v8datamodel/Filters.h"
#include "v8datamodel/Workspace.h"

namespace RBX {
UnlockedPartByLocalCharacter::UnlockedPartByLocalCharacter(Instance* root)
    : PartByLocalCharacter(root) {}

PartInstance* MouseCommand::getUnlockedPartByLocalCharacter(const UIEvent& event, G3D::Vector3& hitWorld)
{
    UnlockedPartByLocalCharacter filter(workspace);
    return getPart(event, &filter, hitWorld);
}
}


#include "humanoid/Humanoid.h"

namespace RBX {
float MouseCommand::distanceFromCharacter(const G3D::Vector3& point) const
{
    PartInstance* head = Humanoid::getLocalHeadFromContext(workspace);
    if (head) return (head->getCoordinateFrame().translation - point).magnitude();
    return 0.0f;
}
bool MouseCommand::characterCanReach(const G3D::Vector3& point) const
{
    return Humanoid::getLocalHeadFromContext(workspace) && distanceFromCharacter(point) < 60.0;
}
}

// 00771680: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "script/Script.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sLocalScript>();

// 00767690: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "LocalBackpack2008/LocalBackpack2008.h"

template void RBX::Name::callDoDeclare<RBX::sLocalBackpackItem>();
