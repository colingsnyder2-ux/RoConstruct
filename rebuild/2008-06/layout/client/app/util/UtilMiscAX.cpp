// =============================================================================
// Sound__OgreAuto_RBX_Soundscape_SoundService.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Sound__OgreAuto_RBX_Soundscape_SoundService.cpp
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

#include "util/Sound.h"

namespace RBX
{
namespace Soundscape
{
void SoundService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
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
}

namespace RBX
{
namespace Soundscape
{
SoundService::~SoundService()
{
}
}
}

namespace RBX
{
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
