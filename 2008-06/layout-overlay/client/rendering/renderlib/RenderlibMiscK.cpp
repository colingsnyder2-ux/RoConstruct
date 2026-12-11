// =============================================================================
// renderscene__RenderSceneBase2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/renderscene__RenderSceneBase2008.cpp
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

#include "RenderLib/RenderSceneRender2008.h"
#include <exception>
#include <GLG3D/GLCaps.h>

namespace RBX
{
	namespace RenderBase
	{
		RenderSceneBase::RenderSceneBase()
			: colorClearValue(0.5f, 0.5f, 1.0f, 1.0f),
			  shadingQuality(-1.0f),
			  meshDetail(-1.0f)
		{
		}

		void RenderSceneBase::presetLighting(G3D::ReferenceCountedPointer<G3D::Sky> sky, G3D::LightingParameters skyParameters,
		                                     G3D::Color3 ambientTop, G3D::Color3 ambientBottom)
		{
			throw std::exception("shouldn't be here");
		}
	}

	namespace Render
	{
		bool materialDepthPtrSortProc(RenderSurface* const& A, RenderSurface* const& B)
		{
			return A->material < B->material || (A->material == B->material && A->z > B->z);
		}

		bool materialPtrSortProc(RenderSurface* const& A, RenderSurface* const& B)
		{
			return A->material < B->material;
		}

		bool depthPtrSortProc(RenderSurface* const& A, RenderSurface* const& B)
		{
			return A->z < B->z;
		}

		void sortByMaterialAndDepth(G3D::Array<RenderSurface*>& array)
		{
			std::sort(array.begin(), array.end(), &materialDepthPtrSortProc);
		}

		void sortByMaterial(G3D::Array<RenderSurface*>& array)
		{
			std::sort(array.begin(), array.end(), &materialPtrSortProc);
		}

		void sortByDepth(G3D::Array<RenderSurface*>& array)
		{
			std::sort(array.begin(), array.end(), &depthPtrSortProc);
		}

		void RenderScene::sendDiffuseProxyMeshGeometry(G3D::RenderDevice* rd) const
		{
			for (int i = diffuseProxyArray.size() - 1; i >= 0; i--)
			{
				RenderSurface* proxy = diffuseProxyArray[i];

				rd->setObjectToWorldMatrix(proxy->cframe);
				rd->setPolygonOffset(proxy->polygonOffset);
				proxy->material->configureRenderDevice(rd);
				RenderBase::Mesh::sendGeometry(proxy->mesh, rd);
			}
		}

		void RenderScene::transparentPass(G3D::RenderDevice* rd)
		{
			rd->setDepthTest(G3D::RenderDevice::DEPTH_LEQUAL);
			rd->setBlendFunc(G3D::RenderDevice::BLEND_SRC_ALPHA, G3D::RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA);
			rd->setDepthWrite(false);

			for (int p = 0; p < transparentProxyArray.size(); p++)
			{
				RenderSurface* proxy = transparentProxyArray[p];
				const RenderBase::MaterialBase::Level* material = proxy->material;

				rd->setObjectToWorldMatrix(proxy->cframe);
				rd->setPolygonOffset(proxy->polygonOffset);
				proxy->material->configureRenderDevice(rd);
				rd->setColor(G3D::Color4(material->color(), 1.0f - material->transparent()));
				RenderBase::Mesh::sendGeometry(proxy->mesh, rd);
			}
		}

		void RenderScene::reflectionPass(G3D::RenderDevice* rd)
		{
			if (G3D::GLCaps::supports_GL_EXT_texture_cube_map() && !lighting->environmentMap.isNull() &&
			    (lighting->environmentMap->getDimension() == G3D::Texture::DIM_CUBE_MAP ||
			     lighting->environmentMap->getDimension() == G3D::Texture::DIM_CUBE_MAP_NPOT))
			{
				rd->pushState();
				rd->setDepthTest(G3D::RenderDevice::DEPTH_LEQUAL);
				rd->setPolygonOffset(-0.2);
				rd->setBlendFunc(G3D::RenderDevice::BLEND_ONE, G3D::RenderDevice::BLEND_ONE);
				rd->disableLighting();
				rd->configureReflectionMap(1, lighting->environmentMap);
				rd->setDepthWrite(false);

				for (int p = 0; p < reflectProxyArray.size(); p++)
				{
					RenderSurface* proxy = reflectProxyArray[p];
					const RenderBase::MaterialBase::Level* material = proxy->material;

					rd->setPolygonOffset(proxy->polygonOffset);
					rd->setObjectToWorldMatrix(proxy->cframe);
					rd->setTexture(0, material->matte(rd));
					rd->setColor(G3D::Color3::white() * material->reflect());
					RenderBase::Mesh::sendGeometry(proxy->mesh, rd);
				}

				rd->popState();
			}
		}

		void RenderScene::classifyProxies()
		{
			for (int i = 0; i < proxyArray.size(); i++)
			{
				RenderSurface* ptr = &proxyArray[i];

				if (ptr->material != NULL)
				{
					if (ptr->material->transparent() > 0)
					{
						transparentProxyArray.append(ptr);
					}
					else
					{
						diffuseProxyArray.append(ptr);

						if (ptr->material->reflect() > 0)
						{
							reflectProxyArray.append(ptr);
						}
					}
				}
			}
		}

#ifdef RENDERSCENE_HEADER_DECLARES_SHADOW_VOLUME

		void RenderScene::renderShadowVolumeGeometry(G3D::RenderDevice* rd, const G3D::GLight& light, bool caps,
		                                             float shadowVertexDistance)
		{
			rd->beginIndexedPrimitives();
			rd->setVertexArray(shadowVAR);
			rd->sendIndices(G3D::RenderDevice::TRIANGLES, shadowIndexArray);
			rd->endIndexedPrimitives();

			for (int i = 0; i < shadowCachingChunkArray.size(); i++)
			{
				shadowCachingChunkArray[i]->renderShadows(rd, light, caps, shadowVertexDistance);
			}
		}

		void RenderScene::computeShadowVolumeGeometry(G3D::Array<int>& indexArray, G3D::Array<G3D::Vector3>& shadowVertex,
		                                              const G3D::GLight& light, bool generateLightCap,
		                                              float shadowVertexDistance) const
		{
			renderStats.cpuShadow.tick();

			shadowVertex.resize(0, false);
			indexArray.resize(0, false);

			// PARKED (97.07%->99.x%): 308 B = target size; only the x87 operand order of the first component differs (target fld st(0) / fmul [eax],
			// candidate fld [eax] / fmul st(1)). Rejected: -dir * dist (306 B), -(dir * dist) (306 B), named local.
			shadowVertex.append(shadowVertexDistance * -light.position.xyz().direction());

			G3D::Vector3 worldLight = light.position.xyz().direction();

			for (int i = 0; i < shadowProxyArray.size(); i++)
			{
				const RenderSurface& proxy = shadowProxyArray[i];
				proxy.fullMesh->computeDirectionalShadowVolume(proxy.cframe, worldLight, indexArray, shadowVertex,
				                                               generateLightCap);
			}

			renderStats.cpuShadow.tock();
		}

		void RenderScene::updateShadowVAR(const G3D::Array<G3D::Vector3>& shadowVertex)
		{
			size_t size = shadowVertex.size() * sizeof(G3D::Vector3) + 16;

			if (shadowVARArea.isNull() || shadowVARArea->totalSize() < size)
			{
				shadowVARArea = G3D::VARArea::create(size);
			}
			else
			{
				shadowVARArea->reset();
			}

			shadowVAR = G3D::VAR(shadowVertex, shadowVARArea);
		}

		void RenderScene::markStencilShadows(G3D::RenderDevice* rd, const G3D::GCamera& camera, const G3D::GLight& light)
		{
			static G3D::Array<G3D::Vector3> shadowVertex;

			float shadowVertexDistance = G3D::min(10000.0f, -camera.getFarPlaneZ() * 0.2f);

			shadowIndexArray.resize(0, false);
			computeShadowVolumeGeometry(shadowIndexArray, shadowVertex, light, true, shadowVertexDistance);
			updateShadowVAR(shadowVertex);

			rd->pushState();
			rd->setDepthTest(G3D::RenderDevice::DEPTH_LEQUAL);

			if (debugShadowVolumes)
			{
				rd->setColor(G3D::Color3::white() * 0.25f);
				rd->setCullFace(G3D::RenderDevice::CULL_NONE);
				rd->setBlendFunc(G3D::RenderDevice::BLEND_ONE, G3D::RenderDevice::BLEND_ONE);
				rd->setDepthWrite(false);
			}
			else
			{
				rd->setDepthWrite(false);
				rd->setColorWrite(false);
				rd->setDepthTest(G3D::RenderDevice::DEPTH_LESS);
				rd->setPolygonOffset(0.2);

				if (G3D::GLCaps::supports_two_sided_stencil())
				{
					rd->setCullFace(G3D::RenderDevice::CULL_NONE);
					rd->setStencilOp(G3D::RenderDevice::STENCIL_KEEP, G3D::RenderDevice::STENCIL_DECR_WRAP,
					                 G3D::RenderDevice::STENCIL_KEEP, G3D::RenderDevice::STENCIL_KEEP,
					                 G3D::RenderDevice::STENCIL_INCR_WRAP, G3D::RenderDevice::STENCIL_KEEP);
				}
				else
				{
					rd->setCullFace(G3D::RenderDevice::CULL_BACK);
					rd->setStencilOp(G3D::RenderDevice::STENCIL_KEEP, G3D::RenderDevice::STENCIL_DECR_WRAP,
					                 G3D::RenderDevice::STENCIL_KEEP);
				}

				rd->disableLighting();
			}

			rd->setShadeMode(G3D::RenderDevice::SHADE_FLAT);
			rd->setObjectToWorldMatrix(G3D::CoordinateFrame());
			renderShadowVolumeGeometry(rd, light, true, shadowVertexDistance);

			if (!G3D::GLCaps::supports_two_sided_stencil() && !debugShadowVolumes)
			{
				rd->setCullFace(G3D::RenderDevice::CULL_FRONT);
				rd->setStencilOp(G3D::RenderDevice::STENCIL_KEEP, G3D::RenderDevice::STENCIL_INCR_WRAP,
				                 G3D::RenderDevice::STENCIL_KEEP);
				renderShadowVolumeGeometry(rd, light, true, shadowVertexDistance);
				rd->setCullFace(G3D::RenderDevice::CULL_BACK);
				rd->setStencilOp(G3D::RenderDevice::STENCIL_KEEP, G3D::RenderDevice::STENCIL_DECR_WRAP,
				                 G3D::RenderDevice::STENCIL_KEEP);
			}

			rd->popState();
		}
#endif

		RenderScene::RenderScene()
			: shadows(false),
			  cameraDistance(G3D::inf()),
			  debugShadowVolumes(false)
		{
			desiredLighting = lighting = G3D::Lighting::create();
		}

		RenderScene::~RenderScene()
		{
		}

		void RenderScene::setThrottle(float t, float m, bool s, float c)
		{
			t = G3D::clamp(t, 0.0f, 100.0f);
			if (t != shadingQuality || m != meshDetail || s != shadows || c != cameraDistance)
			{
				shadingQuality = t;
				meshDetail = m;
				cameraDistance = c;
				shadows = s;

				lighting = effectSettings.update(t, m, s, c, desiredLighting, desiredSkyParameters, skyParameters);
			}
		}

		void RenderScene::setLighting(const G3D::ReferenceCountedPointer<G3D::Lighting>& L)
		{
			desiredLighting = L;
			lighting = effectSettings.update(shadingQuality, meshDetail, shadows, cameraDistance, desiredLighting,
			                                 desiredSkyParameters, skyParameters);
		}

		void RenderScene::presetLighting(G3D::ReferenceCountedPointer<G3D::Sky> sky, G3D::LightingParameters skyParameters,
		                                 G3D::Color3 ambientTop, G3D::Color3 ambientBottom)
		{
			this->sky = sky;
			desiredSkyParameters = skyParameters;

			G3D::ReferenceCountedPointer<G3D::Lighting> lighting = G3D::Lighting::create();
			lighting->ambientTop = ambientTop;
			lighting->ambientBottom = ambientBottom;

			G3D::GLight sun = G3D::GLight::directional(skyParameters.lightDirection, skyParameters.lightColor * 0.9f);
			lighting->shadowedLightArray.append(sun);

			if (sky.notNull())
			{
				lighting->environmentMap = sky->getEnvironmentMap();
			}

			setLighting(lighting);
		}
	}
}

template class G3D::ReferenceCountedPointer<G3D::Lighting>;
template class std::pair<RBX::Render::RenderSurface * *,RBX::Render::RenderSurface * *>;
template void G3D::Array<RBX::Render::RenderSurface>::resize(int, bool);
