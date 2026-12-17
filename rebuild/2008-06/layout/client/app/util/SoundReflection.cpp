// =============================================================================
// SoundReflection.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/SoundReflection.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "util/Sound.h"
#include "reflection/enumconverter.h"
#include "v8datamodel/Stats.h"
#include <fmod.hpp>
#include "v8datamodel/BodyMovers.h"
#include "v8tree/Instance.h"
#include "util/Object.h"
#include "boost/shared_ptr.hpp"
#include "util/Name.h"
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "reflection/reflection.h"
#include "util/RunStateOwner.h"
#include "reflection/function.h"
#include "reflection/Metadata.h"

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::FactoryProduct() {}

	template<typename Class, typename DerivedClass, const char* ClassName>
	DescribedCreatable<Class, DerivedClass, ClassName>::DescribedCreatable() {}

	namespace Soundscape
	{
		int SoundChannel::getPlayCount() const                     // 005b65a0
		{
			return playCount;
		}

		bool SoundChannel::isPlaying() const                       // 005b6990
		{
			if (!fmod_channel)
				return false;
			bool playing;
			if (fmod_channel->isPlaying(&playing) == FMOD_ERR_INVALID_HANDLE)
				return false;
			return playing;
		}

		float SoundChannel::getVolume() const                      // 005b69c0
		{
			return volume;
		}

		bool SoundChannel::getLooped() const                       // 005b69d0
		{
			return looped;
		}
	}

	Reflection::EnumDesc<Soundscape::ReverbType>::EnumDesc()        // 005bb330
		: EnumDescriptor("ReverbType", typeid(Soundscape::ReverbType))
	{
		addPair(Soundscape::NoReverb, "NoReverb");
		addPair(Soundscape::GenericReverb, "GenericReverb");
		addPair(Soundscape::PaddedCell, "PaddedCell");
		addPair(Soundscape::Room, "Room");
		addPair(Soundscape::Bathroom, "Bathroom");
		addPair(Soundscape::LivingRoom, "LivingRoom");
		addPair(Soundscape::StoneRoom, "StoneRoom");
		addPair(Soundscape::Auditorium, "Auditorium");
		addPair(Soundscape::ConcertHall, "ConcertHall");
		addPair(Soundscape::Cave, "Cave");
		addPair(Soundscape::Arena, "Arena");
		addPair(Soundscape::Hangar, "Hangar");
		addPair(Soundscape::CarpettedHallway, "CarpettedHallway");
		addPair(Soundscape::Hallway, "Hallway");
		addPair(Soundscape::StoneCorridor, "StoneCorridor");
		addPair(Soundscape::Alley, "Alley");
		addPair(Soundscape::Forest, "Forest");
		addPair(Soundscape::City, "City");
		addPair(Soundscape::Mountains, "Mountains");
		addPair(Soundscape::Quarry, "Quarry");
		addPair(Soundscape::Plain, "Plain");
		addPair(Soundscape::ParkingLot, "ParkingLot");
		addPair(Soundscape::SewerPipe, "SewerPipe");
		addPair(Soundscape::UnderWater, "UnderWater");
	}
}

namespace S = RBX::Soundscape;
namespace R = RBX::Reflection;
typedef R::PropertyDescriptor::Functionality F;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template RBX::FactoryProduct<S::SoundService, RBX::Instance, S::sSoundService>::FactoryProduct();
template RBX::FactoryProduct<S::SoundChannel, RBX::Instance, S::sSoundChannel>::FactoryProduct();
template RBX::FactoryProduct<StockSound, S::SoundChannel, sStockSound>::FactoryProduct();
template RBX::DescribedCreatable<S::SoundService, RBX::Instance, S::sSoundService>::DescribedCreatable();
template RBX::DescribedCreatable<S::SoundChannel, RBX::Instance, S::sSoundChannel>::DescribedCreatable();

template const RBX::Name& RBX::Name::declare<S::sSoundService>();
template const RBX::Name& RBX::Name::declare<S::sSoundChannel>();
template const RBX::Name& RBX::Name::declare<sStockSound>();

template R::ClassDescriptor& R::Described<S::SoundService, S::sSoundService,
	RBX::FactoryProduct<S::SoundService, RBX::Instance, S::sSoundService> >::classDescriptor();
template R::ClassDescriptor& R::Described<S::SoundChannel, S::sSoundChannel,
	RBX::FactoryProduct<S::SoundChannel, RBX::Instance, S::sSoundChannel> >::classDescriptor();
template R::ClassDescriptor& R::Described<StockSound, sStockSound,
	RBX::FactoryProduct<StockSound, S::SoundChannel, sStockSound> >::classDescriptor();

template boost::shared_ptr<StockSound> RBX::Creatable<RBX::Instance>::create<StockSound>();
template boost::shared_ptr<SoundServiceStatsItem> RBX::Creatable<RBX::Instance>::create<SoundServiceStatsItem,
	const S::SoundService*>(const S::SoundService*);
template boost::shared_ptr<RBX::Stats::TypedStatsItem<unsigned> > RBX::Creatable<RBX::Instance>::create<
	RBX::Stats::TypedStatsItem<unsigned>, const unsigned*>(const unsigned*);

template R::PropDescriptor<S::SoundChannel, S::SoundId>::PropDescriptor(const char*, const char*,
	S::SoundId (S::SoundChannel::*)() const, void (S::SoundChannel::*)(S::SoundId), F);
template R::PropDescriptor<S::SoundChannel, float>::PropDescriptor(const char*, const char*,
	float (S::SoundChannel::*)() const, void (S::SoundChannel::*)(float), F);
template R::PropDescriptor<S::SoundChannel, int>::PropDescriptor(const char*, const char*,
	int (S::SoundChannel::*)() const, void (S::SoundChannel::*)(int), F);
template R::PropDescriptor<S::SoundChannel, bool>::PropDescriptor(const char*, const char*,
	bool (S::SoundChannel::*)() const, void (S::SoundChannel::*)(bool), F);
template R::PropDescriptor<S::SoundChannel, bool>::PropDescriptor(const char*, const char*,
	bool (S::SoundChannel::*)() const, int, F);
template R::BoundProp<float, 1>::BoundProp(const char*, const char*, float S::SoundService::*,
	void (S::SoundService::*)(const R::PropertyDescriptor&), F);
template R::BoundProp<bool, 1>::BoundProp(const char*, const char*, bool S::SoundChannel::*, F);
template std::auto_ptr<R::TypedPropertyDescriptor<S::ReverbType>::GetSet> R::PropDescriptor<S::SoundService, S::ReverbType>::getset(
	S::ReverbType (S::SoundService::*)() const, void (S::SoundService::*)(const S::ReverbType&));

template const R::EnumDesc<S::ReverbType>& R::EnumDesc<S::ReverbType>::singleton();
template const R::EnumDesc<RBX::SoundType>& R::EnumDesc<RBX::SoundType>::singleton();

template class boost::any::holder<S::SoundId>;
template S::SoundId* boost::any_cast<S::SoundId>(boost::any*);

StockSound::StockSound()
{
	propArchivable.setValue(this, false);
}

namespace RBX
{
	void registerSound()
	{
		Soundscape::SoundChannel::classDescriptor();
		StockSound::classDescriptor();
		Soundscape::SoundService::classDescriptor();
	}

	// INFERRED: sub_005bda60 (placeholder name for 005bda60 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)

	boost::shared_ptr<Object> __stdcall sub_005bda60()
	{
		return Creatable<Instance>::create<BodyPosition>();
	}

	namespace Soundscape
	{
		inline void SoundService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			Listener<RunService, Heartbeat>* listener = this;
			if (oldProvider)
			{
				if (RunService* runService = ServiceProvider::find<RunService>(oldProvider))
					runService->Notifier<RunService, Heartbeat>::removeListener(listener);
			}
			if (statsItem)
			{
				statsItem->setParent(NULL);
				statsItem.reset();
			}
			if (oldProvider)
				closeFmod();
			Listener<RunService, Heartbeat>& listenerRef = *this;
			if (newProvider)
			{
				if (RunService* runService = ServiceProvider::find<RunService>(newProvider))
					runService->Notifier<RunService, Heartbeat>::addListener(&listenerRef);
				openFmod();
				loadStockSounds();
				if (Stats::StatsService* stats = ServiceProvider::create<Stats::StatsService>(newProvider))
				{
					statsItem = Creatable<Instance>::create<SoundServiceStatsItem>(this);
					statsItem->setParent(stats);
				}
			}
		}
	}

	namespace Soundscape
	{
		SoundService::~SoundService()
		{
		}
	}

	namespace Soundscape
	{
		SoundService::SoundService()
			: system(0),
			fmod_version(0),
			stockSounds(),
			dopplerscale(1.0f),
			distancefactor(10.0f),
			rolloffscale(1.0f),
			statsItem(),
			ambientReverb(NoReverb),
			nextGarbageCollectTime(G3D::System::getTick()),
			loadedSounds(),
			loaded3DSounds(),
			mySoundDisabled(false)
		{
			setName("Soundscape");
		}
	}
}

template class RBX::Reflection::BoundFuncDesc<RBX::RunService,void(void),0>;

template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sFunctions>();
