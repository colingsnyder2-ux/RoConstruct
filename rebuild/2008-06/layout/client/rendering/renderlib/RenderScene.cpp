// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "OgreRbxEntityImports/OgreAxisAlignedBox.h"
#include "util/Sound.h"
#include <fmod.hpp>
#include <RenderLib/RenderSceneRender2008.h>
#include "AppUnit500/RenderSpecData.h"
#include <G3D/RegistryUtil.h>
#include "ViewNew/RenderBaseMesh.h"
#include "RenderLib/TextureProxy2008.h"
#include "RenderLib/RenderStats.h"
#include "v8datamodel/Stats.h"

namespace RBX
{
	bool InstanceHandle::empty() const
	{
		return !target;
	}
}

void countSounds(const std::map<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> >& sounds,
    size_t& numSounds, size_t& numUnusedSounds);

void SoundServiceStatsItem::update()
{
	if (service->system)
	{
		formatValue(service->fmod_version, "fmod %08x", service->fmod_version);

		int current, max;
		if (FMOD::Memory_GetStats(&current, &max) == FMOD_OK)
		{
			currentalloced = current;
			maxalloced = max;
		}

		size_t* unused = &numUnusedSounds;
		size_t* sounds = &numSounds;
		const RBX::Soundscape::SoundService* soundService = service;
		*unused = 0;
		*sounds = 0;
		countSounds(soundService->loadedSounds, *sounds, *unused);
		countSounds(soundService->loaded3DSounds, *sounds, *unused);
	}
	else
	{
		std::string disabled("-disabled-");
		val = 0;
		sValue = disabled;
	}
}

namespace RBX
{
	namespace Soundscape
	{
		inline void SoundService::onServiceProvider(
		    const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			Notifier<RunService, Heartbeat>::disconnect(ServiceProvider::find<RunService>(oldProvider), this);

			if (statsItem)
			{
				statsItem->setParent(NULL);
				statsItem.reset();
			}

			if (oldProvider)
				closeFmod();

			Notifier<RunService, Heartbeat>::connect(ServiceProvider::find<RunService>(newProvider), this);

			if (newProvider)
			{
				openFmod();
				loadStockSounds();

				if (Stats::StatsService* stats = newProvider->create<Stats::StatsService>())
				{
					statsItem = Creatable<Instance>::create<SoundServiceStatsItem>(this);
					statsItem->setParent(stats);
				}
			}
		}
	}

// INFERRED: the original most likely had these as header-inline members, emitted out of line where render calls

	namespace RenderBase
	{
		const G3D::Vector3& Mesh::getVertex(int index) const
		{
			if (index < 0 || index >= visibleGeometry.vertexArray.size())
				throw std::exception("RBX Mesh::getVertex() index out of range");
			return visibleGeometry.vertexArray[index];
		}

		const G3D::Vector3& Mesh::getNormal(int index) const
		{
			if (index < 0 || index >= visibleGeometry.normalArray.size())
				throw std::exception("RBX Mesh::getNormal() index out of range");
			return visibleGeometry.normalArray[index];
		}
	}

	namespace Render
	{
		void RenderScene::clearProxyArrays()
		{
			// diffuseProxyArray: G3D::Array<RenderSurface*> at +0x274
			diffuseProxyArray.resize(0, false);
			// shadowProxyArray: G3D::Array<RenderSurface> at +0x298
			shadowProxyArray.resize(0, false);
			// reflectProxyArray: G3D::Array<RenderSurface*> at +0x280
			reflectProxyArray.resize(0, false);
			// transparentProxyArray: G3D::Array<RenderSurface*> at +0x28c
			transparentProxyArray.resize(0, false);
			// proxyArray: G3D::Array<RenderSurface> at +0x268
			proxyArray.resize(0, false);
			// shadowCachingChunkArray: G3D::Array<G3D::ReferenceCountedPointer<RenderBase::Chunk>> at +0x2a4
			shadowCachingChunkArray.resize(0, false);
		}

		void RenderScene::turnOnLights(G3D::RenderDevice* rd, bool allLights) const
		{
			rd->enableLighting();

			for (int i = 0; i < lighting->lightArray.size(); i++)
			{
				rd->setLight(i, lighting->lightArray[i]);
			}

			if (allLights)
			{
				for (int i = 0; i < lighting->shadowedLightArray.size(); i++)
				{
					rd->setLight(lighting->lightArray.size() + i, lighting->shadowedLightArray[i]);
				}
			}

			G3D::Color3 average = (lighting->ambientTop + lighting->ambientBottom) / 2.0f;
			rd->setAmbientLightColor(average);

			int runningTotal = lighting->shadowedLightArray.size() * 2;

			G3D::Vector3 direction = G3D::Vector3(-0.4f, -1.0f, 0.1f);
			if (lighting->shadowedLightArray.size() > 0)
			{
				direction = -lighting->shadowedLightArray.front().position.xyz();
			}

			if (effectSettings.hemisphereLighting())
			{
				if (lighting->ambientBottom != average)
				{
					rd->setLight(runningTotal,
					    G3D::GLight::directional(direction, lighting->ambientBottom - average, false, true));
					runningTotal++;
				}

				if (lighting->ambientTop != average)
				{
					rd->setLight(runningTotal + 1,
					    G3D::GLight::directional(G3D::Vector3::unitY(), lighting->ambientTop - average, false, true));
				}
			}
		}

		// 00504b60
		void RenderScene::computeProxyArrays(G3D::RenderDevice* rd, const G3D::GCamera& camera)
		{
			renderStats.computeProxyArrays.tick();

			clearProxyArrays();          // 00504b00
			allocateProxies(rd, camera); // 00504290
			classifyProxies();           // 00503540

			renderStats.sort.tick();

			sortByMaterialAndDepth(diffuseProxyArray);
			sortByMaterial(reflectProxyArray);
			sortByDepth(transparentProxyArray);

			renderStats.sort.tock();
			renderStats.computeProxyArrays.tock();

			renderStats.diffuseProxyCount = diffuseProxyArray.size();
		}

		// 00504bf0
		void RenderScene::render(G3D::RenderDevice* rd, const G3D::GCamera& camera)
		{
			int startTriangleCount = rd->getTriangleCount();
			int markShadowsTriCount = 0;
			int unshadowedTriCount = 0;
			int shadowedTriCount = 0;

			renderStats.cpuRenderTotal.tick();

			rd->setStencilConstant(0);
			rd->setStencilClearValue(0);
			rd->setProjectionAndCameraMatrix(camera);

			if (effectSettings.applyToneMap())
			{
				effectSettings.getToneMap()->beginFrame(rd);
			}

			rd->setColorClearValue(colorClearValue);
			rd->clear(sky.isNull() || !effectSettings.skyBox(), true, true);

			if (sky.notNull() && effectSettings.skyBox())
			{
				sky->render(rd, skyParameters);
			}

			computeProxyArrays(rd, camera);

			rd->setShadeMode(G3D::RenderDevice::SHADE_SMOOTH);
			rd->setDepthTest(G3D::RenderDevice::DEPTH_LEQUAL);
			rd->setAlphaTest(G3D::RenderDevice::ALPHA_GREATER, 0.1);
			rd->pushState();

			turnOnLights(rd, effectSettings.useAllLightsInUnshadowedPass());

			RenderBase::Mesh::beginRender(rd, true, false);

			if (!debugShadowVolumes)
			{
				int prevTriangleCount = rd->getTriangleCount();
				sendDiffuseProxyMeshGeometry(rd);
				unshadowedTriCount = rd->getTriangleCount() - prevTriangleCount;
			}

			RenderBase::Mesh::endRender(rd);

			rd->popState();

			if (effectSettings.stencilShadows())
			{
				rd->pushState();
				rd->disableDepthWrite();
				rd->setDepthTest(G3D::RenderDevice::DEPTH_LEQUAL);

				for (int i = 0; i < lighting->shadowedLightArray.size(); i++)
				{
					if (i > 0)
					{
						rd->clear(false, false, true);
					}

					const G3D::GLight& current = lighting->shadowedLightArray[i];

					if (effectSettings.alphaBlendShadowLights())
					{
						rd->setBlendFunc(
						    G3D::RenderDevice::BLEND_ONE, G3D::RenderDevice::BLEND_ONE, G3D::RenderDevice::BLENDEQ_ADD);
						rd->enableLighting();
						rd->setLight(0, current);
					}
					else
					{
						turnOnLights(rd, true);
					}

					int prevTriangleCount = rd->getTriangleCount();
					markStencilShadows(rd, camera, current);
					markShadowsTriCount += rd->getTriangleCount() - prevTriangleCount;

					if (!debugShadowVolumes)
					{
						rd->setStencilConstant(0);
						rd->setDepthTest(G3D::RenderDevice::DEPTH_LEQUAL);

						int prevTriCount = rd->getTriangleCount();

						rd->setPolygonOffset(0.0);
						rd->setStencilTest(G3D::RenderDevice::STENCIL_EQUAL);

						RenderBase::Mesh::beginRender(rd, true, false);
						sendDiffuseProxyMeshGeometry(rd);
						RenderBase::Mesh::endRender(rd);

						shadowedTriCount += rd->getTriangleCount() - prevTriCount;
					}
				}

				rd->popState();
			}
			else
			{
				renderStats.cpuShadow.tick();
				renderStats.cpuShadow.tock();
			}

			rd->pushState();

			RenderBase::Mesh::beginRender(rd, true, false);
			reflectionPass(rd);
			RenderBase::Mesh::endRender(rd);

			rd->popState();

			rd->pushState();

			turnOnLights(rd, true);
			RenderBase::Mesh::beginRender(rd, true, false);
			transparentPass(rd);
			RenderBase::Mesh::endRender(rd);

			rd->popState();

			if (sky.notNull() && effectSettings.skyBox())
			{
				sky->renderLensFlare(rd, skyParameters);
			}

			if (effectSettings.applyDepthBlur())
			{
				effectSettings.getDepthBlur()->apply(rd);
			}

			if (effectSettings.applyToneMap())
			{
				effectSettings.getToneMap()->endFrame(rd);
			}

			renderStats.cpuRenderTotal.tock();
			renderStats.pushPopCount = rd->debugNumPushStateCalls();

			int endTriangleCount = rd->getTriangleCount();

			renderStats.markShadowsTriangles = markShadowsTriCount;
			renderStats.totalTriangles = endTriangleCount - startTriangleCount;
			renderStats.shadowedLightTriangles = shadowedTriCount;
			renderStats.unshadowedTriangles = unshadowedTriCount;
			renderStats.majorGLStateChanges = rd->debugNumMajorOpenGLStateChanges();
			renderStats.minorGLStateChanges = rd->debugNumMinorOpenGLStateChanges();
			renderStats.majorStateChanges = rd->debugNumMajorStateChanges();
			renderStats.minorStateChanges = rd->debugNumMinorStateChanges();
		}

		bool SpecData::glLoaded = false;

		static float getShaderModel()
		{
			if ((G3D::GLCaps::supports_GL_ARB_fragment_shader() && G3D::GLCaps::supports_GL_ARB_vertex_shader()) ||
			    (G3D::GLCaps::supports_GL_ARB_shader_objects() && G3D::GLCaps::supports_GL_ARB_shading_language_100()))
				return 2.0f;

			if (G3D::GLCaps::supports("GL_ATI_fragment_shader") || G3D::GLCaps::supports("GL_NV_fragement_program"))
				return 2.0f;

			if (G3D::GLCaps::supports("GL_ATI_texture_env_combine3") || G3D::GLCaps::supports("GL_NV_texture_shader3"))
				return 1.4f;

			if (G3D::GLCaps::supports("GL_NV_register_combiners"))
				return 1.2f;

			return 1.0f;
		}

		// 00501400: KWSys-derived CPU cycle counter. The original body is inline asm (rdtsc around the delay call,
		// visible verbatim at 0050142d..00501445) inside SEH __try/__except (_except_handler3 frame).
		G3D::int64 GetCyclesDifference(DELAY_FUNC DelayFunction, unsigned uiParameter)
		{
			unsigned t0Hi, t0Lo;
			unsigned t1Hi, t1Lo;

			__try
			{
				__asm
				{
					rdtsc
					mov esi, eax
					mov edi, edx

					push uiParameter
					call DelayFunction

					pop ebx

					rdtsc
					mov t1Hi, edx
					mov t1Lo, eax
					mov t0Hi, edi
					mov t0Lo, esi
				}
			}
			__except (1)
			{
				return 0;
			}

			// The target multiplies t1Hi through _allmul (006a16d0) by 0x100000000 and shift-subtracts t0Hi.
			return ((G3D::int64)t1Hi * 0x100000000 + t1Lo) - (((G3D::int64)t0Hi << 32) + t0Lo);
		}

		void Delay(unsigned time)
		{
			LARGE_INTEGER Frequency, StartCounter, EndCounter;
			G3D::int64 x;

			if (!QueryPerformanceFrequency(&Frequency))
				return;

			x = Frequency.QuadPart / 1000 * time;

			QueryPerformanceCounter(&StartCounter);

			do
			{
				QueryPerformanceCounter(&EndCounter);
			} while (EndCounter.QuadPart - StartCounter.QuadPart < x);
		}

		void DelayOverhead(unsigned time)
		{
			LARGE_INTEGER Frequency, StartCounter, EndCounter;
			G3D::int64 x;

			if (!QueryPerformanceFrequency(&Frequency))
				return;

			x = Frequency.QuadPart / 1000 * time;

			QueryPerformanceCounter(&StartCounter);

			do
			{
				QueryPerformanceCounter(&EndCounter);
			} while (EndCounter.QuadPart - StartCounter.QuadPart == x);
		}

		std::string getCPUMake()
		{
			std::string cpu_name;
			if (G3D::RegistryUtil::readString(
			        "HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\ProcessorNameString",
			        cpu_name))
				return cpu_name;
			else
				return "?";
		}

		static int getCPUCount()
		{
			int count = 0;
			while (true)
			{
				std::string key =
				    G3D::format("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\%d", count);
				if (!G3D::RegistryUtil::keyExists(key))
					break;
				++count;
			}
			return count;
		}

		int getCPUSpeed()
		{
			G3D::int32 speed;

			if (G3D::RegistryUtil::readInt32(
			        "HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\~MHz", speed))
			{
				if (speed > 300)
					return speed;
			}

			unsigned repetitions = 2;
			unsigned mSecPerRepetition = 50;
			G3D::int64 total = 0;
			G3D::int64 overhead = 0;

			for (unsigned i = 0; i < repetitions; i++)
			{
				total += GetCyclesDifference(&Delay, mSecPerRepetition);
				overhead += GetCyclesDifference(&DelayOverhead, mSecPerRepetition);
			}

			total -= overhead;
			total /= repetitions;
			total /= mSecPerRepetition;
			total /= 1000;

			if (total < 100 || total > 50000)
				total = 1400;

			return (int)total;
		}

		std::string getMaxRes()
		{
			int width = GetSystemMetrics(SM_CXSCREEN);
			int height = GetSystemMetrics(SM_CYSCREEN);

			std::string w = boost::lexical_cast<std::string>(width);
			std::string h = boost::lexical_cast<std::string>(height);

			return w + "x" + h;
		}

		static int getTotalRAM()
		{
			MEMORYSTATUS memoryStatus;
			GlobalMemoryStatus(&memoryStatus);

			return memoryStatus.dwTotalPhys;
		}
	}

	namespace RenderBase
	{
		G3D::ReferenceCountedPointer<Mesh::Level> Mesh::dropShadowMesh() const
		{
			return shadowSurface.dropShadowGeometry;
		}
	}
}

#pragma float_control(precise, on, push)

namespace RBX
{
	namespace RenderNew
	{
		std::string stringify(double x)
		{
			std::ostringstream o;
			if (!(o << x))
				throw BadConversion("stringify(double)");
			return o.str();
		}

		int __fastcall nextPowerOfTwo(int n)
		{
			if (n < 2)
				return 2;
			int result = 1;
			while (result < n)
				result += result;
			return result;
		}
	}
}
#pragma float_control(pop)

#pragma float_control(precise, on, push)

__declspec(noinline) RenderStats::RenderStats() {}

int RenderStats::chunkCount = 0;
int RenderStats::aggregatedChunkCount = 0;
int RenderStats::aggregateChunkCount = 0;
#pragma float_control(pop)

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
#define NOMINMAX
#include "RenderLib/RenderSceneNew2008.h"
#include "OgreRbxNode/RbxSceneNode2008.h"
#include "OgreRbx/RbxEntity2008.h"
#include <OgreSceneManager.h>
#include <G3D/Vector4.h>
#include <GLG3D/ToneMap.h>
#include <memory>
#include <algorithm>
#include "OgreRbx/VisualEngine2008.h"
#include "util/Utilities.h"
#include <OgreLight.h>
#include <OgreLogManager.h>
#include <OgreAxisAlignedBox.h>
#include <OgreMaterialManager.h>
#include <OgreMeshManager.h>
#include <OgreTextureManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <OgreTextureUnitState.h>
#include <OgreTimer.h>
#include <OgreImage.h>
#include <OgreRoot.h>
#include <OgreRenderTarget.h>
#include <OgreCamera.h>
#include <OgreSphere.h>
#include <math.h>
#include "AppUnit67C_2008/RbxSubEntity2008.h"
#include "OgreRbx/RbxSubMesh2008.h"
#include "RenderLib/RenderSceneRender2008.h"
#include <GLG3D/RenderDevice.h>

namespace Ogre
{
	// 006784f0 (cdecl, hidden ColourValue result, one const G3D::Color4&; copies r, g, b, a). INFERRED name: the
	// registry has only func_006784f0; it sits just before VisualEngine's getVideoMemory 00678510 and the 2007
	ColourValue toColourValue(const G3D::Color4& color);
}

// Exact target 005058f0 takes two GLight references (pointer ABI) and is
// passed directly to G3D::Array<GLight>::sort by 007afce0.
bool __cdecl compareLights(const G3D::GLight& a, const G3D::GLight& b);

bool __cdecl compareLights(const G3D::GLight& a, const G3D::GLight& b)
{
	return a.color.average() * (1.2 - a.position.w) > b.color.average() * (1.2 - b.position.w);
}

namespace RBX
{
	namespace RenderNew
	{
		RenderScene::RenderScene() : entity(NULL), shadows(false), cameraDistance(G3D::inf()), debugShadowVolumes(false)
		{
			desiredLighting = lighting = G3D::Lighting::create();
			rootNode = NULL;

			// The clear colour goes through the out-of-line G3D Color4(const Vector4&) (Color4.cpp; call 007ab068 ->
			// 00476550, ret 4) into a named local, then the inline operator= copies it from the stack to +0x14.
			// (A Color4 copy ctor would be inline: G3D Color4.inl.)
			G3D::Color4 clearColor(G3D::Vector4(0.5f, 0.5f, 1.0f, 1.0f));
			colorClearValue = clearColor;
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

		void RenderScene::presetLighting(G3D::ReferenceCountedPointer<G3D::Sky> sky,
		    G3D::LightingParameters skyParameters, G3D::Color3 ambientTop, G3D::Color3 ambientBottom)
		{
			desiredSkyParameters = skyParameters;

			G3D::ReferenceCountedPointer<G3D::Lighting> lighting = G3D::Lighting::create();
			lighting->ambientTop = ambientTop;
			lighting->ambientBottom = ambientBottom;

			G3D::GLight sun = G3D::GLight::directional(skyParameters.lightDirection, skyParameters.lightColor * 0.9f);
			lighting->shadowedLightArray.append(sun);

			setLighting(lighting);
		}

		G3D::ReferenceCountedPointer<G3D::Lighting> EffectSettings::update(float shadingDetail, float meshDetail,
		    bool shadows, float cameraDistanceFromCharacters,
		    const G3D::ReferenceCountedPointer<G3D::Lighting>& desiredLighting,
		    const G3D::LightingParameters& desiredSkyParameters, G3D::LightingParameters& outSkyParameters)
		{
			int lightCount = desiredLighting->lightArray.size();
			int shadowLightCount = desiredLighting->shadowedLightArray.size();
			int numShadowLights = shadowLightCount >= 8 ? 8 : shadowLightCount;
			int maxLights = G3D::glGetInteger(0xd31) - 3;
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
			G3D::glGetInteger(0xd57);
			if (shadingDetail >= 10)
				_skyBox = true;
			_groundLOD = meshDetail * 0.01f;
			if (shadingDetail >= 30.0f)
				_hemisphereLighting = true;
			_LODShift = meshDetail * 0.02f - 1.0f;
			if (shadows && numShadowLights > 0)
			{
				_stencilShadows = true;
				numShadowLights = 1;
				if (numNonShadowLights == 0)
					_alphaBlendShadowLights = false;
			}
			lighting->shadowedLightArray.sort(compareLights);
			int excessShadowLights = lighting->shadowedLightArray.size() - numShadowLights;
			if (excessShadowLights > 0)
			{
				for (int i = 0; i < excessShadowLights; ++i)
					lighting->lightArray.append(
					    lighting->shadowedLightArray[lighting->shadowedLightArray.size() - excessShadowLights + i]);
				lighting->shadowedLightArray.resize(lighting->shadowedLightArray.size() - excessShadowLights, true);
			}
			lighting->lightArray.sort(compareLights);
			int excessLights = lighting->lightArray.size() - numNonShadowLights;
			if (excessLights > 0)
				lighting->lightArray.resize(lighting->lightArray.size() - excessLights, true);
			_useAllLightsInUnshadowedPass = _stencilShadows == false;
			for (int i = 0; i < lighting->lightArray.size(); ++i)
				lighting->lightArray[i].color *= 1.0f;
			for (int i = 0; i < lighting->shadowedLightArray.size(); ++i)
				lighting->shadowedLightArray[i].color *= 1.0f;
			if (_toneMap)
			{
				EffectSettings::getToneMap()->setEnabled(true);
				lighting = EffectSettings::getToneMap()->prepareLighting(lighting);
				outSkyParameters = EffectSettings::getToneMap()->prepareLightingParameters(desiredSkyParameters);
			}
			else
				outSkyParameters = desiredSkyParameters;
			return lighting;
		}

		G3D::ToneMap* EffectSettings::getToneMap()
		{
			static std::auto_ptr<G3D::ToneMap> toneMap(new G3D::ToneMap);
			return toneMap.get();
		}
	}
}

// 007aaa30
RBX::RenderNew::RenderScene::~RenderScene()
{
	if (rootNode)
	{
		rootNode->getCreator()->getRootSceneNode()->removeChild(rootNode->getName());
		delete rootNode;
	}
	delete entity;
}

namespace RBX
{
	namespace RenderNew
	{
		// 007a9d30 (thiscall, ret 8; called once from render 007ab2de as (engine, effectSettings +0x2f6)).
		// INFERRED name: the registry has only func_007a9d30; the 2007 client's same helper is
		// RenderLibNew/RenderScene.cpp RenderScene::FUN_0052c9b0(Ogre::VisualEngine*, bool) (shape source).
		// 2008 evidence: scene manager = engine +0x4; setAmbientLight(ambient +0x354, alpha 1); colour-shift
		// averages * 0.3333f (008749d4) of +0x344 (bottom) / +0x338 (top); brightness +0x350 clamped to
		// [0.05, 5]; per shadowed light (Lighting +0x4c / +0x50, GLight stride 0x50, colour +0x40) "rbxlight"
		// 008749c8 + StringConverter<int> 005bdef0, hasLight / getLight / createLight (SceneManager slots +0x8c /
		// +0x88 / +0x84), the log strings 008749b0 / 00874990, setCastShadows inline (+0xa4), RbxEntity bounds
		// (+0x27c, extent +0x294) radius * 0.8585f * 1.3f, setType(LT_POINT), setDiffuseColour / setPosition /
		// setSpecularColour; stale "rbxlight<n>" destroyed (slot +0x90); with one shadowed light the "rbxfl"
		// 00874980 fill light (0.4f 00832a18, 2000.0f 00874988, converter 006784f0); the trailing ambient average
		// (Color3::operator/ 00514c40) and the first light's position.xyz() (00514890) results are unused.
		// The second argument (EffectSettings::_useAllLightsInUnshadowedPass) is not read.
		// NEAR MISS (2446 B -> 2633 B against 2616 B). Kept: the address-compare specular block, the
		// create-first hasLight branch, the named specularScale copy. Rejected: r+g+b sum spelling (no change, /fp:fast
		// reorders), a named diffuseScale copy before the diffuse product (2585 B), `specular = specular * (0.5f/peak)`
		// (no change). Remaining: frame 0x118 vs 0x130 (the target has 0x18 more bytes of locals), the destroy loop is
		// rotated/duplicated in ours, setCastShadows is `cmp [+0x2f4],0; setne` (a non-bool source) and the colour-shift
		// sums load b, g, r.
		// 2620 B against 2616 B (frame 0x124 vs 0x130). Kept: the compared Color3 is a block-scope local in the
		// light loop and the ambient average a separate end-of-function local (2633 -> 2620 B, frame 0x118 -> 0x124); the
		// ambient average sums ambientTop + ambientBottom (the target adds bottom.g+top.g, bottom.b+top.b, top.r+bottom.r,
		// which the 2007 bottom + top spelling mirrors; that block now matches). Rejected: dropping /fp:fast from the unit
		// (motivated by the target's two separate fmul 0.8585f / 1.3f, ours folds them into one constant): 3143 B and nine
		// exact siblings lost. Remaining: the radius constant product is folded in ours, setCastShadows `cmp/setne`, the
		// colour-shift sums' operand order, and the stack-slot assignment (0xc bytes of locals still missing).
		void RenderScene::updateLights(Ogre::VisualEngine* engine, bool useAllLights)
		{
			Ogre::SceneManager* sceneManager = engine->sceneManager;
			float radius = 1000.0f;
			Ogre::Vector3 center(0.0f, 0.0f, 0.0f);

			sceneManager->setAmbientLight(Ogre::ColourValue(ambient.r, ambient.g, ambient.b));

			float bottomAverage = (colorShiftBottom.b + colorShiftBottom.g + colorShiftBottom.r) * 0.3333f;
			G3D::Color3 bottomShift(colorShiftBottom.r - bottomAverage, colorShiftBottom.g - bottomAverage,
			    colorShiftBottom.b - bottomAverage);
			float topAverage = (colorShiftTop.b + colorShiftTop.g + colorShiftTop.r) * 0.3333f;
			G3D::Color3 topShift(
			    colorShiftTop.r - topAverage, colorShiftTop.g - topAverage, colorShiftTop.b - topAverage);

			float lightBrightness = brightness;
			if (lightBrightness > 5.0f)
				lightBrightness = 5.0f;
			else if (lightBrightness < 0.05f)
				lightBrightness = 0.05f;

			int i;
			for (i = 0; i < lighting->shadowedLightArray.size(); i++)
			{
				const G3D::GLight& source = lighting->shadowedLightArray[i];
				std::string name = std::string("rbxlight") + StringConverter<int>::convertToString(i);

				Ogre::Light* light;
				if (!sceneManager->hasLight(name))
				{
					light = sceneManager->createLight(name);
					if (light)
						Ogre::LogManager::getSingleton().logMessage(std::string("RbxGfx: created light") + name);
					else
						Ogre::LogManager::getSingleton().logMessage(
						    std::string("RbxGfx : FAILED to create light") + name);
				}
				else
				{
					light = sceneManager->getLight(name);
				}
				light->setCastShadows(effectSettings.stencilShadows());

				if (entity)
				{
					// RbxEntity::mBounds (+0x27c), read directly (lea ecx, [entity+0x27c]); RenderScene is a friend of
					// Ogre::RbxEntity (OgreRbx/RbxEntity2008.h).
					const Ogre::AxisAlignedBox& box = entity->mBounds;
					if (!box.isNull())
					{
						Ogre::Vector3 size = box.getSize();
						float extent = size.x > size.y ? size.x : size.y;
						extent = size.z > extent ? size.z : extent;
						radius = extent * 0.8585f * 1.3f;
						Ogre::Vector3 boxCenter = box.getCenter();
						center.x = boxCenter.x;
						center.z = boxCenter.z;
						center.y = box.getMinimum().y;
					}
				}

				light->setType(Ogre::Light::LT_POINT);

				G3D::Color3 diffuse = source.color * lightBrightness * G3D::Color3(lightingTerm0);
				diffuse = diffuse + topShift * diffuse.length();
				light->setDiffuseColour(diffuse.r, diffuse.g, diffuse.b);
				light->setPosition(source.position.x * radius + center.x, source.position.y * radius + center.y,
				    source.position.z * radius + center.z);
				// 007aa19b..007aa22d: the target compares &lightingTerm1 (+0x36c) with the address of a stack Color3
				// (esp+0x118, the slot the trailing ambient average is written to after the loops); equal -> normalise the colour so its
				// largest component (std::max by reference) is at least 0.5, else scale by Color3(lightingTerm1).
				G3D::Color3 specular = source.color;
				// INFERRED: a never-written loop-scope Color3 whose address is compared below; the target's
				// compared slot (esp+0x118) is only written after the loops (by the trailing ambient average), which fits
				// a block-scope object sharing its slot with that later local. Function-scope spelling: 2633 B, this: 2620 B.
				G3D::Color3 specularTag;
				if (static_cast<const void*>(&lightingTerm1) == static_cast<const void*>(&specularTag))
				{
					float peak = std::max(specular.r, std::max(specular.g, specular.b));
					if (peak < 0.5f)
						specular *= 0.5f / peak;
				}
				else
				{
					G3D::Color3 specularScale(lightingTerm1);
					specular = specular * specularScale;
				}
				light->setSpecularColour(specular.r, specular.g, specular.b);
			}

			for (;; i++)
			{
				std::string name = std::string("rbxlight") + StringConverter<int>::convertToString(i);
				if (!sceneManager->hasLight(name))
					break;
				sceneManager->destroyLight(sceneManager->getLight(name));
			}

			if (lighting->shadowedLightArray.size() == 1)
			{
				const G3D::GLight& source = lighting->shadowedLightArray[0];
				int index = 0;
				std::string name = std::string("rbxlight") + StringConverter<int>::convertToString(index);
				Ogre::Light* light = sceneManager->getLight(name);

				Ogre::Vector3 position;
				if (light->getType() == Ogre::Light::LT_DIRECTIONAL)
					position = -light->getDirection() * 2000.0f;
				else
					position = light->getPosition();

				std::string fillName("rbxfl");
				Ogre::Light* fill;
				if (sceneManager->hasLight(fillName))
				{
					fill = sceneManager->getLight(fillName);
				}
				else
				{
					fill = sceneManager->createLight(fillName);
					fill->setCastShadows(false);
					fill->setType(Ogre::Light::LT_POINT);
				}
				fill->setPosition(center * 2.0f - position);

				G3D::Color3 fillColor =
				    source.color * lightBrightness * 0.4f * G3D::Color3(lightingTerm2) * G3D::Color3(lightingTerm4);
				fillColor = fillColor + bottomShift * fillColor.length();
				fill->setDiffuseColour(Ogre::toColourValue(G3D::Color4(fillColor, 1.0f)));
				G3D::Color3 fillSpecular = fillColor * G3D::Color3(lightingTerm3);
				fill->setSpecularColour(fillSpecular.r, fillSpecular.g, fillSpecular.b);
			}

			G3D::Color3 ambientAverage = (lighting->ambientTop + lighting->ambientBottom) / 2.0f;
			if (lighting->shadowedLightArray.size() > 0)
			{
				G3D::Vector3 direction = lighting->shadowedLightArray[0].position.xyz();
			}
		}
	}

	namespace LDraw2Lua
	{
		// 0055c4c0
		std::string originalAssetFolder();
	}
}

namespace
{
	// 0097f36c: the "m%d" (00874a68) Ogre material name counter (zero-initialised .bss). INFERRED name; the 2007
	int materialCounter;
}

namespace RBX
{
	namespace RenderNew
	{
		// INFERRED: stands for accessors whose original form is unknown. render() below is exact only with one more inline
		// call at these seven reads; plain fields and by-value getters change what the compiler inlines.
		template<class T> inline T& ref(T& field) { return field; }
		template<class T> inline const T& ref(const T& field) { return field; }

		using namespace Ogre;
		using namespace G3D;
		using RenderBase::Chunk;

		static __forceinline SubMesh* hardwareSubMesh(const MeshPtr& shared, RenderBase::Mesh::Level* level)
		{
			if (!level->dirty && level->vertexStart >= 0)
				return shared->getSubMesh((unsigned short)level->vertexStart);
			return 0;
		}

		static __forceinline ColourValue blendColour(const Color3& a, const Color3& b, const Color3& c)
		{
			return ColourValue(a.r, b.g, c.b);
		}

		static __forceinline void addReflectionPass(const MaterialPtr& ogreMaterial, Material::Level* level)
		{
			TexturePtr texture = Ogre::TextureManager::getSingleton().getByName("skysphmap");
			if (texture.isNull())
			{
				texture = Ogre::TextureManager::getSingleton().create("skysphmap", "General");
				Image image;
				std::string filename = LDraw2Lua::originalAssetFolder() + "Sky\\" + "skyspheremap.jpg";
				image.load(filename, "General");
				texture->loadImage(image);
			}
			Pass* pass = ogreMaterial->getTechnique(0)->createPass();
			float reflect = level->reflect();
			pass->setDiffuse(reflect, reflect, reflect, reflect * 0.8f);
			pass->setAmbient(reflect, reflect, reflect);
			pass->setSceneBlending(SBF_ONE, SBF_ONE_MINUS_SOURCE_ALPHA);
			TextureUnitState* unit = pass->createTextureUnitState();
			unit->setTextureName(texture->getName(), TEX_TYPE_2D);
			unit->setEnvironmentMap(true, TextureUnitState::ENV_CURVED);
		}

		static inline G3D::Vector3 objectSpacePoint(const CoordinateFrame& c, const CoordinateFrame& o)
		{
			float p[3];
			p[0] = o.translation.x - c.translation[0];
			p[1] = o.translation.y - c.translation[1];
			p[2] = o.translation.z - c.translation[2];
			return G3D::Vector3(c.rotation[0][0] * p[0] + c.rotation[1][0] * p[1] + c.rotation[2][0] * p[2],
			    c.rotation[0][1] * p[0] + c.rotation[1][1] * p[1] + c.rotation[2][1] * p[2],
			    c.rotation[0][2] * p[0] + c.rotation[1][2] * p[1] + c.rotation[2][2] * p[2]);
		}

		void RenderScene::render(G3D::RenderDevice* rd, const G3D::GCamera& pose)
		{
			VisualEngine* engine = reinterpret_cast<VisualEngine*>(rd);
			GeometryBuilder* builder = reinterpret_cast<GeometryBuilder*>(rd);
			Ogre::Camera* camera = engine->getCamera();
			CoordinateFrame frame = pose.getCoordinateFrame();
			bool shadows = effectSettings.stencilShadows();
			if (shadows)
			{
				ref(engine->sceneManager)->setShadowTechnique(SHADOWTYPE_STENCIL_MODULATIVE);
				ref(engine->sceneManager)->setShadowColour(ColourValue(
				    shadowColor.r, shadowColor.g, shadowColor.b));
			}
			else
				ref(engine->sceneManager)->setShadowTechnique(SHADOWTYPE_NONE);
			Ogre::Quaternion orientation;
			orientation.FromRotationMatrix(*reinterpret_cast<const Ogre::Matrix3*>(&frame.rotation));
			camera->setOrientation(orientation);
			camera->setPosition(frame.translation.x, frame.translation.y, frame.translation.z);
			engine->getCamera()->setNearClipDistance(-pose.getNearPlaneZ());
			engine->getCamera()->setFarClipDistance(-pose.getFarPlaneZ());
			engine->getCamera()->setFOVy(Radian((float)pose.getFieldOfView()));
			Timer timer;
			timer.reset();
			if (!rootNode)
			{
				rootNode = new RbxSceneNode(engine->getSceneManager(), "rbxroot");
				engine->getSceneManager()->getRootSceneNode()->addChild(rootNode);
			}
			updateLights(engine, effectSettings.useAllLightsInUnshadowedPass());
			bool special = engine->getUseLargeVertexBufferAdorn();
			if (material.isNull())
				material = MaterialManager::getSingleton().getByName("BaseWhite");
			if (mesh.isNull())
				mesh = MeshManager::getSingleton().createOrRetrieve("rbxdummymesh", "General").first;
			if (!entity && chunkArray.size() != 0)
			{
				entity = new RbxEntity;
				rootNode->attachObject(entity);
				entity->setMesh(mesh);
			}
			for (int i = 0; i < chunkArray.size(); ++i)
			{
				Chunk* c = chunkArray[i].pointer();
				if (c)
					c->getMesh();
			}
			if (RenderBase::Mesh::varDirty && chunkArray.size() != 0 && special)
			{
				RenderBase::Mesh::updateGeometry(builder);
				entity->setMesh(RenderBase::Mesh::sharedMesh);
				if (entity->getBounds().isNull())
					entity->mergeBounds(RenderBase::Mesh::sharedMesh->getBounds());
			}
			CoordinateFrame cameraFrame;
			pose.getCoordinateFrame(cameraFrame);
			for (int i = 0; i < chunkArray.size(); ++i)
			{
				Chunk* chunk = chunkArray[i].pointer();
				if (!chunk)
					continue;
				bool hasMesh = chunk->getMesh().notNull();
				bool hasMaterial = chunk->getMaterial().notNull();
				if (!hasMesh || !hasMaterial)
					continue;
				bool rejected = chunk->getMaterial()->detailLevel(0.0f) == 0;
				if (rejected)
					continue;
				G3D::ReferenceCountedPointer<RenderBase::Mesh> chunkMesh = chunk->getMesh();
				if (effectSettings.stencilShadows() && ref(chunkMesh->subMesh) == 0)
					chunkMesh->makeShadowSubMesh(builder);
				int lod = 0;
				if (ref(chunkMesh->levels.size()) == 2)
				{
					float depth = -objectSpacePoint(cameraFrame, chunk->cframe()).z;
					lod = depth < 80.0f ? 0 : 1;
				}
				RenderBase::Mesh::LevelRef geometry = chunkMesh->detailLevel((float)lod);
				bool boundsChanged = false;
				if (chunkMesh->getMeshKind() == 4 && !engine->getSupportDepthBias() && geometry->dirty)
				{
					RenderBase::Mesh::LevelRef base = chunkMesh->detailLevel(0.0f);
					if (base->primitive == G3D::RenderDevice::QUADS && base->indexArray.size() == 4)
					{
						unsigned* indices = base->indexArray.getCArray();
						const G3D::Vector3& normal = chunkMesh->getNormal(indices[0]);
						for (int j = 0; j < 4; ++j)
						{
							unsigned* idx = &base->indexArray[j];
							G3D::Vector3& p = const_cast<G3D::Vector3&>(chunkMesh->getVertex(*idx));
							p += normal * 0.06f;
						}
					}
				}
				if (!special)
				{
					if (geometry->dirty)
					{
						AxisAlignedBox box;
						geometry->makeSWSubMesh(engine, box);
						float radius = box.getHalfSize().length();
						rootNode
						    ->setSphere(geometry->subMesh, Ogre::Sphere(box.getCenter(), radius));
						boundsChanged = true;
					}
				}
				else if (geometry->dirty)
				{
					AxisAlignedBox box;
					geometry->makeHWSubMesh(builder, box);
					float radius = box.getHalfSize().length();
					rootNode
					    ->setSphere(hardwareSubMesh(RenderBase::Mesh::sharedMesh, geometry.pointer()), Ogre::Sphere(box.getCenter(), radius));
					boundsChanged = true;
				}
				bool materialCreated = false;
				Material::Level* level0 = dynamic_cast<Material::Level*>(&chunk->getMaterial()->getLevel(0));
				{
					if (level0 && level0->getOgreMaterial().isNull())
					{
						char name[8];
						_snprintf(name, 8, "m%d", materialCounter++);
						level0->getOgreMaterial() = MaterialManager::getSingleton().create(name, "General");
						for (int i = 0; i < (int)chunk->getMaterial()->levelCount(); ++i)
						{
							Material::Level* level = dynamic_cast<Material::Level*>(&chunk->getMaterial()->getLevel(i));
							if (level)
							{
								level->baseTexture(rd);
								Pass* pass = i == 0 ? level0->getOgreMaterial()->getTechnique(0)->getPass(0)
								                    : level0->getOgreMaterial()->getTechnique(0)->createPass();
								const Color3& color = level->color();
								pass->setDiffuse(color.r, color.g, color.b, 1.0f - level->transparent());
								pass->setAmbient(color.r, color.g, color.b);
								if (chunkMesh->getMeshKind() == 1 ||
								    chunkMesh->getMeshKind() == 2 || chunkMesh->getMeshKind() == 3)
								{
									pass->setSpecular(level->specular(), level->specular(), level->specular(), 1.0f);
									pass->setShininess(chunkMesh->getMeshKind() == 2 ? 40.0f : 18.0f);
								}
								else
								{
									pass->setSpecular(0.75f, 0.75f, 0.75f, 1.0f);
									pass->setShininess(10.0f);
								}
								pass->setDepthBias(chunk->polygonOffset * -16.0f, 0.0f);
								if (level->transparent() > 0.0f || chunkMesh->getMeshKind() == 4)
								{
									pass->setSceneBlending(SBF_SOURCE_ALPHA, SBF_ONE_MINUS_SOURCE_ALPHA);
									pass->setDepthWriteEnabled(false);
								}
								if (level->baseTexture().notNull())
								{
									TexturePtr texture = dynamic_cast<RenderNew::TextureProxy*>(level->baseTexture().pointer())->ogreTexture;
									if (!texture.isNull())
									{
										TextureUnitState* unit = pass->createTextureUnitState();
										unit->setColourOperation(LBO_MODULATE);
										unit->setTextureFiltering(FO_LINEAR, FO_LINEAR, FO_LINEAR);
										unit->setTextureAddressingMode(TextureUnitState::TAM_WRAP,
										    TextureUnitState::TAM_WRAP,
										    TextureUnitState::TAM_WRAP);
										unit->setTextureBorderColour(
										    blendColour(level->color(), level->color(), level->color()));
										unit->setTextureName(texture->getName(), TEX_TYPE_2D);
									}
									bool loaded = !texture.isNull() && texture->hasAlpha();
									if (level->transparent() <= 0.0f && loaded && geometry->primitive == G3D::RenderDevice::TRIANGLES)
									{
										pass->setSceneBlending(SBT_REPLACE);
										pass->setDepthWriteEnabled(true);
										pass->setAlphaRejectSettings(CMPF_GREATER_EQUAL, 1);
									}
								}
							}
						}
						if (level0->reflect() > 0.0f)
							addReflectionPass(level0->getOgreMaterial(), level0);
						materialCreated = true;
					}
				}
				if (!chunk->subEntity)
				{
					SubMesh* selected;
					RbxSubEntity* sub;
					if (special)
					{
						if (!hardwareSubMesh(RenderBase::Mesh::sharedMesh, geometry.pointer()))
							goto fail;
						selected = hardwareSubMesh(RenderBase::Mesh::sharedMesh, geometry.pointer());
						sub = static_cast<Ogre::RbxSubEntity*>(entity->createSubEntity(selected, lod));
						sub->setCastShadows(false);
					}
					else
					{
						if (!geometry->subMesh)
						{
						fail:
							throw std::exception("Please restart ROBLOX, if you changed your settings but have not restarted");
						}
						selected = geometry->subMesh;
						sub = static_cast<Ogre::RbxSubEntity*>(entity->createSubEntity(selected, lod));
					}
					sub->setCustomValue(chunk->getSortValue());
					sub->setShadowSubMesh(ref(chunkMesh->subMesh));
					if (ref(chunkMesh->subMesh) == 0 && chunkMesh->getMeshKind() == 1)
						sub->setCastShadows(false);
					if (chunkMesh->getMeshKind() == 4)
						sub->setCastShadows(false);
					chunk->subEntity = sub;
					chunk->entity = entity;
					{
						const G3D::Vector3& pos = chunk->cframe().translation;
						AxisAlignedBox bounds = entity->getBounds();
						if (std::fabs(pos.x) < 10000.0f && std::fabs(pos.y) < 10000.0f && std::fabs(pos.z) < 10000.0f)
						{
							if (selected != geometry->subMesh)
							{
								const Ogre::Sphere& sphere = rootNode->getSphere(selected);
								float radius = sphere.getRadius();
								const G3D::Vector3& position = chunk->cframe().translation;
								AxisAlignedBox merged = entity->getBounds();
								const Ogre::Vector3& p = *reinterpret_cast<const Ogre::Vector3*>(&position);
								Ogre::Vector3 lo = p + sphere.getCenter() - radius;
Ogre::Vector3 hi = Ogre::Vector3(sphere.getCenter().x + p.x, sphere.getCenter().y + p.y, sphere.getCenter().z + p.z) + radius;
AxisAlignedBox box(lo, hi);
								merged.merge(box);
								entity->mergeBounds(merged);
							}
							else
							{
								RbxSubMesh* sub = geometry->subMesh;
								AxisAlignedBox box(
								    Ogre::Vector3(pos.x + sub->getBounds().getMinimum().x, pos.y + sub->getBounds().getMinimum().y,
								        pos.z + sub->getBounds().getMinimum().z),
								    Ogre::Vector3(pos.x + sub->getBounds().getMaximum().x, pos.y + sub->getBounds().getMaximum().y,
								        pos.z + sub->getBounds().getMaximum().z));
								bounds.merge(box);
								entity->mergeBounds(bounds);
							}
						}
					}
				}
				else if (boundsChanged || !chunk->subEntity->getSubMesh(lod))
				{
					if (special)
					{
						if (hardwareSubMesh(RenderBase::Mesh::sharedMesh, geometry.pointer()))
							chunk->subEntity->setSubMesh(lod, hardwareSubMesh(RenderBase::Mesh::sharedMesh, geometry.pointer()));
					}
					else
					{
						SubMesh* lodMesh = geometry->subMesh;
						if (lodMesh)
							chunk->subEntity->setSubMesh(lod, lodMesh);
					}
				}
				chunk->subEntity->setLod(lod);
				chunk->subEntity->setCustomValue(chunk->getSortValue());
				RbxSubEntity* sub = chunk->subEntity;
				if (level0 &&
				    (materialCreated || sub->getMaterial().getPointer() == material.getPointer()))
				{
					Ogre::Material* mat = level0->getOgreMaterial().getPointer();
					if (mat)
						sub->setMaterialName(mat->getName());
				}
				const G3D::Matrix3& rot = chunk->cframe().rotation;
				Ogre::Quaternion q;
				q.FromRotationMatrix(*reinterpret_cast<const Ogre::Matrix3*>(&rot));
				const G3D::Vector3& p = chunk->cframe().translation;
				Ogre::Matrix4 transform;
				transform.makeTransform(Ogre::Vector3(p.x, p.y, p.z), Ogre::Vector3(1, 1, 1), q);
				chunk->subEntity->setTransform(transform);
			}
			if (special && RenderBase::Mesh::varDirty)
			{
				RenderBase::Mesh::updateGeometry(builder);
				if (entity)
					entity->setMesh(RenderBase::Mesh::sharedMesh);
			}
			timer.getMicroseconds();
			timer.reset();
			if (entity)
			{
				entity->func_0067c510(&engine->getFrameHistory());
				entity->setCameraNotified(false);
				entity->func_0067c6a0(true);
				if (effectSettings.stencilShadows())
				{
					entity->setLodBudget(15.0f);
					entity->setMinimumLod(600);
				}
				else
				{
					entity->setLodBudget(20.0f);
					entity->setMinimumLod(650);
				}
			}
			if (Ogre::sRoot->_fireFrameStarted())
			{
				engine->getRenderTarget()->update();
				Ogre::sRoot->_fireFrameEnded();
				timer.getMicroseconds();
			}
		}
	}

	// 007ab0a0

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
			for (int p = 0; p < chunkArray.size(); p++)
			{
				RenderBase::Chunk* chunk = chunkArray[p].getPointer();

				if (chunk == NULL)
				{
					continue;
				}

				bool hasMesh = chunk->getMesh().notNull();
				bool hasMaterial = chunk->getMaterial().notNull();

				if (!hasMesh || !hasMaterial)
				{
					continue;
				}

				const G3D::CoordinateFrame& cframe = chunk->cframe();
				// the original inlines pointToObjectSpace down to z (accumulated z-term first)
				float p0 = cframe.translation.x - cameraCFrame.translation.x;
				float p1 = cframe.translation.y - cameraCFrame.translation.y;
				float p2 = cframe.translation.z - cameraCFrame.translation.z;
				G3D::Vector3 cspace;
				cspace.z = cameraCFrame.rotation[2][2] * p2 + cameraCFrame.rotation[1][2] * p1 +
				           cameraCFrame.rotation[0][2] * p0;

				bool farCulled = cspace.z + chunk->radius < farZ && chunk->cullable();
				bool nearCulled = cspace.z - chunk->radius > nearZ;
				bool shadowFarCulled = cspace.z + chunk->radius < farZ * 1.2f && chunk->cullable();

				if (chunk->castsShadows() && !shadowFarCulled && !chunk->getMaterial()->veryTransparent())
				{
					if (chunk->cachesShadows())
					{
						shadowCachingChunkArray.append(chunkArray[p]);
					}
					else
					{
						G3D::Array<RenderSurface>& sa = shadowProxyArray;
						sa.resize(sa.size() + 1, false);

						RenderSurface& shadowProxy = sa.last();
						shadowProxy.material = NULL;
						shadowProxy.cframe = cframe;
						shadowProxy.mesh = chunk->getMesh()->dropShadowMesh().getPointer();
						shadowProxy.fullMesh = chunk->getMesh();
					}
				}

				if (!farCulled && !nearCulled)
				{
					for (int level = 0; level < (int)chunk->getMaterial()->levelCount(); ++level)
					{
						if (chunk->getMaterial()->getLevel(level).isEmptyLevel())
						{
							continue;
						}

						RenderSurface proxy;
						proxy.cframe = cframe;
						proxy.polygonOffset = chunk->polygonOffset;
						proxy.z = cspace.z - chunk->polygonOffset;
						proxy.fullMesh = chunk->getMesh();
						proxy.material = &chunk->getMaterial()->getLevel(level);

						if (proxy.material != NULL)
						{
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

	namespace RenderBase
	{
		RenderSceneBase::RenderSceneBase()
		    : colorClearValue(0.5f, 0.5f, 1.0f, 1.0f),
		      shadingQuality(-1.0f),
		      meshDetail(-1.0f)
		{
		}

		void RenderSceneBase::presetLighting(G3D::ReferenceCountedPointer<G3D::Sky> sky,
		    G3D::LightingParameters skyParameters, G3D::Color3 ambientTop, G3D::Color3 ambientBottom)
		{
			throw std::exception("shouldn't be here");
		}
	}

	namespace Render
	{
#pragma auto_inline(off)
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

#pragma auto_inline(on)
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

		void RenderScene::renderShadowVolumeGeometry(
		    G3D::RenderDevice* rd, const G3D::GLight& light, bool caps, float shadowVertexDistance)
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

		void RenderScene::computeShadowVolumeGeometry(G3D::Array<int>& indexArray,
		    G3D::Array<G3D::Vector3>& shadowVertex, const G3D::GLight& light, bool generateLightCap,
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
				proxy.fullMesh->computeDirectionalShadowVolume(
				    proxy.cframe, worldLight, indexArray, shadowVertex, generateLightCap);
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

		void RenderScene::markStencilShadows(
		    G3D::RenderDevice* rd, const G3D::GCamera& camera, const G3D::GLight& light)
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

		RenderScene::RenderScene() : shadows(false), cameraDistance(G3D::inf()), debugShadowVolumes(false)
		{
			desiredLighting = lighting = G3D::Lighting::create();
		}

		RenderScene::~RenderScene() {}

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

		void RenderScene::presetLighting(G3D::ReferenceCountedPointer<G3D::Sky> sky,
		    G3D::LightingParameters skyParameters, G3D::Color3 ambientTop, G3D::Color3 ambientBottom)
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
template class std::pair<RBX::Render::RenderSurface**, RBX::Render::RenderSurface**>;
template void G3D::Array<RBX::Render::RenderSurface>::resize(int, bool);
