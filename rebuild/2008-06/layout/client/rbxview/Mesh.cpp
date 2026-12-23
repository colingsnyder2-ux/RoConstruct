// =============================================================================
// Mesh.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/Mesh.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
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
