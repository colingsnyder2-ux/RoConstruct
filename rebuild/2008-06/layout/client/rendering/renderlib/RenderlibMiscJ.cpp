// =============================================================================
// renderscene__RenderBaseMeshVAR2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/renderscene__RenderBaseMeshVAR2008.cpp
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
#include <GLG3D/VAR.h>
namespace RBX { namespace RenderBase {
extern bool g3dVarDirty;
G3D::VAR Mesh::vertexVAR;
G3D::VAR Mesh::normalVAR;
G3D::VAR Mesh::texCoordVAR;
G3D::VAR Mesh::tangentVAR;
void Mesh::makeVAR()
{
    if (!g3dVarDirty) return;
    {
        GLenum e = glGetError();
        while (e != GL_NO_ERROR) e = glGetError();
        G3D::VARAreaRef area = G3D::VARArea::create(visibleGeometry.vertexArray.size() * 44 + 1024, G3D::VARArea::WRITE_ONCE);
        vertexVAR = G3D::VAR(visibleGeometry.vertexArray, area);
        normalVAR = G3D::VAR(visibleGeometry.normalArray, area);
        texCoordVAR = G3D::VAR(texCoordArray, area);
        tangentVAR = G3D::VAR(tangentArray, area);
        g3dVarDirty = false;
    }
}
void Mesh::beginRender(G3D::RenderDevice* rd, bool useTexCoords, bool useTangent)
{
    makeVAR();
    if (g3dVarDirty) return;
    debugAssert(rd); // inferred disabled invariant
    rd->beginIndexedPrimitives();
    if (vertexVAR.valid()) rd->setVertexArray(vertexVAR);
    if (normalVAR.valid()) rd->setNormalArray(normalVAR);
    if (useTexCoords && texCoordVAR.valid()) rd->setTexCoordArray(0, texCoordVAR);
    if (useTangent && tangentVAR.valid()) rd->setTexCoordArray(2, tangentVAR);
}
void Mesh::setShadowVertex(const G3D::Vector3& v)
{
    debugAssert(visibleGeometry.vertexArray.size() > 0); // inferred disabled invariant
    visibleGeometry.vertexArray[0] = v;
    if (g3dVarDirty) makeVAR();
    else vertexVAR.set(0, v);
}
} }
