// 2008-06 native RBX::Render::RenderScene::allocateProxies 00504290 (inactive). Body follows the openrbx RenderLib/RenderScene.cpp analog.
// INFERRED: Mesh::dropShadowMesh (00502a40) declared in the scratch copy of ViewNew/RenderBaseMesh.h.
// native-flags: /I{headers}/_scratch_mesh /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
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
