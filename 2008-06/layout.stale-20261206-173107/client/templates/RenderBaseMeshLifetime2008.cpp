// =============================================================================
// machinery__RenderBaseMeshLifetime2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/templates/machinery__RenderBaseMeshLifetime2008.cpp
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
#include "OgreRbx/RbxSubMesh2008.h"
#include <OgreLogManager.h>
namespace RBX { namespace RenderBase {
// INFERRED name: original 0054ab40 accesses the shared registry/once state.
static Ogre::GeometryContext* geometryContextForMesh()
{
	boost::call_once(Ogre::initializeGeometryContext, Ogre::geometryOnce);
	return Ogre::geometryContext;
}
Mesh::~Mesh()
{
	if (subMesh) {
		delete subMesh;
		Ogre::GeometryContext* context = geometryContextForMesh();
		boost::recursive_mutex::scoped_lock lock(context->mutex);
		// INFERRED disabled invariant: original retains the release debugAssert loop here.
		debugAssert(context->names.find(subMesh) != context->names.end());
		Ogre::LogManager::getSingleton().logMessage("RBX rm " + context->names[subMesh] + " shd");
		context->names.erase(context->names.find(subMesh));
	}
}
} }
