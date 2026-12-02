// =============================================================================
// MouseCommand.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/MouseCommand.cpp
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
