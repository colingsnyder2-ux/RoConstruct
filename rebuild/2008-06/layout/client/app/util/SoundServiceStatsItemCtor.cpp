// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Sound.h"
#include "v8datamodel/Stats.h"

SoundServiceStatsItem::SoundServiceStatsItem(const RBX::Soundscape::SoundService* service)
    : service(service),
      currentalloced(0),
      maxalloced(0)
{
	setName("Sound");
	createBoundMemChildItem("Current", currentalloced);
	createBoundMemChildItem("Max", maxalloced);
	createBoundChildItem("# Sounds", numSounds);
	createBoundChildItem("# Unused", numUnusedSounds);
}
