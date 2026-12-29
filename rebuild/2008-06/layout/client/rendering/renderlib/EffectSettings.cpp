// EffectSettings.cpp
// Chooses which visual effects and lights to use for the current detail level.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/RenderEffects.h"

bool compareLights(const G3D::GLight& A, const G3D::GLight& B);

namespace RBX
{
	namespace Render
	{
		G3D::ToneMap* EffectSettings::getToneMap()
		{
			static std::auto_ptr<G3D::ToneMap> toneMap(new G3D::ToneMap());
			return toneMap.get();
		}

		DepthBlur* EffectSettings::getDepthBlur()
		{
			static std::auto_ptr<DepthBlur> depthBlur(new DepthBlur());
			return depthBlur.get();
		}

		// Enables effects by detail level and trims the lighting to the supported light counts.
		G3D::ReferenceCountedPointer<G3D::Lighting> EffectSettings::update(float shadingDetail, float meshDetail,
		    bool shadows, float cameraDistanceFromCharacters,
		    const G3D::ReferenceCountedPointer<G3D::Lighting>& desiredLighting,
		    const G3D::LightingParameters& desiredSkyParameters, G3D::LightingParameters& outSkyParameters)
		{
			int lightCount = desiredLighting->lightArray.size();
			int shadowLightCount = desiredLighting->shadowedLightArray.size();
			int numShadowLights = shadowLightCount >= 8 ? 8 : shadowLightCount;
			int maxLights = G3D::glGetInteger(GL_MAX_LIGHTS) - 3;
			int numNonShadowLights = lightCount >= maxLights ? maxLights : lightCount;
			numNonShadowLights = numNonShadowLights > 0 ? numNonShadowLights : 0;

			_groundLOD = 1.0f;
			_LODShift = 0.0f;
			_skyBox = false;
			_alphaBlendShadowLights = true;
			_stencilShadows = false;
			_useAllLightsInUnshadowedPass = false;
			_toneMap = false;
			_hemisphereLighting = false;
			_depthBlur = false;
			_farCullZ = -G3D::inf();

			G3D::ReferenceCountedPointer<G3D::Lighting> lighting = G3D::Lighting::create();
			*lighting = *desiredLighting;

			G3D::glGetInteger(GL_STENCIL_BITS);

			if (shadingDetail >= 10)
			{
				_skyBox = true;
			}

			_groundLOD = meshDetail * 0.01f;

			if (shadingDetail >= 30.0f)
			{
				_hemisphereLighting = true;
			}

			_LODShift = meshDetail * 0.02f - 1.0f;

			if (shadows && numShadowLights > 0)
			{
				_stencilShadows = true;
				numShadowLights = 1;

				if (numNonShadowLights == 0)
				{
					_alphaBlendShadowLights = false;
				}
			}

			lighting->shadowedLightArray.sort(compareLights);

			int excessShadowLights = lighting->shadowedLightArray.size() - numShadowLights;

			if (excessShadowLights > 0)
			{
				for (int i = 0; i < excessShadowLights; i++)
				{
					lighting->lightArray.append(
					    lighting->shadowedLightArray[lighting->shadowedLightArray.size() - excessShadowLights + i]);
				}

				lighting->shadowedLightArray.resize(lighting->shadowedLightArray.size() - excessShadowLights, true);
			}

			lighting->lightArray.sort(compareLights);

			int excessLights = lighting->lightArray.size() - numNonShadowLights;

			if (excessLights > 0)
			{
				lighting->lightArray.resize(lighting->lightArray.size() - excessLights, true);
			}

			_useAllLightsInUnshadowedPass = !_stencilShadows;

			for (int i = 0; i < lighting->lightArray.size(); i++)
			{
				G3D::GLight& l = lighting->lightArray[i];
				l.color *= 1.0f;
			}
			for (int i = 0; i < lighting->shadowedLightArray.size(); i++)
			{
				G3D::GLight& l = lighting->shadowedLightArray[i];
				l.color *= 1.0f;
			}

			if (_toneMap)
			{
				getToneMap()->setEnabled(true);
				lighting = getToneMap()->prepareLighting(lighting);
				outSkyParameters = getToneMap()->prepareLightingParameters(desiredSkyParameters);
			}
			else
			{
				outSkyParameters = desiredSkyParameters;
			}

			return lighting;
		}
	}
}

#include <GLG3D/Draw.h>

namespace RBX
{
	namespace Render
	{
		// Creates screen-sized depth and color textures, reusing them if the size is unchanged.
		void DepthBlur::allocateTextures(const G3D::Rect2D& screenRect)
		{
			if (!depth.isNull() && depth->vector2Bounds() == screenRect.wh())
			{
				return;
			}

			depth = G3D::Texture::createEmpty("Depth Buffer", static_cast<int>(screenRect.width()), static_cast<int>(screenRect.height()),
			    G3D::TextureFormat::depth(0), G3D::Texture::DIM_2D_NPOT, G3D::Texture::Settings::video());

			color = G3D::Texture::createEmpty("Color Buffer", static_cast<int>(screenRect.width()), static_cast<int>(screenRect.height()),
			    G3D::TextureFormat::RGB8, G3D::Texture::DIM_2D_NPOT, G3D::Texture::Settings::video());

			shader->args.set("depth", depth);
			shader->args.set("color", color);
		}

		// Copies the screen and redraws it through the blur shader.
		void DepthBlur::apply(G3D::RenderDevice* rd)
		{
			if (!shader.isNull())
			{
				rd->push2D();

				G3D::Rect2D screenRect = rd->getViewport();

				allocateTextures(screenRect);

				depth->copyFromScreen(screenRect, true);
				color->copyFromScreen(screenRect, true);

				rd->setShader(shader);

				G3D::Draw::fastRect2D(screenRect, rd, G3D::Color4(G3D::Color3::white(), 1));

				rd->pop2D();
			}
		}

		// Compiles the blur shader when the graphics card supports it.
		DepthBlur::DepthBlur()
		{
			if (G3D::GLCaps::supports_GL_ARB_shader_objects() && G3D::GLCaps::supports_GL_ARB_shading_language_100() &&
			    G3D::GLCaps::supports_GL_EXT_texture_rectangle())
			{
				shader = G3D::Shader::fromStrings(
					"",
					STR(
					uniform sampler2D depth;
				uniform sampler2D color;
				void main(void) {
					float d = texture2D(depth, gl_TexCoord[0].xy).r;
					float b = max(0.0, d - 0.99) * 100.0;
					vec2 s = g3d_sampler2DInvSize(color) * b * 2.0;
					vec3 c0 = texture2D(color, gl_TexCoord[0].xy + vec2( s.x, s.y)).rgb;
					vec3 c1 = texture2D(color, gl_TexCoord[0].xy + vec2(-s.x, s.y)).rgb;
					vec3 c2 = texture2D(color, gl_TexCoord[0].xy + vec2( s.x, -s.y)).rgb;
					vec3 c3 = texture2D(color, gl_TexCoord[0].xy + vec2(-s.x, -s.y)).rgb;
					vec3 c4 = texture2D(color, gl_TexCoord[0].xy + vec2( 0, s.y)).rgb;
					vec3 c5 = texture2D(color, gl_TexCoord[0].xy + vec2(-s.x, 0)).rgb;
					vec3 c6 = texture2D(color, gl_TexCoord[0].xy + vec2( 0, -s.y)).rgb;
					vec3 c7 = texture2D(color, gl_TexCoord[0].xy + vec2( s.x, 0)).rgb;
					vec3 c8 = texture2D(color, gl_TexCoord[0].xy).rgb;
					gl_FragColor.rgb = (c0 + c1 + c2 + c3 + c4 + c5 + c6 + c7 + c8) / 9.0;
					gl_FragColor.a = 1.0;
				}
				)
				);

				shader->setPreserveState(false);
			}
		}
	}
}
