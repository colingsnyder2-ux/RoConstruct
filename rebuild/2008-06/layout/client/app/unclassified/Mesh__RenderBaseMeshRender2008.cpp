// =============================================================================
// Mesh__RenderBaseMeshRender2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Mesh__RenderBaseMeshRender2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "ViewNew/RenderBaseMesh.h"
namespace RBX { namespace RenderBase {
extern bool g3dVarDirty; // original 009738a1
void Mesh::sendGeometry(const Level* level, G3D::RenderDevice* rd)
{
    debugAssert(rd); // INFERRED disabled invariant in original release code.
    if (g3dVarDirty) return;
    if (!level) return;
    int size = level->indexArray.size();
    if (size > 0) rd->sendIndices(level->primitive, level->indexArray);
}
void Mesh::endRender(G3D::RenderDevice* rd)
{
    if (g3dVarDirty) return;
    rd->endIndexedPrimitives();
    debugAssert(rd); // INFERRED disabled invariant in original release code.
}
} }
