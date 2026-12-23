// =============================================================================
// AggregateChunkBuild.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/AggregateChunkBuild.cpp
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

#include "RenderLib/AggregateChunk2008.h"
#include "RenderLib/Material2008.h"
#include <GLG3D/RenderDevice.h>

namespace RBX { namespace RenderBase {
void AggregateChunk::makeMesh()
{
    mesh = Mesh::aggregate(components, _cframe, radius);
}

void AggregateChunk::renderShadows(G3D::RenderDevice* rd, const G3D::GLight& light,
    bool caps, float shadowVertexDistance)
{
    do {} while (0);
    if (light != shadowSource) {
        shadowSource = light;
        shadowIndexArray.clear();
        shadowIndexArray16.clear();
        if (material->veryTransparent()) return;

        static G3D::Array<G3D::Vector3> shadowVertex;
        shadowVertex.clear();
        shadowVertex.push_back(-light.position.xyz().direction() * shadowVertexDistance);
        do {} while (0);
        G3D::Vector3 worldLight = light.position.xyz().direction();
        mesh->computeDirectionalShadowVolume(cframe(), worldLight, shadowIndexArray, shadowVertex, caps);
        if (shadowVertex.size() < 65536) {
            int size = shadowIndexArray.size();
            shadowIndexArray16.resize(size);
            for (int i = 0; i < size; ++i)
                shadowIndexArray16[i] = shadowIndexArray[i];
            shadowIndexArray.clear();
        }
        G3D::ReferenceCountedPointer<G3D::VARArea> area = G3D::VARArea::create(
            shadowVertex.size() * 12, G3D::VARArea::WRITE_EVERY_FEW_FRAMES);
        shadowVAR = G3D::VAR(shadowVertex, area);
    }
    if (shadowIndexArray.size() > 0) {
        rd->beginIndexedPrimitives();
        rd->setVertexArray(shadowVAR);
        rd->sendIndices(G3D::RenderDevice::TRIANGLES, shadowIndexArray);
        rd->endIndexedPrimitives();
    } else if (shadowIndexArray16.size() > 0) {
        rd->beginIndexedPrimitives();
        rd->setVertexArray(shadowVAR);
        rd->sendIndices(G3D::RenderDevice::TRIANGLES, shadowIndexArray16);
        rd->endIndexedPrimitives();
    }
}
} }
