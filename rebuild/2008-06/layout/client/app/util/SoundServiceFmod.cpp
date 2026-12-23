// =============================================================================
// SoundServiceFmod.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/SoundServiceFmod.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/Sound.h"
#include <G3D/System.h>
#include <fmod.hpp>
#include <fmod_errors.h>
#include <stdlib.h>
#include <stdexcept>
#include <G3D/format.h>
#include "util/standardout.h"
#include "util/Math.h"
#include "v8datamodel/DebugSettings.h"

namespace RBX
{
namespace Soundscape
{

void logFmodResult(FMOD_RESULT result);   // 005b87a0 (non-throwing check)

// 005b6fe0 (placeholder func_005b6fe0, 216 B; INFERRED name, util/Sound.cpp checkResult): FMOD_ErrorString
void checkFmodResult(FMOD_RESULT result)
{
	if (result != FMOD_OK)
	{
		std::string message = G3D::format("FMOD %d: %s", result, FMOD_ErrorString(result));
		StandardOut::singleton()->print(MESSAGE_WARNING, message.c_str());
		throw std::runtime_error(message);
	}
}

// 005b87a0 (placeholder func_005b87a0, 215 B; INFERRED name logFmodResult as declared by the sibling sound units; the
void logFmodResult(FMOD_RESULT result)
{
	if (result != FMOD_OK)
	{
		if (DebugSettings::singleton().soundWarnings)
		{
			char err[512];
			strncpy(err, FMOD_ErrorString(result), 512);
			StandardOut::singleton()->print(MESSAGE_WARNING, "FMOD %d: %s", result, err);
		}
	}
}

// 005b70c0 (placeholder func_005b70c0, 193 B; INFERRED name, util/Sound.cpp convert): Math::isDenormal 005dd7b0
bool toFmodVector(const G3D::Vector3& src, FMOD_VECTOR& dst)
{
	G3D::Vector3 filter = src;

	if (Math::isDenormal(filter.x))
		filter.x = 0.0f;
	if (Math::isDenormal(filter.y))
		filter.y = 0.0f;
	if (Math::isDenormal(filter.z))
		filter.z = 0.0f;

	if (Math::isNanInfDenormVector3(filter))
		return false;

	filter = filter.clamp(-5000.0f, 5000.0f);
	dst.x = filter.x;
	dst.y = filter.y;
	dst.z = filter.z;

	return true;
}

void SoundService::update3DSettings()
{
	if (system)
		logFmodResult(system->set3DSettings(dopplerscale, distancefactor, rolloffscale));
}

void SoundService::on3DSettingChanged(const Reflection::PropertyDescriptor&)
{
	update3DSettings();
}

// INFERRED: 005ba2e0 expands Sound::release inline (same TU as Sound.cpp): release the FMOD sound, log, null it.
inline void Sound::release()
{
	if (fmod_sound)
	{
		logFmodResult(fmod_sound->release());
		fmod_sound = NULL;
	}
}

Sound::~Sound()
{
	release();
}

static void releaseSound(const std::pair<const SoundId, boost::shared_ptr<Sound> >& p)
{
	p.second->release();
}

void SoundService::closeFmod()
{
	stockSounds.clear();
	removeAllChildren();
	std::for_each(loadedSounds.begin(), loadedSounds.end(), releaseSound);
	std::for_each(loaded3DSounds.begin(), loaded3DSounds.end(), releaseSound);
	loadedSounds.clear();
	loaded3DSounds.clear();
	if (system)
	{
		logFmodResult(system->release());
		system = NULL;
	}
}

void SoundService::loadStockSounds(SoundType soundType, std::string file)
{
	boost::shared_ptr<SoundChannel> sound = Creatable<Instance>::create<SoundChannel>();
	sound->setName(Reflection::EnumDesc<SoundType>::singleton().convertToString(soundType));
	sound->setSoundId(SoundId::fromAssets(file));
	sound->setParent(this);
	stockSounds[soundType] = sound;
}

void SoundService::gcSounds(std::map<SoundId, boost::shared_ptr<Sound> >& sounds)
{
	for (std::map<SoundId, boost::shared_ptr<Sound> >::iterator it = sounds.begin(); it != sounds.end();)
	{
		if (it->second->refCount == 0 && rand() * (1.0f / RAND_MAX) >= 0.7f)
		{
			it->second->release();
			it = sounds.erase(it);
		}
		else
		{
			++it;
		}
	}
}

boost::shared_ptr<Sound> SoundService::loadSound(SoundId id, bool is3D)
{
	std::map<SoundId, boost::shared_ptr<Sound> >& sounds = is3D ? loaded3DSounds : loadedSounds;
	std::map<SoundId, boost::shared_ptr<Sound> >::iterator it = sounds.find(id);
	if (it != sounds.end())
		return it->second;
	boost::shared_ptr<Sound> sound(new Sound(system, id, is3D));
	sounds[id] = sound;
	return sound;
}

}
}
