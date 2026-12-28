// RenderEffects.h
// Declares DepthBlur, EffectSettings.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/Rect2D.h>
#include <GLG3D/RenderDevice.h>
#include <GLG3D/Shader.h>
#include <GLG3D/Texture.h>
#include <GLG3D/ToneMap.h>
#include <GLG3D/LightingParameters.h>

namespace RBX
{
	namespace Render
	{
		class DepthBlur
		{
		private:
			G3D::ReferenceCountedPointer<G3D::Shader> shader;                 // +0x0
			G3D::ReferenceCountedPointer<G3D::Texture> depth;                 // +0x4
			G3D::ReferenceCountedPointer<G3D::Texture> color;                 // +0x8
		private:
			void allocateTextures(const G3D::Rect2D& screenRect);             // 005071d0
		public:
			DepthBlur();                                                      // 00507740

			void apply(G3D::RenderDevice* rd);                                // 00507420
		};

		class EffectSettings
		{
		private:
			bool _stencilShadows;                                             // +0x0
			bool _alphaBlendShadowLights;                                     // +0x1
			bool _useAllLightsInUnshadowedPass;                               // +0x2
			bool _skyBox;                                                     // +0x3
			bool _toneMap;                                                    // +0x4
			bool _hemisphereLighting;                                         // +0x5
			bool _depthBlur;                                                  // +0x6
			float _farCullZ;                                                  // +0x8
			float _groundLOD;                                                 // +0xc
			float _LODShift;                                                  // +0x10
		public:
			G3D::ReferenceCountedPointer<G3D::Lighting> update(float shadingDetail, float meshDetail, bool shadows,
				float cameraDistanceFromCharacters, const G3D::ReferenceCountedPointer<G3D::Lighting>& desiredLighting,
				const G3D::LightingParameters& desiredSkyParameters, G3D::LightingParameters& outSkyParameters);  // 00506dd0

			static G3D::ToneMap* getToneMap();                                // 00506b80
			static DepthBlur* getDepthBlur();                                 // 00506c00
		};
	}
}
