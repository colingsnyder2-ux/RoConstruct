// 2008-06 native RBX::Render::RenderScene::turnOnLights 00502100 (inactive). Source: the donor RenderLib/RenderScene.cpp
// body (authentic, tools/rbxgs). Declaration: RenderLib/RenderSceneRender2008.h.
#include "RenderLib/RenderSceneRender2008.h"
#include <GLG3D/RenderDevice.h>

namespace RBX
{
	namespace Render
	{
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
					rd->setLight(runningTotal, G3D::GLight::directional(direction, lighting->ambientBottom - average, false, true));
					runningTotal++;
				}

				if (lighting->ambientTop != average)
				{
					rd->setLight(runningTotal + 1, G3D::GLight::directional(G3D::Vector3::unitY(), lighting->ambientTop - average, false, true));
				}
			}
		}
	}
}

// 2008-06 native RBX::Render::RenderScene::computeProxyArrays 00504b60 and render 00504bf0 (vftable 00827454 slot 5;
// inactive). Source: the donor RenderLib/RenderScene.cpp bodies (authentic, tools/rbxgs), whose call sequence the
// 2008-06 bodies follow call for call: RenderStats Stopwatches at +0x30 + 0x58 * n (sort +0xe0, cpuRenderTotal +0x138,
// cpuShadow +0x190, computeProxyArrays +0x1e8; tick 00511cf0 / tock 00511df0), diffuseProxyCount +0x250, the int
// stats +0x240..+0x264, EffectSettings flags +0x2d4..+0x2da. Differences from the donor seen in the binary: the six
// fastClear calls are the out-of-line clearProxyArrays 00504b00 (RenderSceneClearProxy_00504b00.cpp).
// Declarations: RenderLib/RenderSceneRender2008.h.
#include "ViewNew/RenderBaseMesh.h"
#include <GLG3D/Sky.h>

namespace RBX
{
	namespace Render
	{
		// 00504b60
		void RenderScene::computeProxyArrays(G3D::RenderDevice* rd, const G3D::GCamera& camera)
		{
			renderStats.computeProxyArrays.tick();

			clearProxyArrays();                      // 00504b00
			allocateProxies(rd, camera);             // 00504290
			classifyProxies();                       // 00503540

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
						rd->setBlendFunc(G3D::RenderDevice::BLEND_ONE, G3D::RenderDevice::BLEND_ONE, G3D::RenderDevice::BLENDEQ_ADD);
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
	}
}

// INFERRED: RBX::RenderBase::AggregatingSceneManager::sub_00540300 (placeholder name for 00540300 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "RenderLib/SceneManager2008.h"

#pragma optimize("", off)
RBX::RenderBase::AggregatingSceneManager* RBX::RenderBase::AggregatingSceneManager::sub_00540300(unsigned int flags)
{
	this->AggregatingSceneManager::~AggregatingSceneManager();
	if (flags & 1)
		operator delete(this);
	return this;
}
#pragma optimize("", on)

// 2008-06 native RenderLib Profiler.cpp unit (inactive): RBX::Render::SpecData and its helpers, 00501180..00501c2f.
// Layout and evidence: native-headers/AppUnit500/RenderSpecData.h. GetCyclesDifference (00501400) is built here with its
// original rdtsc inline asm. Profile: document-swap flags + /fp:fast (without it the constructor spills the
// conditional shaderModel through a stack temporary: 333 / 325 B).
#include "AppUnit500/RenderSpecData.h"
#include <GLG3D/GLCaps.h>
#include <GLG3D/DXCaps.h>
#include <G3D/RegistryUtil.h>
#include <G3D/format.h>
#include <boost/lexical_cast.hpp>
#include <windows.h>

namespace RBX
{
	namespace Render
	{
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
			}
			while (EndCounter.QuadPart - StartCounter.QuadPart < x);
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
			}
			while (EndCounter.QuadPart - StartCounter.QuadPart == x);
		}

		std::string getCPUMake()
		{
			std::string cpu_name;
			if (G3D::RegistryUtil::readString("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\ProcessorNameString", cpu_name))
				return cpu_name;
			else
				return "?";
		}

		static int getCPUCount()
		{
			int count = 0;
			while (true)
			{
				std::string key = G3D::format("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\%d", count);
				if (!G3D::RegistryUtil::keyExists(key))
					break;
				++count;
			}
			return count;
		}

		int getCPUSpeed()
		{
			G3D::int32 speed;

			if (G3D::RegistryUtil::readInt32("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\~MHz", speed))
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

		SpecData::SpecData()
			: shaderModel(glLoaded ? getShaderModel() : 0.0f),
			  videoMemory(G3D::DXCaps::videoMemorySize() / (1 << 20)),
			  CPUSpeed(getCPUSpeed()),
			  cpuCount(getCPUCount()),
			  glVendor(glLoaded ? G3D::GLCaps::vendor() : "?"),
			  gfxcard(glLoaded ? G3D::GLCaps::renderer() : "?"),
			  cpu(getCPUMake()),
			  ram(getTotalRAM() / (1 << 20)),
			  resolution(getMaxRes())
		{
		}
	}
}
