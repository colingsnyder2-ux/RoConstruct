// =============================================================================
// RbxGeometryGenerator__OgreGeometryIndices2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/RbxGeometryGenerator__OgreGeometryIndices2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#undef OGRE_NONCLIENT_BUILD
#include "OgreRbx/GeometryCreate2008.h"
#include <OgreSubMesh.h>
#include <OgreHardwareBufferManager.h>
namespace Ogre
{
// INFERRED: helper name and pointer types from original 0067c020 and indexed geometry donor.
SubMesh* GeometryBuilder::createIndices(const MeshPtr& mesh, const unsigned short* indices16, const unsigned* indices32, unsigned triangles) {
 boost::call_once(initializeGeometryContext, geometryOnce);
 boost::recursive_mutex::scoped_lock lock(geometryContext->mutex);
 SubMesh* submesh = mesh->createSubMesh();
 size_t count = triangles * 3;
 HardwareIndexBufferSharedPtr buffer = HardwareBufferManager::getSingleton().createIndexBuffer(
     indices16 ? HardwareIndexBuffer::IT_16BIT : HardwareIndexBuffer::IT_32BIT,
     count,
     HardwareBuffer::HBU_STATIC_WRITE_ONLY);
 buffer->writeData(
     0,
     buffer->getSizeInBytes(),
     indices16 ? static_cast<const void*>(indices16) : static_cast<const void*>(indices32),
     true);
 submesh->useSharedVertices = true;
 submesh->indexData->indexBuffer = buffer;
 submesh->indexData->indexCount = count;
 submesh->indexData->indexStart = 0;
 return submesh;
}
}
