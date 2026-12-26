// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/ChangeHistoryService.h"
#include "util/Sound.h"
#include "v8datamodel/Visit.h"
#include "Network/Server2008.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/TimerService.h"

namespace RBX
{
	template ChangeHistoryService* ServiceProvider::find<ChangeHistoryService>() const;
	template Visit* ServiceProvider::find<Visit>() const;
	template RunService* ServiceProvider::find<RunService>() const;
	template Soundscape::SoundService* ServiceProvider::find<Soundscape::SoundService>() const;

	template Network::Server* ServiceProvider::find<Network::Server>() const;
}

namespace RBX
{
	template ContentProvider* ServiceProvider::find<ContentProvider>() const; // 0041ed60
}

namespace RBX
{
	template StarterPackService* ServiceProvider::find<StarterPackService>() const; // 00490d70
	template TimerService* ServiceProvider::find<TimerService>() const;             // 00490f10
}
