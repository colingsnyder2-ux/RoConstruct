#include "util/ContentProvider.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Stats.h"
#include <cstddef>
#define private public
#include "util/Sound.h"
#undef private

typedef RBX::Soundscape::SoundService SoundService;
static char check_system[offsetof(SoundService, system) == 0x134 ? 1 : -1];
static char check_version[offsetof(SoundService, fmod_version) == 0x138 ? 1 : -1];
static char check_sounds[offsetof(SoundService, loadedSounds) == 0x180 ? 1 : -1];
static char check_sounds3d[offsetof(SoundService, loaded3DSounds) == 0x1a0 ? 1 : -1];
static char check_current[offsetof(SoundServiceStatsItem, currentalloced) == 0x15c ? 1 : -1];
static char check_maximum[offsetof(SoundServiceStatsItem, maxalloced) == 0x160 ? 1 : -1];
static char check_count[offsetof(SoundServiceStatsItem, numSounds) == 0x164 ? 1 : -1];
static char check_unused[offsetof(SoundServiceStatsItem, numUnusedSounds) == 0x168 ? 1 : -1];
