// =============================================================================
// renderscene__RenderBaseMeshUpdate2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/renderscene__RenderBaseMeshUpdate2008.cpp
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

#include "ViewNew/RenderBaseMesh.h"
#include "OgreRbx/GeometryCreate2008.h"
#include <OgreLogManager.h>
namespace RBX { namespace RenderBase {
extern int levelsDestroyed; // original 009738a8; shared with Level destructor
void Mesh::updateGeometry(Ogre::GeometryBuilder* engine)
{
    if (!varDirty) return;
    if (visibleGeometry.vertexArray.size() == 0) return;
    if (!sharedMesh.isNull()) {
        engine->update(sharedMesh, &visibleGeometry.vertexArray[0].x,
            visibleGeometry.vertexArray.size(), &visibleGeometry.normalArray[0].x, NULL,
            &texCoordArray[0].x, NULL, NULL);
        varDirty = false;
    } else if (sharedMesh.isNull()) {
        sharedMesh = engine->create("rbxvb", "General", &visibleGeometry.vertexArray[0].x,
            visibleGeometry.vertexArray.size(), &visibleGeometry.normalArray[0].x, NULL,
            &texCoordArray[0].x, NULL, NULL);
        Ogre::LogManager::getSingleton().logMessage(
            std::string("create mesh=") + sharedMesh->getName() + "\n");
        varDirty = false;
        levelsDestroyed = 0;
    }
}
} }
