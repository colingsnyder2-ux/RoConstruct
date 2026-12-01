// 2008-06 native RBX::Network::Peer::onServiceProvider 004b5700 and Peer::updateNetworkSimulator 004ae950 (inactive). The Peer unit (NetworkClientServer2008Peer.cpp)
// holds the constructor/destructor; this body is kept in its own unit. Declaration in native-headers/Network/Peer2008.h.
// Statement order follows the server-verified mined analog src/2008-06/004b5700.cpp; callees read from the target:
// ServiceProvider::find<StatsService>() 00457b60, Instance::findFirstChildByName 00557950, shared_from_polymorphic_downcast
// 004c7530 (the caller converts to enable_shared_from_this<Instance> +0xe4 with a NULL test), Instance::setParent 0055a8f0,
// ServiceProvider::find<RunService>() 00452c80, Notifier<RunService, Heartbeat>::removeListener 005e5a80 / addListener
// 004218a0 (identical-code folded), Creatable<Instance>::create<Stats::Item> 004b4e50, "Network" 00824384,
// Stats::Item::createBoundChildItem(const Profiler&) 005ca240 with profilePacketsThread (+0x13c).
#include "Network/Peer2008.h"
#include "stats/Stats.h"
#include "util/Profiling.h"
#include "v8tree/Service.h"
#include "Network/NetworkSettings.h"

namespace RBX
{
	namespace Network
	{
		// 004b5700
		void Peer::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			if (oldProvider)
			{
				if (Stats::StatsService* stats = oldProvider->find<Stats::StatsService>())
				{
					boost::shared_ptr<Instance> network = shared_from_polymorphic_downcast<Instance>(stats->findFirstChildByName("Network"));
					if (network)
						network->setParent(NULL);
				}
			}

			Listener<RunService, Heartbeat>* listener = this;
			if (oldProvider)
			{
				if (RunService* runService = oldProvider->find<RunService>())
					runService->Notifier<RunService, Heartbeat>::removeListener(listener);
			}

			Listener<RunService, Heartbeat>* newListener = this;
			if (newProvider)
			{
				if (RunService* runService = newProvider->find<RunService>())
					runService->Notifier<RunService, Heartbeat>::addListener(newListener);

				if (Stats::StatsService* stats = newProvider->find<Stats::StatsService>())
				{
					boost::shared_ptr<Stats::Item> item = Creatable<Instance>::create<Stats::Item>();
					item->setName("Network");
					item->setParent(stats);
					item->createBoundChildItem(*profilePacketsThread);
				}
			}
		}
	}
}

namespace RBX
{
	namespace Network
	{
		// 004ae950 (donor Replicator.cpp Peer::updateNetworkSimulator; NetworkSettings::singleton 0049e890, rakPeer
		// slot 0x100 ApplyNetworkSimulator(double, unsigned short, unsigned short))
		void Peer::updateNetworkSimulator()
		{
			rakPeer->ApplyNetworkSimulator(
				NetworkSettings::singleton().maxSendBPS,
				NetworkSettings::singleton().minExtraPing,
				NetworkSettings::singleton().extraPingVariance
			);
		}
	}
}

#include <windows.h>

// INFERRED: semaphore-guarded object; handle at +0, counter at +0x10
struct SemaphoreGuard {
    HANDLE handle;
    int pad[3];
    int count;
};

extern "C" void __fastcall fn_005f1dd0(SemaphoreGuard* self, int unusedEdx)
{
    WaitForSingleObject(self->handle, INFINITE);
    self->count++;
    ReleaseSemaphore(self->handle, 1, 0);
}

// INFERRED: Terekhov-style condition variable layout (boost::thread condition_impl), from field use.
struct CondImpl {
    HANDLE queue;      // +0
    HANDLE gate;       // +4
    HANDLE mutex;      // +8
    int blocked;       // +0xc
    int gone;          // +0x10
    int unblock;       // +0x14
};

extern "C" void __fastcall fn_005f1df0(CondImpl* self, int unusedEdx)
{
    WaitForSingleObject(self->gate, INFINITE);
    WaitForSingleObject(self->mutex, INFINITE);

    int signalsLeft = self->unblock;
    int waitersWasBlocked = self->blocked;

    if (signalsLeft != 0) {
        if (--self->unblock == 0) {
            if (self->gone != 0) {
                ReleaseSemaphore(self->queue, 1, 0);
                signalsLeft = 0;
            } else if (waitersWasBlocked != 0) {
                self->blocked = 0;
            }
        }
    } else {
        self->blocked = waitersWasBlocked + 1;
        if (self->blocked == 0x7fffffff) {
            WaitForSingleObject(self->queue, INFINITE);
            self->gone -= self->blocked;
            ReleaseSemaphore(self->queue, 1, 0);
            self->blocked = 0;
        }
    }

    ReleaseMutex(self->mutex);

    if (signalsLeft == 1) {
        if (waitersWasBlocked != 0) {
            do {
                WaitForSingleObject(self->gate, INFINITE);
            } while (--waitersWasBlocked != 0);
        }
        ReleaseSemaphore(self->queue, 1, 0);
    }
}

// INFERRED: sub_0050e280 (placeholder name for 0050e280 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <G3D/GImage.h>
#include "util/Name.h"

bool __cdecl sub_0050e280(G3D::GImage& dst, const G3D::GImage& src, int dstX, int dstY, int srcX, int srcY, int w, int h, int angle)
{
    if (src.channels != 4 || dst.channels != 4)
        return false;

    if (angle == 90) {
        for (int i = 0; i < w; ++i) {
            for (int j = 0; j < h; ++j) {
                reinterpret_cast<G3D::uint32*>(dst.byte())[dst.width * (dstY + w - 1 - i) + j + dstX] =
                    reinterpret_cast<const G3D::uint32*>(src.byte())[(srcY + j) * src.width + i + srcX];
            }
        }
    } else if (angle == -90) {
        for (int i = 0; i < w; ++i) {
            for (int j = 0; j < h; ++j) {
                reinterpret_cast<G3D::uint32*>(dst.byte())[dst.width * (dstY + i) - j + dstX + h - 1] =
                    reinterpret_cast<const G3D::uint32*>(src.byte())[(srcY + j) * src.width + i + srcX];
            }
        }
    } else if (angle == 180 || angle == -180) {
        for (int i = 0; i < w; ++i) {
            for (int j = 0; j < h; ++j) {
                reinterpret_cast<G3D::uint32*>(dst.byte())[dst.width * (dstY + h - 1 - j) - i + dstX + w - 1] =
                    reinterpret_cast<const G3D::uint32*>(src.byte())[(srcY + j) * src.width + i + srcX];
            }
        }
    }
    return true;
}

// INFERRED: RBX::Reflection::EnumPropDescriptor::sub_005ee860 (placeholder name for 005ee860 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/reflection.h"
#include "reflection/EnumConverter.h"
#include "v8datamodel/PartInstance.h"

namespace RBX {
namespace Reflection {

template<>
bool EnumPropDescriptor<PartInstance, SurfaceType>::sub_005ee860(DescribedBase* instance, const Name& name) const
{
	SurfaceType value;
	if (EnumDesc<SurfaceType>::singleton().convertToValue(name, value))
	{
		getset->setValue(instance, value);
		return true;
	}
	return false;
}

}
}

// INFERRED: RBX::Reflection::EnumPropDescriptor::sub_005eebd0 (placeholder name for 005eebd0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "CRenderSettings.h"
#include "v8datamodel/GameSettings.h"

namespace RBX {
namespace Reflection {

template<>
std::string EnumPropDescriptor<GameSettings, CRenderSettings::AASamples>::sub_005eebd0(const DescribedBase* instance) const
{
	CRenderSettings::AASamples value = CRenderSettings::AASamples(0);
	value = this->getValue(instance);
	const EnumDesc<CRenderSettings::AASamples>& desc = EnumDesc<CRenderSettings::AASamples>::singleton();
	return desc.convertToString(value);
}

}
}

// INFERRED: sub_005eecc0 (placeholder name for 005eecc0 from the identity tier; body byte-proved against the native headers by the placeholder lane)

namespace RBX {

void __stdcall sub_005eecc0(Reflection::DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder)
{
	Surfaces& s = static_cast<PartInstance*>(instance)->getSurfaces();
	s.readProperties(element, binder);
}

}

extern "C" char g_005ed620[];   // INFERRED: unnamed global at 0x005ed620 in the original
extern "C" char g_0097b11c[];   // INFERRED: unnamed global at 0x0097b11c in the original
struct Local_005ee210_Getter {
    virtual void slot0();
    virtual void slot1();
    virtual int get(int value);
};

struct Local_005ee210_EnumDesc {
    void convert(void* result, const int* value);
};

// INFERRED: callee types; real symbols are boost::call_once and a static enum descriptor accessor.
extern "C" void __cdecl fn_00557330(void (__cdecl* initializer)(), int* flag);
extern "C" Local_005ee210_EnumDesc* __cdecl fn_005ed5c0();
extern "C" void __cdecl fn_005ed620();

struct Local_005ee210_Self {
    char padding[28];
    Local_005ee210_Getter* getter;
};

extern "C" void* __fastcall fn_005ee210(Local_005ee210_Self* self, int unusedEdx, void* result, int value)
{
    volatile int state = 0;
    value = self->getter->get(value);
    fn_00557330(
        reinterpret_cast<void (__cdecl*)()>(((int)&g_005ed620)),
        reinterpret_cast<int*>(((int)&g_0097b11c)));
    Local_005ee210_EnumDesc* descriptor = fn_005ed5c0();
    descriptor->convert(result, &value);
    return result;
}

// INFERRED: EnumPropDescriptor::getIndexValue analog; ecx=self (+0x1c getset ptr), 1 stack arg (object).

typedef unsigned int (__thiscall* Local_005ee310_GetFn)(void*, void*);
extern "C" void __cdecl fn_005ed690();
extern "C" int g_0097b120;
extern "C" void __cdecl fn_00557330(void (__cdecl*)(), int*);
extern "C" char* __cdecl fn_005ed630();
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo();

extern "C" int __fastcall fn_005ee310(void* self, int unusedEdx, void* object)
{
    void* source = *reinterpret_cast<void**>(reinterpret_cast<char*>(self) + 0x1c);
    unsigned int index = (*reinterpret_cast<Local_005ee310_GetFn**>(source))[2](source, object);
    fn_00557330(fn_005ed690, &g_0097b120);
    char* table = fn_005ed630();

    if (index < static_cast<unsigned int>(*reinterpret_cast<int* volatile*>(table + 0xe0) - *reinterpret_cast<int**>(table + 0xdc))) {
        if (index >= static_cast<unsigned int>(*reinterpret_cast<int* volatile*>(table + 0xe0) - *reinterpret_cast<int**>(table + 0xdc)))
            _invalid_parameter_noinfo();
        return (*reinterpret_cast<int**>(table + 0xdc))[index];
    }

    return -1;
}
