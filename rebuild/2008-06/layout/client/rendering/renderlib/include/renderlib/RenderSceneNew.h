// RenderSceneNew.h
// Declares EffectSettings, RenderScene.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "RenderLib/RenderSceneRender.h"
#include <G3D/Color4.h>
#include <G3D/Vector3.h>
#include <OgreMaterial.h>
#include <OgreMesh.h>

struct NativeRenderSceneLayout;

namespace Ogre
{
	class RbxSceneNode;
	class RbxEntity;
	class VisualEngine;    // OgreRbx/VisualEngine2008.h (scene manager at +0x4)
}

namespace RBX
{
	namespace RenderNew
	{
		class EffectSettings
		{
			friend struct ::NativeRenderSceneLayout;
		private:
			bool _stencilShadows;                                                     // +0x0
			bool _alphaBlendShadowLights;                                             // +0x1
			bool _useAllLightsInUnshadowedPass;                                       // +0x2
			bool _skyBox;                                                             // +0x3
			bool _toneMap;                                                            // +0x4
			bool _hemisphereLighting;                                                 // +0x5
			bool _depthBlur;                                                          // +0x6
			float _farCullZ;                                                          // +0x8
			float _groundLOD;                                                         // +0xc
			float _LODShift;                                                          // +0x10
		public:
			// Donor Render::EffectSettings getter shape (tools/rbxgs RenderLib/EffectSettings.h); the light helper
			// 007a9d30 reads +0x0 for Light::setCastShadows.
			bool stencilShadows() const
			{
				return _stencilShadows;
			}
			// Donor Render::EffectSettings getter; render 007ab2cc passes +0x2 to updateLights 007a9d30.
			bool useAllLightsInUnshadowedPass() const
			{
				return _useAllLightsInUnshadowedPass;
			}
			// Direct calls in update 007afce0 target local static initializer 007afc60.
			static G3D::ToneMap* getToneMap();
			G3D::ReferenceCountedPointer<G3D::Lighting> update(float, float, bool, float,
			                                                   const G3D::ReferenceCountedPointer<G3D::Lighting>&,
			                                                   const G3D::LightingParameters&,
			                                                   G3D::LightingParameters&);   // 007afce0 (not built)
		};

		class RenderScene : public RenderBase::RenderSceneBase
		{
			friend struct ::NativeRenderSceneLayout;
		private:
			Ogre::RbxSceneNode* rootNode;                                             // +0x268
			Ogre::RbxEntity* entity;                                                  // +0x26c
			Ogre::MaterialPtr material;                                               // +0x270
			Ogre::MeshPtr mesh;                                                       // +0x27c
			G3D::Array<Render::RenderSurface> proxyArray;                             // +0x288
			G3D::Array<Render::RenderSurface*> diffuseProxyArray;                     // +0x294
			G3D::Array<Render::RenderSurface*> reflectProxyArray;                     // +0x2a0
			G3D::Array<Render::RenderSurface*> transparentProxyArray;                 // +0x2ac
			G3D::Array<Render::RenderSurface> shadowProxyArray;                       // +0x2b8
			G3D::Array<G3D::ReferenceCountedPointer<RenderBase::Chunk> > shadowCachingChunkArray; // +0x2c4
			G3D::VAR shadowVAR;                                                       // +0x2d0
			G3D::ReferenceCountedPointer<G3D::VARArea> shadowVARArea;                 // +0x2f0
			EffectSettings effectSettings;                                            // +0x2f4
			G3D::ReferenceCountedPointer<G3D::Lighting> desiredLighting;              // +0x308
			G3D::ReferenceCountedPointer<G3D::Lighting> lighting;                     // +0x30c
			bool shadows;                                                             // +0x310
			float cameraDistance;                                                     // +0x314
			G3D::Array<unsigned int> shadowIndexArray;                                // +0x318
		public:
			bool debugShadowVolumes;                                                  // +0x324
			G3D::Color4 shadowColor;                                                  // +0x328
			G3D::Color3 colorShiftTop;                                                // +0x338
			G3D::Color3 colorShiftBottom;                                             // +0x344
			float brightness;                                                         // +0x350
			G3D::Color3 ambient;                                                      // +0x354
			// Lighting +0x298 .. +0x2d0 (no reflected property; semantic names unknown), zeroed by the ctor
			G3D::Vector3 lightingTerm0;                                               // +0x360
			G3D::Vector3 lightingTerm1;                                               // +0x36c
			G3D::Vector3 lightingTerm2;                                               // +0x378
			G3D::Vector3 lightingTerm3;                                               // +0x384
			G3D::Vector3 lightingTerm4;                                               // +0x390
			G3D::LightingParameters desiredSkyParameters;                             // +0x3a0
			G3D::LightingParameters skyParameters;                                    // +0x498

		public:
			RenderScene();                                                            // 007aae40
			virtual ~RenderScene();                                                   // 007aaa30 (not built; ??_G 007aae20)

			virtual void presetLighting(G3D::ReferenceCountedPointer<G3D::Sky> sky, G3D::LightingParameters skyParameters,
			                            G3D::Color3 ambientTop, G3D::Color3 ambientBottom);   // 007aacc0
			void setLighting(const G3D::ReferenceCountedPointer<G3D::Lighting>& L);    // 007aa8b0
			virtual void setThrottle(float t, float m, bool s, float c);              // 007aa770
			// 007ab0a0 (body: RenderSceneNew2008.cpp, near miss). Friend access it needs: RenderLib/Material2008.h
			// RenderNew::Material::Level::ogreMaterial +0x2c, RenderLib/TextureProxy2008.h RenderNew::TextureProxy::ogreTexture
			// +0x54, AppUnit67C_2008/RbxSubEntity2008.h RbxSubEntity +0xf0 / +0x13c / +0x140, ViewNew/RenderBaseMesh.h Mesh
			// levels / +0x80 / +0x84 / sharedMesh / varDirty. Still reached by fixed offsets in the unit (headers not owned
			// here, proposals filed): RbxEntity +0x279 / +0x27c / +0x29c / +0x2a0, RbxSubMesh::bounds +0xcc and
			// RenderSceneBase::chunkArray +0x8.
			virtual void render(G3D::RenderDevice* rd, const G3D::GCamera& camera);
		private:
			// 007a9d30 (thiscall, ret 8; render 007ab2de passes the VisualEngine and EffectSettings +0x2 by value).
			// INFERRED name (registry placeholder func_007a9d30; the 2007 openrbx stub calls it FUN_0052c9b0).
			void updateLights(Ogre::VisualEngine* engine, bool useAllLights);
		};
	}
}
