// =============================================================================
// Conv2008_PartChunk_getMesh_004e6b50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rbxview/unclassified/Conv2008_PartChunk_getMesh_004e6b50.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "RenderLib/Material2008.h"
#include "ViewNew/RenderBaseMesh.h"
#include "ViewNew/PartChunk.h"

#if defined(PARTCHUNK_CONVERSION_COPY_ENABLED)

G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> RBX::ViewNew::PartChunk::getMesh()
{
	if (mesh.isNull())
		updateMesh();

	return mesh;
}
#endif
