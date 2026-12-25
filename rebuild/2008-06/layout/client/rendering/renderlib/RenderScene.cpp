// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
}

// INFERRED: the original most likely had these as header-inline members, emitted out of line where render calls

namespace RBX
{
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
}

// INFERRED: object at item+0x34 with a virtual call at vtable slot 11 (+0x2c)
struct RenderableObj
{
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void render(G3D::RenderDevice* rd);
};

// INFERRED: element layout; the CoordinateFrame sits at offset 0
struct RenderItem
{
	char frame[0x34];
	RenderableObj* object; // +0x34
	float polygonOffset;   // +0x38
	void* extra;           // +0x3c
};

extern "C" int fn_00548fe0(void* a, G3D::RenderDevice* rd);

// INFERRED: owner class with a pointer array at +0x274 and a count at +0x278
struct RenderListOwner
{
	char pad[0x274];
	RenderItem** items;
	int count;
};

extern "C" void __fastcall fn_00502370(RenderListOwner* self, int unusedEdx, G3D::RenderDevice* rd)
{
	for (int i = self->count - 1; i >= 0; --i)
	{
		RenderItem* item = self->items[i];
		rd->setObjectToWorldMatrix(*reinterpret_cast<const G3D::CoordinateFrame*>(item));
		rd->setPolygonOffset((double)item->polygonOffset);
		item->object->render(rd);
		fn_00548fe0(item->extra, rd);
	}
}

namespace RBX
{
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
	}
}

// INFERRED: no class header was available, so the layouts below are
// reconstructed from the disassembly's offsets only.

struct IFloatSource
{
	// INFERRED: slots 0..8 are unknown virtuals; slots 9 (+0x24) and 10 (+0x28) return float.
	virtual void v0() {}

	virtual void v1() {}

	virtual void v2() {}

	virtual void v3() {}

	virtual void v4() {}

	virtual void v5() {}

	virtual void v6() {}

	virtual void v7() {}

	virtual void v8() {}

	virtual float f24();
	virtual float f28();
};

struct Entry
{
	char pad0[0x34];
	IFloatSource* src;
	char pad1[0x44 - 0x38];
};

struct Owner
{
	char pad0[0x268];
	Entry* entries;
	int entryCount;
	char pad1[0x274 - 0x270];
	char arrA[0x280 - 0x274]; // G3D::Array<const void*> at +0x274
	char arrB[0x28c - 0x280]; // G3D::Array<const void*> at +0x280
	char arrC[12];            // G3D::Array<const void*> at +0x28c
};

// G3D::Array<const void*>::append(const void* const&)
extern "C" void __fastcall fn_00503090(void* arr, int unusedEdx, const void* const* item);

extern "C" void __fastcall fn_00503540(Owner* self, int unusedEdx)
{
	// INFERRED: comparison constant at 0x8135c4 is 0.0f
	for (int i = 0; i < self->entryCount; ++i)
	{
		const void* e = &self->entries[i];
		if (self->entries[i].src)
		{
			if (self->entries[i].src->f28() > 0.0f)
			{
				fn_00503090(self->arrC, 0, &e);
			}
			else
			{
				fn_00503090(self->arrA, 0, &e);
				if (self->entries[i].src->f24() > 0.0f)
				{
					fn_00503090(self->arrB, 0, &e);
				}
			}
		}
	}
}

extern "C" int fn_00548cb0();

// INFERRED: globals at 0x9738a1 / 0x9738d0 / 0x973940 / 0x973960 / 0x973908, named by address
extern unsigned char g_9738a1;
extern G3D::VAR g_9738d0;
extern G3D::VAR g_973940;
extern G3D::VAR g_973960;
extern G3D::VAR g_973908;

extern "C" void fn_00548ec0(G3D::RenderDevice* rd, bool useTex0, bool useTex2)
{
	fn_00548cb0();
	if (g_9738a1)
	{
		return;
	}
	rd->beginIndexedPrimitives();
	if (g_9738d0.valid())
	{
		rd->setVertexArray(g_9738d0);
	}
	if (g_973940.valid())
	{
		rd->setVertexArray(g_973940);
	}
	if (useTex0 && g_973960.valid())
	{
		rd->setTexCoordArray(0, g_973960);
	}
	if (useTex2 && g_973908.valid())
	{
		rd->setTexCoordArray(2, g_973908);
	}
}

extern "C" int __fastcall fn_0054aca0(void* self, int unusedEdx, double a1);
extern "C" int __fastcall fn_0054ae90(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" void* __fastcall fn_004e6030(void* self, int unusedEdx, int tex);

// INFERRED: arg1 is the sret slot (ReferenceCountedPointer<Texture>*), arg2 is a float widened to double for the first callee.
extern "C" void* __fastcall fn_00548f80(void* self, int unusedEdx, void* ret, float f)
{
	int a = fn_0054aca0(self, 0, (double)f);
	int b = fn_0054ae90((char*)self + 0xc, 0, a);
	int q = fn_00540e80((void*)b, 0);
	fn_004e6030(ret, 0, q);
	return ret;
}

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
}

namespace RBX
{
	namespace RenderBase
	{
		G3D::ReferenceCountedPointer<Mesh::Level> Mesh::dropShadowMesh() const
		{
			return shadowSurface.dropShadowGeometry;
		}
	}
}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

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
	}
}

namespace RBX
{
	namespace RenderNew
	{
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
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

RenderStats::RenderStats() {}

extern "C"
{
void* __fastcall fn_0045ebe0(void* self, int unusedEdx);
void* __fastcall fn_0045f340(void* self, int unusedEdx, char* arg);
}

#define F(o) (*(void**)((char*)self + (o)))
#define VT(o, a) (*(unsigned*)((char*)self + (o)) = (a))

void* __fastcall fn_0045f340(void* self, int unusedEdx, char* arg)
{
	fn_0045ebe0(self, 0);
	VT(0x00, 0x81a32c);
	VT(0x10, 0x81a31c);
	VT(0x14, 0x81a314);
	VT(0x20, 0x81a30c);
	VT(0x24, 0x81a2fc);
	VT(0x44, 0x81a2ec);
	VT(0x64, 0x81a2dc);
	VT(0x84, 0x81a2cc);
	VT(0xa4, 0x81a2bc);
	VT(0xc4, 0x81a2ac);
	F(0x170) = arg;

	((RBX::Stats::Item*)self)->createBoundChildItem("2D CPU Render", *(const G3D::Stopwatch*)(arg));
	void* t = ((RBX::Stats::Item*)self)->createBoundChildItem("3D CPU Total", *(const G3D::Stopwatch*)(arg + 0x108));
	t = ((RBX::Stats::Item*)t)->createBoundChildItem("CPU Shadow", *(const G3D::Stopwatch*)(arg + 0x160));
	((RBX::Stats::Item*)t)->createBoundChildItem("computeProxyArrays", *(const G3D::Stopwatch*)(arg + 0x1b8));
	((RBX::Stats::Item*)t)->createBoundChildItem("Sort", *(const G3D::Stopwatch*)(arg + 0xb0));
	((RBX::Stats::Item*)t)->createBoundChildItem("Proxy count", *(const int*)(arg + 0x220));
	t = ((RBX::Stats::Item*)t)->createBoundChildItem("Total Triangles", *(const int*)(arg + 0x228));
	((RBX::Stats::Item*)t)->createBoundChildItem("Ambient + Unshadowed", *(const int*)(arg + 0x234));
	((RBX::Stats::Item*)t)->createBoundChildItem("Mark Shadows", *(const int*)(arg + 0x22c));
	((RBX::Stats::Item*)t)->createBoundChildItem("Shadowed Light", *(const int*)(arg + 0x230));
	((RBX::Stats::Item*)self)->createBoundChildItem("SwapBuffer", *(const G3D::Stopwatch*)(arg + 0x58));

	void* agg = ((RBX::Stats::Item*)self)->createChildItem("Aggregation");
	F(0x158) = agg;
	((RBX::Stats::Item*)agg)->createBoundChildItem("Total Chunks", *(const int*)((void*)0x97288c));
	((RBX::Stats::Item*)(F(0x158)))->createBoundChildItem("Aggregated Chunks", *(const int*)((void*)0x972890));
	((RBX::Stats::Item*)(F(0x158)))->createBoundChildItem("AggregateChunks", *(const int*)((void*)0x972894));

	void* mem = ((RBX::Stats::Item*)self)->createChildItem("Memory");
	F(0x15c) = ((RBX::Stats::Item*)mem)->createChildItem("Tex");
	F(0x160) = ((RBX::Stats::Item*)mem)->createChildItem("VAR");
	F(0x164) = ((RBX::Stats::Item*)mem)->createChildItem("Video");

	void* sc = ((RBX::Stats::Item*)self)->createChildItem("State Changes");
	F(0x168) = ((RBX::Stats::Item*)sc)->createChildItem("Major");
	F(0x16c) = ((RBX::Stats::Item*)sc)->createChildItem("Minor");
	return self;
}

int RenderStats::chunkCount = 0;
int RenderStats::aggregatedChunkCount = 0;
int RenderStats::aggregateChunkCount = 0;
#pragma float_control(pop)
