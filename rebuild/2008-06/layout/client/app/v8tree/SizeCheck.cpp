// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <cstddef>
#include "v8tree/Instance.h"
#include "v8datamodel/Stats.h"
#include "util/Sound.h"

static char check_instance[sizeof(RBX::Instance) == 0x130 ? 1 : -1];
static char check_name_offset[offsetof(RBX::Instance, name) == 0x110 ? 1 : -1];
static char check_stats_item[sizeof(RBX::Stats::Item) == 0x158 ? 1 : -1];
static char check_val_offset[offsetof(RBX::Stats::Item, val) == 0x130 ? 1 : -1];
static char check_svalue_offset[offsetof(RBX::Stats::Item, sValue) == 0x138 ? 1 : -1];
static char check_sound_stats_item[sizeof(::SoundServiceStatsItem) == 0x170 ? 1 : -1];
static char check_service_offset[offsetof(::SoundServiceStatsItem, service) == 0x158 ? 1 : -1];
