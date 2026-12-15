// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// PARKED 005032a0 at 97.07%: only x87 scheduling of the two direction() expansions differs (target fld st(0)/fmul [x]); rejected const worldLight, named lightDirection local (93.8), worldLight-first order (74).
// 2008-06 native RBX::Render::RenderScene shadow helpers (inactive): renderShadowVolumeGeometry 00502b00,
// computeShadowVolumeGeometry 005032a0, updateShadowVAR 005033e0. Bodies follow the donor RenderLib/RenderScene.cpp;
// declarations (INFERRED names) are in RenderLib/RenderSceneRender2008.h.
#include "RenderLib/RenderSceneRender2008.h"
#include "ViewNew/RenderBaseMesh.h"
#include <GLG3D/RenderDevice.h>
#include <GLG3D/VARArea.h>

namespace RBX
{
	namespace Render
	{
		// 00502b00
		void RenderScene::renderShadowVolumeGeometry(G3D::RenderDevice* rd, const G3D::GLight& light, bool caps, float shadowVertexDistance)
		{
			rd->beginIndexedPrimitives();
			rd->setVertexArray(shadowVAR);
			rd->sendIndices(G3D::RenderDevice::TRIANGLES, shadowIndexArray);
			rd->endIndexedPrimitives();

			for (int i = 0; i < shadowCachingChunkArray.size(); i++)
				shadowCachingChunkArray[i]->renderShadows(rd, light, caps, shadowVertexDistance);
		}

		// 005032a0
		void RenderScene::computeShadowVolumeGeometry(G3D::Array<int>& indexArray, G3D::Array<G3D::Vector3>& shadowVertex,
		                                              const G3D::GLight& light, bool generateLightCap, float shadowVertexDistance) const
		{
			renderStats.cpuShadow.tick();

			shadowVertex.resize(0, false);
			indexArray.resize(0, false);

			shadowVertex.append(-light.position.xyz().direction() * shadowVertexDistance);

			G3D::Vector3 worldLight = light.position.xyz().direction();

			for (int i = 0; i < shadowProxyArray.size(); i++) {
				const RenderSurface& proxy = shadowProxyArray[i];
				proxy.fullMesh->computeDirectionalShadowVolume(proxy.cframe, worldLight, indexArray, shadowVertex, generateLightCap);
			}

			renderStats.cpuShadow.tock();
		}

		// 005033e0
		void RenderScene::updateShadowVAR(const G3D::Array<G3D::Vector3>& shadowVertex)
		{
			size_t size = shadowVertex.size() * sizeof(G3D::Vector3) + 16;

			if (shadowVARArea.isNull() || shadowVARArea->totalSize() < size)
				shadowVARArea = G3D::VARArea::create(size);
			else
				shadowVARArea->reset();

			shadowVAR = G3D::VAR(shadowVertex, shadowVARArea);
		}
	}
}
