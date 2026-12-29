// EffectSettings.h
// Render quality settings shared by the effects.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/Rect2D.h>
#include <GLG3D/RenderDevice.h>
#include <GLG3D/Shader.h>
#include <GLG3D/Texture.h>

namespace RBX
{
	namespace Render
	{
		class DepthBlur
		{
		private:
			G3D::ReferenceCountedPointer<G3D::Shader> shader;
			G3D::ReferenceCountedPointer<G3D::Texture> depth;
			G3D::ReferenceCountedPointer<G3D::Texture> color;
		private:
			void allocateTextures(const G3D::Rect2D& screenRect);
		public:
			//DepthBlur(const DepthBlur&);
			DepthBlur();

			void apply(G3D::RenderDevice* rd);
			//DepthBlur& operator=(const DepthBlur&);
		};
	}
}
#include <GLG3D/ToneMap.h>
#include <GLG3D/LightingParameters.h>

namespace RBX
{
	namespace Render
	{
		class EffectSettings
		{
		private:
			bool _stencilShadows;
			bool _alphaBlendShadowLights;
			bool _useAllLightsInUnshadowedPass;
			bool _skyBox;
			bool _toneMap;
			bool _hemisphereLighting;
			bool _depthBlur;
			float _farCullZ;
			float _groundLOD;
			float _LODShift;
		public:
			G3D::ReferenceCountedPointer<G3D::Lighting> update(float, float, bool, float, const G3D::ReferenceCountedPointer<G3D::Lighting>&, const G3D::LightingParameters&, G3D::LightingParameters&);

			bool stencilShadows() const
			{
				return _stencilShadows;
			}
			bool hemisphereLighting() const
			{
				return _hemisphereLighting;
			}
			bool skyBox() const
			{
				return _skyBox;
			}
			float farCullZ() const { return _farCullZ; }
			bool alphaBlendShadowLights() const
			{
				return _alphaBlendShadowLights;
			}
			bool useAllLightsInUnshadowedPass() const
			{
				return _useAllLightsInUnshadowedPass;
			}
			float groundLOD() const;
			float LODShift() const { return _LODShift; }
			bool applyToneMap() const
			{
				return _toneMap;
			}
			bool applyDepthBlur() const
			{
				return _depthBlur;
			}

			static G3D::ToneMap* getToneMap();
			static DepthBlur* getDepthBlur();
		};
	}
}
