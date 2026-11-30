// =============================================================================
// SizeCheck.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/unclassified/SizeCheck.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
