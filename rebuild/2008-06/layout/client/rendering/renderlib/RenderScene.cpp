// RenderScene.cpp
// G3D/Ogre render scene pipeline, lighting, and G3D adorn primitives.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "OgreRbx/OgreAxisAlignedBox.h"
#include "util/Sound.h"
#include "RenderLib/RenderSpecData.h"
#include <G3D/RegistryUtil.h>
#include <GLG3D/DXCaps.h>
#include "RenderLib/TextureProxy.h"
#include "RenderLib/RenderSceneNew.h"
#include "OgreRbx/RbxSceneNode.h"
#include "OgreRbx/RbxEntity.h"
#include "OgreRbx/VisualEngine.h"
#include <OgreLogManager.h>
#include <OgreMaterialManager.h>
#include <OgreMeshManager.h>
#include <OgreRoot.h>
#include <OgreRenderTarget.h>
#include "OgreRbx/RbxSubEntity.h"
#include "OgreRbx/RbxSubMesh.h"

namespace RBX
{
	namespace Soundscape
	{
		// Moves the sound service's heartbeat and stats to the new provider and restarts audio.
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

	namespace RenderBase
	{
		// Returns a mesh vertex, throwing if the index is out of range.
		const G3D::Vector3& Mesh::getVertex(int index) const
		{
			if (index < 0 || index >= visibleGeometry.vertexArray.size())
				throw std::exception("RBX Mesh::getVertex() index out of range");
			return visibleGeometry.vertexArray[index];
		}

		// Returns a mesh normal, throwing if the index is out of range.
		const G3D::Vector3& Mesh::getNormal(int index) const
		{
			if (index < 0 || index >= visibleGeometry.normalArray.size())
				throw std::exception("RBX Mesh::getNormal() index out of range");
			return visibleGeometry.normalArray[index];
		}
	}

	namespace Render
	{
		// Empties all per-frame draw lists.
		void RenderScene::clearProxyArrays()
		{
			diffuseProxyArray.resize(0, false);
			shadowProxyArray.resize(0, false);
			reflectProxyArray.resize(0, false);
			transparentProxyArray.resize(0, false);
			proxyArray.resize(0, false);
			shadowCachingChunkArray.resize(0, false);
		}

		// Enables the scene's lights and ambient colour on the render device.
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

		// Gathers render proxies for the camera, sorts them into passes and records timing.
		void RenderScene::computeProxyArrays(G3D::RenderDevice* rd, const G3D::GCamera& camera)
		{
			renderStats.computeProxyArrays.tick();

			clearProxyArrays();
			allocateProxies(rd, camera);
			classifyProxies();

			renderStats.sort.tick();

			sortByMaterialAndDepth(diffuseProxyArray);
			sortByMaterial(reflectProxyArray);
			sortByDepth(transparentProxyArray);

			renderStats.sort.tock();
			renderStats.computeProxyArrays.tock();

			renderStats.diffuseProxyCount = diffuseProxyArray.size();
		}

		// Renders the whole frame, including shadow passes and effects, and records stats.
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

		// Estimates the supported shader model from OpenGL extensions.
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

		// KWSys-derived CPU cycle counter.
		// INFERRED: inline asm (rdtsc around the delay call) inside __try/__except.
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

			// INFERRED: t1Hi is multiplied but t0Hi is shifted.
			return ((G3D::int64)t1Hi * 0x100000000 + t1Lo) - (((G3D::int64)t0Hi << 32) + t0Lo);
		}

		// Busy-waits for a number of milliseconds using the performance counter.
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

		// A copy of the busy-wait used to measure the timing loop's own cost.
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

		// Returns the processor name from the registry.
		static std::string getCPUMake()
		{
			std::string cpu_name;
			if (G3D::RegistryUtil::readString(
			        "HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\ProcessorNameString",
			        cpu_name))
				return cpu_name;
			else
				return "?";
		}

		// Counts processors by enumerating registry keys.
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

		// Returns CPU speed in MHz from the registry, or measures it with the cycle counter.
		static int getCPUSpeed()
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

			return static_cast<int>(total);
		}

		// Returns the screen resolution as "WIDTHxHEIGHT".
		static std::string getMaxRes()
		{
			int width = GetSystemMetrics(SM_CXSCREEN);
			int height = GetSystemMetrics(SM_CYSCREEN);

			std::string w = boost::lexical_cast<std::string>(width);
			std::string h = boost::lexical_cast<std::string>(height);

			return w + "x" + h;
		}

		// Returns total physical memory in bytes.
		static int getTotalRAM()
		{
			MEMORYSTATUS memoryStatus;
			GlobalMemoryStatus(&memoryStatus);

			return memoryStatus.dwTotalPhys;
		}

		// Reads the graphics card, processor, memory and screen details.
		SpecData::SpecData()
		    : shaderModel(glLoaded ? getShaderModel() : 0.0f),
		      videoMemory(G3D::DXCaps::videoMemorySize() / (1 << 20)),
		      glVendor(glLoaded ? G3D::GLCaps::vendor() : "?"),
		      gfxcard(glLoaded ? G3D::GLCaps::renderer() : "?"),
		      CPUSpeed(getCPUSpeed()),
		      cpuCount(getCPUCount()),
		      cpu(getCPUMake()),
		      ram(getTotalRAM() / (1 << 20)),
		      resolution(getMaxRes())
		{
		}
	}

	namespace RenderBase
	{
		G3D::ReferenceCountedPointer<Mesh::Level> Mesh::dropShadowMesh() const
		{
			return shadowSurface.dropShadowGeometry;
		}
	}

	namespace RenderNew
	{
		// Converts a double to a string, throwing on failure.
		std::string stringify(double x)
		{
			std::ostringstream o;
			if (!(o << x))
				throw BadConversion("stringify(double)");
			return o.str();
		}

		// Rounds up to a power of two, at least 2.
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

__declspec(noinline) RenderStats::RenderStats() {}

int RenderStats::chunkCount = 0;
int RenderStats::aggregatedChunkCount = 0;
int RenderStats::aggregateChunkCount = 0;

namespace Ogre
{
	// INFERRED name: converts a G3D::Color4 to a ColourValue.
	ColourValue toColourValue(const G3D::Color4& color);
}

// Orders lights brightest first, favouring directional ones over point lights.
bool __cdecl compareLights(const G3D::GLight& a, const G3D::GLight& b)
{
	return a.color.average() * (1.2 - a.position.w) > b.color.average() * (1.2 - b.position.w);
}

namespace RBX
{
	namespace RenderNew
	{
		// Creates an empty scene with default lighting and a sky-blue clear colour.
		RenderScene::RenderScene() : entity(NULL), shadows(false), cameraDistance(G3D::inf()), debugShadowVolumes(false)
		{
			desiredLighting = lighting = G3D::Lighting::create();
			rootNode = NULL;

			G3D::Color4 clearColor(G3D::Vector4(0.5f, 0.5f, 1.0f, 1.0f));
			colorClearValue = clearColor;
		}

		// Updates quality settings and recomputes lighting if anything changed.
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

		// Sets the desired lighting and applies the current quality limits.
		void RenderScene::setLighting(const G3D::ReferenceCountedPointer<G3D::Lighting>& L)
		{
			desiredLighting = L;
			lighting = effectSettings.update(shadingQuality, meshDetail, shadows, cameraDistance, desiredLighting,
			    desiredSkyParameters, skyParameters);
		}

		// Builds lighting from sky parameters and ambient colours.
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

		// Trims lights and picks ground detail, shadows and skybox for the current quality level.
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
			_useAllLightsInUnshadowedPass = !_stencilShadows;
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

	// Removes and destroys the scene's Ogre node and entity.
	RenderNew::RenderScene::~RenderScene()
	{
		if (rootNode)
		{
			rootNode->getCreator()->getRootSceneNode()->removeChild(rootNode->getName());
			delete rootNode;
		}
		delete entity;
	}

	namespace RenderNew
	{
		static inline float maxOf(float a, float b)
		{
			return a > b ? a : b;
		}

		// Average of the three channels, summed blue first.
		static inline float channelAverage(const G3D::Color3& colour)
		{
			return (colour.b + colour.g + colour.r) * 0.3333f;
		}

		// Sets the ambient light and directional lights from the current lighting settings.
		void RenderScene::updateLights(Ogre::VisualEngine* engine, bool useAllLights)
		{
			Ogre::SceneManager* sceneManager = engine->sceneManager;
			float radius = 1000.0f;
			Ogre::Vector3 center(0.0f, 0.0f, 0.0f);

			sceneManager->setAmbientLight(Ogre::ColourValue(ambient.r, ambient.g, ambient.b));

			float bottomAverage = channelAverage(colorShiftBottom);
			G3D::Color3 bottomShift(colorShiftBottom.r - bottomAverage, colorShiftBottom.g - bottomAverage,
			    colorShiftBottom.b - bottomAverage);
			float topAverage = channelAverage(colorShiftTop);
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
				light->setCastShadows(effectSettings.stencilShadows() != 0);

				if (entity)
				{
					const Ogre::AxisAlignedBox& box = entity->mBounds;
					if (!box.isNull())
					{
						Ogre::Vector3 size = box.getSize();
						radius = maxOf(size.z, maxOf(size.x, size.y)) * 0.8585f;
						radius *= 1.3f;
						center = box.getCenter();
						center.y = box.getMinimum().y;
					}
				}

				light->setType(Ogre::Light::LT_POINT);

				G3D::Color3 mainFactor(lightingTerm0);
				G3D::Color3 diffuse = source.color;
				diffuse = diffuse * lightBrightness * mainFactor;
				float length = diffuse.length();
				diffuse += topShift * length;
				light->setDiffuseColour(diffuse.r, diffuse.g, diffuse.b);
				light->setPosition(source.position.x * radius + center.x, source.position.y * radius + center.y,
				    source.position.z * radius + center.z);
				// Normalise the colour so its largest component is 1.
				G3D::Color3 specular = source.color;
				// Both sides convert to const float*, so this compares two addresses and is never true.
				if (lightingTerm1 == G3D::Color3())
				{
					float peak = std::max(specular.r, std::max(specular.g, specular.b));
					if (peak < 0.5f)
					{
						float scale = 0.5f / peak;
						specular *= scale;
					}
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
				Ogre::Vector3 fillPosition = center * 2.0f - position;
				fill->setPosition(fillPosition);

				G3D::Color3 fillColor;
				{
					G3D::Color3 baseColor = source.color;
					baseColor = baseColor * lightBrightness;
					G3D::Color3 scaleFactor(lightingTerm4);
					G3D::Color3 diffuseFactor(lightingTerm2);
					fillColor = baseColor * 0.4f * diffuseFactor * scaleFactor;
				}
				float length = fillColor.length();
				fillColor += bottomShift * length;
				fill->setDiffuseColour(Ogre::toColourValue(fillColor));
				{
					G3D::Color3 specularFactor(lightingTerm3);
					G3D::Color3 fillSpecular = fillColor * specularFactor;
					fill->setSpecularColour(fillSpecular.r, fillSpecular.g, fillSpecular.b);
				}
			}

			// Leftover of the original: none of these values is used.
			{
				G3D::Color3 ambientAverage = (lighting->ambientTop + lighting->ambientBottom) / 2.0f;
				int lightTotal = lighting->shadowedLightArray.size() * 2;
				if (lighting->shadowedLightArray.size() > 0)
				{
					G3D::Vector3 direction = lighting->shadowedLightArray[0].position.xyz();
				}
			}
		}
	}
}

namespace
{
	// Numbers the "m%d" Ogre material names.
	int materialCounter;
}

namespace RBX
{
	namespace RenderNew
	{
		// INFERRED: stands for accessors whose original form is unknown. render() below needs one more inline call at
		// these reads; plain fields and by-value getters change what the compiler inlines.
		template <class T>
		inline T& ref(T& field)
		{
			return field;
		}
		template <class T>
		inline const T& ref(const T& field)
		{
			return field;
		}

		using namespace Ogre;
		using namespace G3D;
		using RenderBase::Chunk;

		// Returns the level's existing hardware sub-mesh, or null if it needs rebuilding.
		static SubMesh* hardwareSubMesh(const MeshPtr& shared, RenderBase::Mesh::Level* level)
		{
			if (!level->dirty && level->vertexStart >= 0)
				return shared->getSubMesh(static_cast<unsigned short>(level->vertexStart));
			return 0;
		}

		static ColourValue blendColour(const Color3& a, const Color3& b, const Color3& c)
		{
			return ColourValue(a.r, b.g, c.b);
		}

		// RenderBase::Mesh::getMeshKind() values, as stored by the mesh builders.
		enum
		{
			BrickMeshKind = 1,
			SphereMeshKind = 2,
			CylinderMeshKind = 3,
			FaceMeshKind = 4 // set in rbxview/Part.cpp
		};

		// Adds a sphere-map reflection texture pass to a material.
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

		// Transforms a world position into a frame's object space.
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

		// Renders the scene through Ogre, setting up shadows, sky, materials and chunk geometry.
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
				ref(engine->sceneManager)->setShadowColour(ColourValue(shadowColor.r, shadowColor.g, shadowColor.b));
			}
			else
				ref(engine->sceneManager)->setShadowTechnique(SHADOWTYPE_NONE);
			Ogre::Quaternion orientation;
			orientation.FromRotationMatrix(*reinterpret_cast<const Ogre::Matrix3*>(&frame.rotation));
			camera->setOrientation(orientation);
			camera->setPosition(frame.translation.x, frame.translation.y, frame.translation.z);
			engine->getCamera()->setNearClipDistance(-pose.getNearPlaneZ());
			engine->getCamera()->setFarClipDistance(-pose.getFarPlaneZ());
			engine->getCamera()->setFOVy(Radian(static_cast<float>(pose.getFieldOfView())));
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
				RenderBase::Mesh::LevelRef geometry = chunkMesh->detailLevel(static_cast<float>(lod));
				bool boundsChanged = false;
				if (chunkMesh->getMeshKind() == FaceMeshKind && !engine->getSupportDepthBias() && geometry->dirty)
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
						rootNode->setSphere(geometry->subMesh, Ogre::Sphere(box.getCenter(), radius));
						boundsChanged = true;
					}
				}
				else if (geometry->dirty)
				{
					AxisAlignedBox box;
					geometry->makeHWSubMesh(builder, box);
					float radius = box.getHalfSize().length();
					rootNode->setSphere(hardwareSubMesh(RenderBase::Mesh::sharedMesh, geometry.pointer()),
					    Ogre::Sphere(box.getCenter(), radius));
					boundsChanged = true;
				}
				bool materialCreated = false;
				Material::Level* level0 = dynamic_cast<Material::Level*>(&chunk->getMaterial()->getLevel(0));
				if (level0 && level0->getOgreMaterial().isNull())
				{
					char name[8];
					_snprintf(name, 8, "m%d", materialCounter++);
					level0->getOgreMaterial() = MaterialManager::getSingleton().create(name, "General");
					for (int i = 0; i < static_cast<int>(chunk->getMaterial()->levelCount()); ++i)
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
							if (chunkMesh->getMeshKind() == BrickMeshKind || chunkMesh->getMeshKind() == SphereMeshKind ||
							    chunkMesh->getMeshKind() == CylinderMeshKind)
							{
								pass->setSpecular(level->specular(), level->specular(), level->specular(), 1.0f);
								pass->setShininess(chunkMesh->getMeshKind() == SphereMeshKind ? 40.0f : 18.0f);
							}
							else
							{
								pass->setSpecular(0.75f, 0.75f, 0.75f, 1.0f);
								pass->setShininess(10.0f);
							}
							pass->setDepthBias(chunk->polygonOffset * -16.0f, 0.0f);
							if (level->transparent() > 0.0f || chunkMesh->getMeshKind() == FaceMeshKind)
							{
								pass->setSceneBlending(SBF_SOURCE_ALPHA, SBF_ONE_MINUS_SOURCE_ALPHA);
								pass->setDepthWriteEnabled(false);
							}
							if (level->baseTexture().notNull())
							{
								TexturePtr texture =
								    dynamic_cast<RenderNew::TextureProxy*>(level->baseTexture().pointer())
								        ->ogreTexture;
								if (!texture.isNull())
								{
									TextureUnitState* unit = pass->createTextureUnitState();
									unit->setColourOperation(LBO_MODULATE);
									unit->setTextureFiltering(FO_LINEAR, FO_LINEAR, FO_LINEAR);
									unit->setTextureAddressingMode(TextureUnitState::TAM_WRAP,
									    TextureUnitState::TAM_WRAP, TextureUnitState::TAM_WRAP);
									unit->setTextureBorderColour(
									    blendColour(level->color(), level->color(), level->color()));
									unit->setTextureName(texture->getName(), TEX_TYPE_2D);
								}
								bool loaded = !texture.isNull() && texture->hasAlpha();
								if (level->transparent() <= 0.0f && loaded &&
								    geometry->primitive == G3D::RenderDevice::TRIANGLES)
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
							throw std::exception(
							    "Please restart ROBLOX, if you changed your settings but have not restarted");
						}
						selected = geometry->subMesh;
						sub = static_cast<Ogre::RbxSubEntity*>(entity->createSubEntity(selected, lod));
					}
					sub->setCustomValue(chunk->getSortValue());
					sub->setShadowSubMesh(ref(chunkMesh->subMesh));
					if (ref(chunkMesh->subMesh) == 0 && chunkMesh->getMeshKind() == BrickMeshKind)
						sub->setCastShadows(false);
					if (chunkMesh->getMeshKind() == FaceMeshKind)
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
								Ogre::Vector3 hi = Ogre::Vector3(sphere.getCenter().x + p.x, sphere.getCenter().y + p.y,
								                       sphere.getCenter().z + p.z) +
								    radius;
								AxisAlignedBox box(lo, hi);
								merged.merge(box);
								entity->mergeBounds(merged);
							}
							else
							{
								RbxSubMesh* sub = geometry->subMesh;
								AxisAlignedBox box(Ogre::Vector3(pos.x + sub->getBounds().getMinimum().x,
								                       pos.y + sub->getBounds().getMinimum().y,
								                       pos.z + sub->getBounds().getMinimum().z),
								    Ogre::Vector3(pos.x + sub->getBounds().getMaximum().x,
								        pos.y + sub->getBounds().getMaximum().y,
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
							chunk->subEntity->setSubMesh(
							    lod, hardwareSubMesh(RenderBase::Mesh::sharedMesh, geometry.pointer()));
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
				if (level0 && (materialCreated || sub->getMaterial().getPointer() == material.getPointer()))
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
				entity->setFrameHistory(&engine->getFrameHistory());
				entity->setCameraNotified(false);
				entity->setSubEntitiesVisible(true);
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

	namespace Render
	{
		static float detailLevelOf(float x, float lo, float hi)
		{
			return G3D::clamp(1.0f - (x - lo) / (hi - lo), 0.0f, 1.0f);
		}

		// Culls chunks against the view distance and builds the frame's draw proxies.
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
				// Camera-space depth of the chunk.
				float dx = cframe.translation.x - cameraCFrame.translation.x;
				float dy = cframe.translation.y - cameraCFrame.translation.y;
				float dz = cframe.translation.z - cameraCFrame.translation.z;
				G3D::Vector3 cspace;
				cspace.z = cameraCFrame.rotation[2][2] * dz + cameraCFrame.rotation[1][2] * dy +
				    cameraCFrame.rotation[0][2] * dx;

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
					for (int level = 0; level < static_cast<int>(chunk->getMaterial()->levelCount()); ++level)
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
		    : colorClearValue(0.5f, 0.5f, 1.0f, 1.0f), shadingQuality(-1.0f), meshDetail(-1.0f)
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
		// Draws the opaque proxies.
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

		// Draws transparent proxies with blending and no depth writes.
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

		// Draws an additive cube-map reflection pass over reflective surfaces.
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

		// Sorts proxies into diffuse, shadow, reflective and transparent lists.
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

		// Draws the precomputed and per-chunk shadow volume geometry.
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

		// Builds shadow volumes for shadow-casting proxies, extruded away from the light.
		void RenderScene::computeShadowVolumeGeometry(G3D::Array<int>& indexArray,
		    G3D::Array<G3D::Vector3>& shadowVertex, const G3D::GLight& light, bool generateLightCap,
		    float shadowVertexDistance) const
		{
			renderStats.cpuShadow.tick();

			shadowVertex.resize(0, false);
			indexArray.resize(0, false);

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

		// Uploads shadow vertices, growing the vertex buffer when needed.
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

		// Writes shadow volumes into the stencil buffer for one light.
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

		RenderScene::RenderScene() : shadows(false), cameraDistance(G3D::inf()), debugShadowVolumes(false)
		{
			desiredLighting = lighting = G3D::Lighting::create();
		}

		RenderScene::~RenderScene() {}

		// Updates quality settings and recomputes lighting if anything changed.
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

		// Sets the desired lighting and applies the current quality limits.
		void RenderScene::setLighting(const G3D::ReferenceCountedPointer<G3D::Lighting>& L)
		{
			desiredLighting = L;
			lighting = effectSettings.update(shadingQuality, meshDetail, shadows, cameraDistance, desiredLighting,
			    desiredSkyParameters, skyParameters);
		}

		// Stores the sky and builds lighting from sky parameters and ambient colours.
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

#include "RenderLib/SceneManager.h"

namespace RBX
{
	namespace RenderBase
	{
		// Removes the chunk's sub-entity from its entity.
		inline void Chunk::releaseEntity()
		{
			if (subEntity)
				entity->removeSubEntity(subEntity);
			subEntity = NULL;
			entity = NULL;
		}

		// Initialises an empty chunk and counts it.
		Chunk::Chunk(float polygonOffset) : sortValue(0.0f), polygonOffset(polygonOffset), radius(G3D::inf())
		{
			RenderStats::chunkCount++;
			subEntity = NULL;
			entity = NULL;
		}

		// Removes the sub-entity and uncounts the chunk.
		Chunk::~Chunk()
		{
			RenderStats::chunkCount--;
			if (subEntity)
				entity->removeSubEntity(subEntity);
		}

		inline void Chunk::setSortValue(float value)
		{
			sortValue = value;
		}

		inline float Chunk::getSortValue() const
		{
			return sortValue;
		}

		SceneManager::~SceneManager() {}

		void SceneManager::clearScene()
		{
			renderScene->chunkArray.clear();
		}

		void SceneManager::addToScene(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			renderScene->chunkArray.push_back(chunk);
		}

		void SceneManager::removeFromScene(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			renderScene->chunkArray.fastRemove(renderScene->chunkArray.findIndex(chunk));
		}

		void SimpleSceneManager::invalidateModel(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool isSleeping)
		{
			chunk->releaseEntity();
		}

		void SimpleSceneManager::addModel(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			addToScene(chunk);
		}

		void SimpleSceneManager::removeModel(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			removeFromScene(chunk);
		}

		void SimpleSceneManager::clear()
		{
			clearScene();
		}

		void SimpleSceneManager::setSleeping(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool sleeping) {}

		void SimpleSceneManager::prerender(double time) {}

		bool AggregateChunk::randomColors = false;
	}
}

#include "AppDraw/AdornG3D.h"
#include "util/Rect.h"
#include "AppDraw/Textures.h"
#include "GLG3D/Draw.h"
#include "util/IndexBox.h"

namespace RBX
{
    class DrawPrimitives
    {
    public:
        static void rawBox(const G3D::AABox& box, G3D::RenderDevice* rd);
        static void rawSphere(float radius, G3D::RenderDevice* rd);
        static void rawCylinderAlongX(float radius, float axis, G3D::RenderDevice* rd);
        static void rect2d(const Rect& rect, G3D::RenderDevice* rd, const G3D::Color4& color);
        static void line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, G3D::RenderDevice* rd, const G3D::Color4& color);
        static void outlineRect2d(const Rect& rect, float thick, G3D::RenderDevice* rd, const G3D::Color4& color);
    };
	G3D::Rect2D AdornG3D::getViewport() const
	{
		return renderDevice->getViewport();
	}

	int AdornG3D::getWidth() const
	{
		return renderDevice->getWidth();
	}

	int AdornG3D::getHeight() const
	{
		return renderDevice->getHeight();
	}

	// Returns a texture's bounds, or an empty rect.
	G3D::Rect2D AdornG3D::getTextureSize(TextureProxyBaseRef _texture) const
	{
		if (_texture.notNull())
		{
			G3D::TextureRef texture = _texture->resolve(renderDevice);

			if (texture.notNull())
				return texture->rect2DBounds();
		}

		return G3D::Rect2D();
	}

	// Binds a texture to a unit, or unbinds it.
	void AdornG3D::setTexture(int id, TextureProxyBaseRef _texture)
	{
		if (_texture.notNull())
		{
			renderDevice->setTexture(id, _texture->resolve(renderDevice));
		}
		else
		{
			renderDevice->setTexture(id, NULL);
		}
	}

	void AdornG3D::rect2d(const G3D::Rect2D& rect, const G3D::Color4& color) const
	{
		DrawPrimitives::rect2d(Rect(rect), renderDevice, color);
	}

	void AdornG3D::outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color) const
	{
		DrawPrimitives::outlineRect2d(Rect(rect), thick, renderDevice, color);
	}

	void AdornG3D::line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, const G3D::Color4& color) const
	{
		DrawPrimitives::line2d(p0, p1, renderDevice, color);
	}

	G3D::Vector2 AdornG3D::get2DStringBounds(const std::string& s, double size, Adorn::Spacing spacing) const
	{
		G3D::GFontRef font = Fonts::getFont();
		return font->get2DStringBounds(s, size, static_cast<G3D::GFont::Spacing>(spacing));
	}

	// Draws 2D text with the default font.
	G3D::Vector2 AdornG3D::drawFont2D(const std::string& s, const G3D::Vector2& pos2d, double size,
	    const G3D::Color4& color, const G3D::Color4& outline, Adorn::XAlign xalign, Adorn::YAlign yalign,
	    Adorn::Spacing spacing) const
	{
		G3D::GFontRef font = Fonts::getFont();
		return font->draw2D(renderDevice, s, pos2d, size, color, outline, static_cast<G3D::GFont::XAlign>(xalign),
		    static_cast<G3D::GFont::YAlign>(yalign), static_cast<G3D::GFont::Spacing>(spacing));
	}

	void AdornG3D::setObjectToWorldMatrix(const G3D::CoordinateFrame& c)
	{
		renderDevice->setObjectToWorldMatrix(c);
	}

	void AdornG3D::box(const G3D::AABox& box, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		setColor(solidColor);
		DrawPrimitives::rawBox(box, renderDevice);
	}

	void AdornG3D::sphere(const G3D::Sphere& sphere, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		setColor(solidColor);
		DrawPrimitives::rawSphere(sphere.radius, renderDevice);
	}

	void AdornG3D::explosion(const G3D::Sphere& sph, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		sphere(sph, solidColor, wireColor);
	}

	void AdornG3D::cylinderAlongX(
	    float radius, float length, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		setColor(solidColor);
		DrawPrimitives::rawCylinderAlongX(radius, length, renderDevice);
	}

	void AdornG3D::ray(const G3D::Ray& ray, const G3D::Color4& color, float scale)
	{
		G3D::Draw::ray(ray, renderDevice, color, scale);
	}

	void AdornG3D::lineSegment(const G3D::LineSegment& lineSegment, const G3D::Color4& color, float scale)
	{
		G3D::Draw::lineSegment(lineSegment, renderDevice, color, scale);
	}

	void AdornG3D::axes(const G3D::Color4& xColor, const G3D::Color4& yColor, const G3D::Color4& zColor, float scale)
	{
		G3D::Draw::axes(renderDevice, xColor, yColor, zColor, scale);
	}

	// Draws a single coloured quad.
	void AdornG3D::quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2, const G3D::Vector3& v3,
	    const G3D::Color4& color)
	{
		setColor(color);
		renderDevice->beginPrimitive(G3D::RenderDevice::QUADS);
		renderDevice->sendVertex(v0);
		renderDevice->sendVertex(v1);
		renderDevice->sendVertex(v2);
		renderDevice->sendVertex(v3);
		renderDevice->endPrimitive();
	}

	TextureProxyBaseRef AdornG3D::createTextureProxy(const std::string& filename)
	{
		Render::TextureProxy* proxy = new Render::TextureProxy(textureManager, filename, false);
		return TextureProxyBaseRef(proxy);
	}

	void AdornG3D::setColor(const G3D::Color4& color)
	{
		renderDevice->setColor(color);
	}

	// Draws a filled sphere with GLU.
	__declspec(noinline) void DrawPrimitives::rawSphere(float radius, G3D::RenderDevice* rd)
	{
		glPushMatrix();

		GLUquadric* quadric = gluNewQuadric();
		gluQuadricDrawStyle(quadric, GLU_FILL);
		gluSphere(quadric, radius, 15, 15);
		gluDeleteQuadric(quadric);

		glPopMatrix();
	}

	// Draws a capped cylinder along the X axis with GLU.
	void DrawPrimitives::rawCylinderAlongX(float radius, float length, G3D::RenderDevice* rd)
	{
		GLUquadric* quadric;

		glPushMatrix();

		glRotatef(90.0, 0.0, 1.0, 0.0);
		glTranslatef(0.0, 0.0, -length * 0.5);

		quadric = gluNewQuadric();
		gluQuadricDrawStyle(quadric, GLU_FILL);
		gluCylinder(quadric, radius, radius, length, 12, 1);
		gluDeleteQuadric(quadric);

		glTranslatef(0.0, 0.0, length);

		quadric = gluNewQuadric();
		gluQuadricDrawStyle(quadric, GLU_FILL);
		gluDisk(quadric, 0.0, radius, 12, 1);
		gluDeleteQuadric(quadric);
		glRotatef(180.0, 0.0, 1.0, 0.0);

		glTranslatef(0.0, 0.0, length);

		quadric = gluNewQuadric();
		gluQuadricDrawStyle(quadric, GLU_FILL);
		gluDisk(quadric, 0.0, radius, 12, 1);
		gluDeleteQuadric(quadric);

		glPopMatrix();
	}

	// Draws a solid axis-aligned box with face normals.
	void DrawPrimitives::rawBox(const G3D::AABox& box, G3D::RenderDevice* rd)
	{
		IndexBox indexBox(box.low(), box.high());

		G3D::Vector3 v0, v1, v2, v3;

		rd->beginPrimitive(G3D::RenderDevice::QUADS);

		for (int f = 0; f < 6; ++f)
		{
			indexBox.getFaceCorners(f, v0, v1, v2, v3);

			rd->setNormal(G3D::Vector3(IndexBox::INDEXBOX_FACE_TO_NORMAL[f][0], IndexBox::INDEXBOX_FACE_TO_NORMAL[f][1],
			    IndexBox::INDEXBOX_FACE_TO_NORMAL[f][2]));
			rd->sendVertex(v0);
			rd->sendVertex(v1);
			rd->sendVertex(v2);
			rd->sendVertex(v3);
		}

		rd->endPrimitive();
	}

	// Draws the outline of a 2D rectangle with a given thickness.
	void DrawPrimitives::outlineRect2d(const Rect& rect, float thick, G3D::RenderDevice* rd, const G3D::Color4& color)
	{
		float left = rect.low.x;
		float top = rect.low.y;

		float right = rect.high.x;
		float bottom = rect.high.y;

		rd->setColor(color);
		rd->setLineWidth(thick);
		rd->setNormal(G3D::Vector3(0.0f, 0.0f, 1.0f));

		rd->beginPrimitive(G3D::RenderDevice::LINES);
		rd->sendVertex(G3D::Vector2(left, top));

		rd->sendVertex(G3D::Vector2(right, top));
		rd->sendVertex(G3D::Vector2(right, top));

		rd->sendVertex(G3D::Vector2(right, bottom));
		rd->sendVertex(G3D::Vector2(right, bottom));

		rd->sendVertex(G3D::Vector2(left, bottom));
		rd->sendVertex(G3D::Vector2(left, bottom));

		rd->sendVertex(G3D::Vector2(left, top));
		rd->endPrimitive();
	}

	// Draws a 2D line.
	void DrawPrimitives::line2d(
	    const G3D::Vector2& p0, const G3D::Vector2& p1, G3D::RenderDevice* rd, const G3D::Color4& color)
	{
		rd->setColor(color);
		rd->setLineWidth(1.0);
		rd->beginPrimitive(G3D::RenderDevice::LINES);
		rd->setNormal(G3D::Vector3(0.0f, 0.0f, 1.0f));
		rd->sendVertex(p0);
		rd->sendVertex(p1);
		rd->endPrimitive();
	}

	// Draws a filled 2D rectangle with alpha blending.
	void DrawPrimitives::rect2d(const Rect& rect, G3D::RenderDevice* rd, const G3D::Color4& color)
	{
		rd->setBlendFunc(G3D::RenderDevice::BLEND_SRC_ALPHA, G3D::RenderDevice::BLEND_ONE_MINUS_SRC_ALPHA,
		    G3D::RenderDevice::BLENDEQ_ADD);

		G3D::Draw::rect2D(G3D::Rect2D::xyxy(rect.low, rect.high), rd, color, G3D::Vector2(1.0f, 1.0f),
		    G3D::Vector2(1.0f, 1.0f), G3D::Vector2(1.0f, 1.0f), G3D::Vector2(1.0f, 1.0f));

		rd->setBlendFunc(G3D::RenderDevice::BLEND_ONE, G3D::RenderDevice::BLEND_ZERO, G3D::RenderDevice::BLENDEQ_ADD);
	}
}
