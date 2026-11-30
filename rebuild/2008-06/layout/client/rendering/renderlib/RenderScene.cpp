// 2008-06 native leftovers of the view / sound units (inactive):
//   InstanceHandle::empty 004dc3d0 (util/Handle.h declaration; `target.px == NULL`).
//   SoundServiceStatsItem::update 005bcd80 (util/Sound.h declaration; service +0x158, currentalloced +0x15c,
//   maxalloced +0x160, numSounds +0x164, numUnusedSounds +0x168; SoundService system +0x134, fmod_version +0x138,
//   loadedSounds +0x180, loaded3DSounds +0x1a0; strings "fmod %08x" 008380a4 and "-disabled-" 00838098).
// Not built here (declarations owned elsewhere; see the header proposals of this batch):
//   ViewRbxGfx::suppressSkybox 004d9c90 is defined (exact) in RenderSceneViewRbxGfx2008.cpp with the Lighting2008.h getters.
//   Render::RenderScene::render 00504bf0 is defined in RenderSceneRecovery_00504b60.cpp.
// Already defined elsewhere (not duplicated): ViewNew EndcapTransform 004fd4a0 / CylinderTransform 004fd530
// (ViewNewCylinderMesh.cpp), LevelBuilder::offset 004f1ff0 (ViewNew/QuadVolume.h inline), CameraVerb::isEnabled
// 00565950 (NativeCameraCommands.h inline, ICF `return true`), ArrowTool::isSticky 005a04b0 (tool/ToolsArrow.h inline).
// The util/Sound.cpp unit negates Vector3 componentwise in x, y, z order (005bc334..005bc354), as SoundServiceStock.cpp.
#include "axis-vector-negation/G3D/Vector3.h"
#include "util/Handle.h"
#include "util/Sound.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/Stats.h"
#include <G3D/System.h>
#include <fmod.hpp>

namespace RBX
{
	// 004dc3d0
	bool InstanceHandle::empty() const
	{
		return !target;
	}
}

// 005b83d0 (cdecl, called twice by update): counts the map's sounds and the ones nothing references.
// Decorated ?countSounds@@YAXABV?$map@VSoundId@Soundscape@RBX@@V?$shared_ptr@VSound@Soundscape@RBX@@@boost@@...@std@@AAI1@Z.
void countSounds(const std::map<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> >& sounds,
                 size_t& numSounds, size_t& numUnusedSounds);

// 005bcd80
// PARKED near miss (293/293 B): the only divergence is the countSounds call setup; target
//   push edi; lea ecx,[esi+0x180]; push ebx; mov [edi],0; push ecx; mov [ebx],0
// this source emits push ecx before mov [edi],0. Rejected variants (do not repeat):
//   1. separate `numSounds = 0; numUnusedSounds = 0;` (ebx/edi swap: ebx=+0x168, edi=+0x164, push order changes).
//   2. chain `numSounds = numUnusedSounds = 0;` moved after the soundService local (service kept in ebx, this
//      advanced in esi; different registers).
//   3. no soundService local, `service->loadedSounds` directly (service reloaded into ecx, 299 B).
//   4. compiler gate roc_cl 50727 (native_bulk config): VC8 STL headers shift the layout (service +0x120), so the
//      unit is VS2008 RTM 21022 (MSVCP90 imports); /fp:fast flag profile gives the identical one-instruction diff.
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

// SoundService members of the util/Sound.cpp unit (005bdcf0 follows SoundChannel::setPlayCount 005bda10). They are built here, not in SoundChannel.cpp, because the
// FMOD subset of native-headers/SoundChannel/SoundChannel.h has no System::set3DListenerAttributes / update and no
// FMOD_VECTOR; this unit uses util/Sound.h with the SDK fmod.hpp. Layout (util/Sound.h, confirmed by the accesses):
// Listener<RunService, Heartbeat> +0x130, system +0x134, statsItem +0x168, nextGarbageCollectTime +0x178,
// loadedSounds +0x180, loaded3DSounds +0x1a0.
namespace RBX
{
	namespace Soundscape
	{
		// SoundService::onEvent 005bc2c0 (with the inlined garbageCollectSounds and the logFmodResult 005b87a0 /
		// toFmodVector 005b70c0 declarations it uses) lives in SoundServiceEvent.cpp; not duplicated here.

		// 005bdcf0: find<RunService>() const 00452c80, removeListener 005e5a80 / addListener 004218a0 (Notifier at
		// RunService +0x130), Instance::setParent 0055a8f0, shared_ptr<Instance>::reset 00456e80, closeFmod 005ba970,
		// openFmod 005ba060, loadStockSounds 005bdb10, create<StatsService>() const 00458610,
		// Creatable<Instance>::create<SoundServiceStatsItem> 005bd1d0. No Instance::onServiceProvider call.
		// Byte-identical (311 B) but held by reference identity: find<RunService>() const is bound to 004530f0 (the
		// registry's create<RunService>) while the original calls 00452c80, as for Workspace::onServiceProvider 005a66b0;
		// closeFmod / openFmod / create<StatsService> are unproven references. Rejected variant (do not repeat):
		//   1. connect(newProvider->find<RunService>(), this) inside `if (newProvider)`: the listener pointer is formed
		//      after the newProvider test and ebp is pushed late (prologue push ebx/esi/edi only).
		void SoundService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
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

// 2008-06 native RBX::RenderBase::Mesh vertex / normal accessors (inactive). Declarations: ViewNew/RenderBaseMesh.h.
// Identity evidence: 007a9c90 and 007a9ce0 are the two out-of-line optimized copies placed at the head of the
// RenderNew::RenderScene image block (007a9c40 .. 007ab0a0, RenderSceneNew2008.cpp flags); their only caller is
// RenderScene::render 007ab0a0 (call sites 007ab911 / 007ab8f7), which loads the mesh pointer into ecx before each
// call (thiscall, ret 4: one int argument, `this` unused). Each bounds-checks the index against the size of one of
// the Mesh::visibleGeometry arrays (vertexArray data/num 009738f0 / 009738f4, normalArray 009738fc / 00973900) and
// returns &array[index] (12-byte elements), else throws std::exception (ctor import 008028a4, throw info 008d997c)
// with the strings 00874928 "RBX Mesh::getVertex() index out of range" / 00874954 "RBX Mesh::getNormal() index
// out of range". The names come from those strings.
// INFERRED: the original most likely had these as header-inline members, emitted out of line where render calls
// them. render 007ab0a0 is parked (RenderSceneNew2008.cpp), so nothing here calls them; this unit defines them out
// of line instead (same code, same decorated names).
#include "ViewNew/RenderBaseMesh.h"
#include <exception>

namespace RBX
{
	namespace RenderBase
	{
		// 007a9c90
		const G3D::Vector3& Mesh::getVertex(int index) const
		{
			if (index < 0 || index >= visibleGeometry.vertexArray.size())
				throw std::exception("RBX Mesh::getVertex() index out of range");
			return visibleGeometry.vertexArray[index];
		}

		// 007a9ce0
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
