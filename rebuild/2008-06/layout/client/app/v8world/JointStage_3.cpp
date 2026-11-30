// =============================================================================
// JointStage__OgreAuto_RBX_JointStage.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/JointStage__OgreAuto_RBX_JointStage.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8world/JointStage2008.h"
#include "AppUnit658/Edge.h"

namespace RBX
{
void JointStage::insertToListAndMap(RBX::Edge* e)
{
    Joint* value = reinterpret_cast<Joint*>(e);
    incompleteJoints.insert(value);

    Primitive* key = e->getPrimitive(0);
    if (key)
    {
        std::pair<Primitive* const, Joint*> entry(key, reinterpret_cast<Joint*>(e));
        jointMap.insert(entry);
    }

    key = e->getPrimitive(1);
    if (key)
    {
        std::pair<Primitive* const, Joint*> entry(key, reinterpret_cast<Joint*>(e));
        jointMap.insert(entry);
    }
}
}
