// =============================================================================
// Mesh__RenderBaseMeshLevelLifetime2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/Mesh__RenderBaseMeshLevelLifetime2008.cpp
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
#include <OgreMesh.h>
#include <OgreLogManager.h>
#include <OgreStringConverter.h>
#include "OgreRbx/GeometryCreate2008.h"
#include "OgreRbx/RbxSubMesh2008.h"
namespace Ogre { bool eraseSphere(const void*); } // original 00682150
namespace RBX { namespace RenderBase {
int levelsDestroyed; // inferred name; original 009738a8
Ogre::MeshPtr Mesh::sharedMesh;
static Ogre::GeometryContext* geometryContextForLevel()
{
    boost::call_once(Ogre::initializeGeometryContext, Ogre::geometryOnce);
    return Ogre::geometryContext;
}
void Mesh::Level::invalidate()
{
    dirty = true;
    if (subMesh) {
        delete subMesh;
        Ogre::eraseSphere(subMesh);
        Ogre::GeometryContext* context = geometryContextForLevel();
        boost::recursive_mutex::scoped_lock lock(context->mutex);
        debugAssert(context->names.find(subMesh) != context->names.end());
        Ogre::LogManager::getSingleton().logMessage("RBX rm " + context->names[subMesh]);
        context->names.erase(context->names.find(subMesh));
        subMesh = NULL;
    }
    if (vertexStart > 0) {
        debugAssert(!sharedMesh.isNull());
        unsigned int count = sharedMesh->getNumSubMeshes();
        debugAssert(vertexStart < (int)count);
        Ogre::IndexData*& data = sharedMesh->getSubMesh(vertexStart)->indexData;
        delete data;
        data = NULL;
        Ogre::LogManager::getSingleton().logMessage("RBX rm sm" + Ogre::StringConverter::toString(vertexStart));
        Ogre::eraseSphere(sharedMesh->getSubMesh(vertexStart));
    }
}
Mesh::Level::~Level()
{
    for (int i = 0; i < indexArray.size(); ++i)
        Mesh::freeVertex(indexArray[i]);
    invalidate();
    ++levelsDestroyed;
    if (!sharedMesh.isNull())
        sharedMesh->getNumSubMeshes();
}
} }
