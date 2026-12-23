// =============================================================================
// RenderScene.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/RenderScene.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "axis-vector-negation/G3D/Vector3.h"
#include "util/Handle.h"
#include "util/Sound.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/Stats.h"
#include <G3D/System.h>
#include <fmod.hpp>
#include "ViewNew/RenderBaseMesh.h"
#include <exception>
#include <RenderLib/RenderSceneRender2008.h>
#include <GLG3D/RenderDevice.h>
#include <G3D/GCamera.h>
#include <GLG3D/LightingParameters.h>
#include <GLG3D/Sky.h>
#include <GLG3D/VAR.h>
#include <GLG3D/VARArea.h>
#include <GLG3D/Texture.h>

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

		inline void SoundService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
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
struct RenderableObj {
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
struct RenderItem {
	char frame[0x34];
	RenderableObj* object;   // +0x34
	float polygonOffset;     // +0x38
	void* extra;             // +0x3c
};

// The disassembly shows the caller cleaning the stack (add esp, 8), so this
// is cdecl. That overrides the __thiscall guess in the task description.
extern "C" int fn_00548fe0(void* a, G3D::RenderDevice* rd);

// INFERRED: owner class with a pointer array at +0x274 and a count at +0x278
struct RenderListOwner {
	char pad[0x274];
	RenderItem** items;
	int count;
};

extern "C" void __fastcall fn_00502370(RenderListOwner* self, int unusedEdx, G3D::RenderDevice* rd)
{
	for (int i = self->count - 1; i >= 0; --i) {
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

struct IFloatSource {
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

struct Entry {
	char pad0[0x34];
	IFloatSource* src;
	char pad1[0x44 - 0x38];
};

struct Owner {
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
	for (int i = 0; i < self->entryCount; ++i) {
		const void* e = &self->entries[i];
		if (self->entries[i].src) {
			if (self->entries[i].src->f28() > 0.0f) {
				fn_00503090(self->arrC, 0, &e);
			} else {
				fn_00503090(self->arrA, 0, &e);
				if (self->entries[i].src->f24() > 0.0f) {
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
	if (g_9738a1) {
		return;
	}
	rd->beginIndexedPrimitives();
	if (g_9738d0.valid()) {
		rd->setVertexArray(g_9738d0);
	}
	if (g_973940.valid()) {
		rd->setVertexArray(g_973940);
	}
	if (useTex0 && g_973960.valid()) {
		rd->setTexCoordArray(0, g_973960);
	}
	if (useTex2 && g_973908.valid()) {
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
