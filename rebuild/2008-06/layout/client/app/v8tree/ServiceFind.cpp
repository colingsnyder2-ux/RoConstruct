// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/ChangeHistoryService.h"
#include "util/Sound.h"
#include "v8datamodel/Visit.h"
#include "Network/Server2008.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"

namespace RBX
{
	template ChangeHistoryService* ServiceProvider::find<ChangeHistoryService>() const;
	template Visit* ServiceProvider::find<Visit>() const;
	template RunService* ServiceProvider::find<RunService>() const;
	template Soundscape::SoundService* ServiceProvider::find<Soundscape::SoundService>() const;

	template Network::Server* ServiceProvider::find<Network::Server>() const;
}
