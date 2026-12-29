// RenderScene.h
// Declares RenderSceneBase, Render::RenderSurface, and Render::RenderScene.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/Array.h>
#include <G3D/Color3.h>
#include <G3D/Color4.h>
#include <G3D/ReferenceCount.h>
#include <G3D/GCamera.h>
#include <GLG3D/Sky.h>
#include <GLG3D/LightingParameters.h>
#include "RenderLib/AggregateChunk.h"
#include "RenderLib/RenderStats.h"
#include "RenderLib/Material.h"
#include "RenderLib/EffectSettings.h"
#include <G3D/CoordinateFrame.h>
#include <GLG3D/VAR.h>
#include <GLG3D/VARArea.h>

namespace G3D
{
	class RenderDevice;
}

namespace RBX
{
	namespace RenderBase
	{
		class SceneManager;

		class RenderSceneBase
		{
			friend class SceneManager;

		protected:
			// Read directly by the derived RenderNew::RenderScene::render 007ab0a0 ([ebp+8] / [ebp+0xc] at 007ab4dc /
			// 007ab645 / 007acb3c); the 2007 analog (openrbx RenderLibNew/RenderScene.cpp) uses it as a direct member.
			G3D::Array<G3D::ReferenceCountedPointer<Chunk> > chunkArray;   // +0x08
		public:
			G3D::Color4 colorClearValue;                                     // +0x14
		protected:
			float shadingQuality;                                            // +0x24
			float meshDetail;                                                // +0x28
		public:
			RenderStats renderStats;                                         // +0x30

		public:
			RenderSceneBase();                                               // 00504fd0
			virtual ~RenderSceneBase()                                       // 005039d0 (??_G 00503a30)
			{
				// header-inline: Render::RenderScene 00503a60 and RenderNew::RenderScene 007aaa30 inline it (vptr
				// 00827424, then the chunk Array dtor); the out-of-line copy 005039d0 serves their EH unwind funclets
				// (007cb533, 007ed3f3).
			}

			virtual void presetLighting(G3D::ReferenceCountedPointer<G3D::Sky> sky, G3D::LightingParameters skyParameters,
			                            G3D::Color3 ambientTop, G3D::Color3 ambientBottom);   // 005039e0
			virtual void setThrottle(float shadingQuality, float meshDetail, bool shadows, float cameraDistance) = 0;
			virtual float getShadingQuality() const                          // 00503cb0 (folded)
			{
				return shadingQuality;
			}
			virtual float getMeshDetail() const                              // 007b76d0 (folded)
			{
				return meshDetail;
			}
			virtual void render(G3D::RenderDevice* rd, const G3D::GCamera& camera) = 0;
		};
	}

	namespace Render
	{
		class RenderSurface
		{
		public:
			G3D::CoordinateFrame cframe;                                      // +0x00
			float z;                                                          // +0x30
			const RenderBase::MaterialBase::Level* material;                  // +0x34
			float polygonOffset;                                              // +0x38
			const RenderBase::Mesh::Level* mesh;                              // +0x3c
			G3D::ReferenceCountedPointer<RenderBase::Mesh> fullMesh;          // +0x40
			RenderSurface() : material(NULL), polygonOffset(0), mesh(NULL) {}   // INFERRED inline ctor (batch 47 scratch compile)
		};

		bool depthPtrSortProc(RenderSurface* const& A, RenderSurface* const& B);           // 00505240
		bool materialDepthPtrSortProc(RenderSurface* const& A, RenderSurface* const& B);   // 005051e0
		bool materialPtrSortProc(RenderSurface* const& A, RenderSurface* const& B);        // 00505220

		// std::sort with the procs above (std::_Sort 00505780 and its helpers 00505270..00505730)
		void sortByDepth(G3D::Array<RenderSurface*>& array);                               // 005058c0
		void sortByMaterial(G3D::Array<RenderSurface*>& array);                            // 00505890
		void sortByMaterialAndDepth(G3D::Array<RenderSurface*>& array);                    // 00505860 (render 00504ba5)

		class RenderScene : public RenderBase::RenderSceneBase
		{
		private:
			G3D::Array<RenderSurface> proxyArray;                                     // +0x268
			G3D::Array<RenderSurface*> diffuseProxyArray;                             // +0x274
			G3D::Array<RenderSurface*> reflectProxyArray;                             // +0x280
			G3D::Array<RenderSurface*> transparentProxyArray;                         // +0x28c
			G3D::Array<RenderSurface> shadowProxyArray;                               // +0x298
			G3D::Array<G3D::ReferenceCountedPointer<RenderBase::Chunk> > shadowCachingChunkArray; // +0x2a4
			G3D::VAR shadowVAR;                                                       // +0x2b0
			G3D::ReferenceCountedPointer<G3D::VARArea> shadowVARArea;                 // +0x2d0
			EffectSettings effectSettings;                                            // +0x2d4
			G3D::ReferenceCountedPointer<G3D::Lighting> desiredLighting;              // +0x2e8
			G3D::ReferenceCountedPointer<G3D::Lighting> lighting;                     // +0x2ec
			bool shadows;                                                             // +0x2f0
			float cameraDistance;                                                     // +0x2f4
			G3D::Array<int> shadowIndexArray;                                         // +0x2f8 (INFERRED int: index type of Mesh::computeDirectionalShadowVolume 00549050)

			void turnOnLights(G3D::RenderDevice* rd, bool allLights) const;            // 00502100 (private in the donor RenderScene.h)

			// Donor RenderLib/RenderScene.h private helpers (names and signatures from the donor; 2008-06 call sites in
			// computeProxyArrays 00504b60 and render 00504bf0: thiscall, rd / camera / light arguments as pushed there).
			void clearProxyArrays();                                                  // 00504b00
			void allocateProxies(G3D::RenderDevice* rd, const G3D::GCamera& camera);  // 00504290 (00504b85: push camera, rd)
			void classifyProxies();                                                   // 00503540
			void computeProxyArrays(G3D::RenderDevice* rd, const G3D::GCamera& camera); // 00504b60 (ret 8)
			void sendDiffuseProxyMeshGeometry(G3D::RenderDevice* rd) const;           // 00502370
			void markStencilShadows(G3D::RenderDevice* rd, const G3D::GCamera& camera, const G3D::GLight& light); // 00503fe0
			// INFERRED names/signatures (donor RenderScene.h private helpers; call sites in markStencilShadows 00503fe0):
			void renderShadowVolumeGeometry(G3D::RenderDevice* rd, const G3D::GLight& light, bool caps, float shadowVertexDistance); // 00502b00
			void computeShadowVolumeGeometry(G3D::Array<int>& indexArray, G3D::Array<G3D::Vector3>& shadowVertex, const G3D::GLight& light, bool generateLightCap, float shadowVertexDistance) const; // 005032a0
			void updateShadowVAR(const G3D::Array<G3D::Vector3>& shadowVertex);       // 005033e0
			void reflectionPass(G3D::RenderDevice* rd);                               // 00502b90
			void transparentPass(G3D::RenderDevice* rd);                              // 005023e0
		public:
			bool debugShadowVolumes;                                                  // +0x304
			G3D::ReferenceCountedPointer<G3D::Sky> sky;                               // +0x308
			G3D::LightingParameters desiredSkyParameters;                             // +0x310
			G3D::LightingParameters skyParameters;                                    // +0x408

		public:
			RenderScene();                                                            // 00505040
			virtual ~RenderScene();                                                   // 00503a60 (??_G 00503fc0)

			virtual void presetLighting(G3D::ReferenceCountedPointer<G3D::Sky> sky, G3D::LightingParameters skyParameters,
			                            G3D::Color3 ambientTop, G3D::Color3 ambientBottom);   // 00503cc0
			void setLighting(const G3D::ReferenceCountedPointer<G3D::Lighting>& L);    // 00502e70
			virtual void setThrottle(float t, float m, bool s, float c);              // 00502d30
			virtual void render(G3D::RenderDevice* rd, const G3D::GCamera& camera);    // 00504bf0 (RenderSceneRecovery_00504b60.cpp)
		};
	}
}
