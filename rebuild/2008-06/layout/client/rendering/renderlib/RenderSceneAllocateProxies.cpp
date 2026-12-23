// =============================================================================
// RenderSceneAllocateProxies.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/RenderSceneAllocateProxies.cpp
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

// INFERRED: Mesh::dropShadowMesh (00502a40) declared in the scratch copy of ViewNew/RenderBaseMesh.h.
#include "RenderLib/RenderSceneRender2008.h"
#include "ViewNew/RenderBaseMesh.h"
#include <GLG3D/RenderDevice.h>

namespace RBX
{
	namespace Render
	{
		static float detailLevelOf(float x, float lo, float hi)
		{
			return G3D::clamp(1.0f - (x - lo) / (hi - lo), 0.0f, 1.0f);
		}

		void RenderScene::allocateProxies(G3D::RenderDevice* rd, const G3D::GCamera& camera)
		{
			G3D::CoordinateFrame cameraCFrame;
			camera.getCoordinateFrame(cameraCFrame);

			float farZ = G3D::max(effectSettings.farCullZ(), camera.getFarPlaneZ());
			float nearZ = camera.getNearPlaneZ();
			for (int p = 0; p < chunkArray.size(); p++) {
				RenderBase::Chunk* chunk = chunkArray[p].getPointer();

				if (chunk == NULL) {
					continue;
				}

				bool hasMesh = chunk->getMesh().notNull();
				bool hasMaterial = chunk->getMaterial().notNull();

				if (!hasMesh || !hasMaterial) {
					continue;
				}

				const G3D::CoordinateFrame& cframe = chunk->cframe();
				// the original inlines pointToObjectSpace down to z (accumulated z-term first)
				float p0 = cframe.translation.x - cameraCFrame.translation.x;
				float p1 = cframe.translation.y - cameraCFrame.translation.y;
				float p2 = cframe.translation.z - cameraCFrame.translation.z;
				G3D::Vector3 cspace;
				cspace.z = cameraCFrame.rotation[2][2] * p2 + cameraCFrame.rotation[1][2] * p1 + cameraCFrame.rotation[0][2] * p0;

				bool farCulled = cspace.z + chunk->radius < farZ && chunk->cullable();
				bool nearCulled = cspace.z - chunk->radius > nearZ;
				bool shadowFarCulled = cspace.z + chunk->radius < farZ * 1.2f && chunk->cullable();

				if (chunk->castsShadows() && !shadowFarCulled && !chunk->getMaterial()->veryTransparent()) {
					if (chunk->cachesShadows()) {
						shadowCachingChunkArray.append(chunkArray[p]);
					}
					else {
						G3D::Array<RenderSurface>& sa = shadowProxyArray;
						sa.resize(sa.size() + 1, false);

						RenderSurface& shadowProxy = sa.last();
						shadowProxy.material = NULL;
						shadowProxy.cframe = cframe;
						shadowProxy.mesh = chunk->getMesh()->dropShadowMesh().getPointer();
						shadowProxy.fullMesh = chunk->getMesh();
					}
				}

				if (!farCulled && !nearCulled) {
					for (int level = 0; level < (int)chunk->getMaterial()->levelCount(); ++level) {
						if (chunk->getMaterial()->getLevel(level).isEmptyLevel()) {
							continue;
						}

						RenderSurface proxy;
						proxy.cframe = cframe;
						proxy.polygonOffset = chunk->polygonOffset;
						proxy.z = cspace.z - chunk->polygonOffset;
						proxy.fullMesh = chunk->getMesh();
						proxy.material = &chunk->getMaterial()->getLevel(level);

						if (proxy.material != NULL) {
							proxy.material->baseTexture(rd);

							float rawLvl = detailLevelOf(fabs(proxy.z), -nearZ, -farZ);
							float lvl = G3D::clamp(rawLvl + effectSettings.LODShift(), 0.0f, 1.0f);
							proxy.mesh = chunk->getMesh()->detailLevel(lvl).getPointer();
							proxyArray.append(proxy);
						}
					}
				}
			}
		}
	}
}
