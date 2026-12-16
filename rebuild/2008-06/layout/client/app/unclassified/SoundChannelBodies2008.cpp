// =============================================================================
// SoundChannelBodies2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/SoundChannelBodies2008.cpp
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

#include <fmod.hpp>
#include "util/NativeContentProvider.h"
#include "v8datamodel/GameSettings.h"
#include "SoundChannel/SoundChannel.h"
#include "v8datamodel/Workspace.h"
#include "util/standardout.h"
#include <stdexcept>

namespace RBX
{
	namespace Soundscape
	{
		// INFERRED: names. 005b87a0 logs a failed FMOD result through StandardOut (no throw); 005b6fe0 formats the same
		void logFmodResult(FMOD_RESULT result);   // 005b87a0
		void checkFmodResult(FMOD_RESULT result); // 005b6fe0

		// INFERRED: name. 005bc6c0 is the stdcall FMOD channel callback (ret 0x14) registered by playSound; it reads the
		FMOD_RESULT F_CALLBACK soundChannelCallback(FMOD_CHANNEL* channel, FMOD_CHANNEL_CALLBACKTYPE type, int command,
			unsigned int commanddata1, unsigned int commanddata2); // 005bc6c0

		extern Reflection::PropDescriptor<SoundChannel, int> playCountProperty; // 00977010
		extern Reflection::PropDescriptor<SoundChannel, bool> loopedProperty;   // 00977118

		// dedup: RBX::Soundscape::SoundChannel::releaseChannel defined in client_app_util_Sound.cpp.obj

		FMOD::Sound* Sound::get(const Instance* context)
		{
			if (!fmod_sound)
			{
				boost::shared_ptr<const std::string> data = ServiceProvider::create<ContentProvider>(context)->sub_00562730(id);
				if (!data)
					return NULL;

				FMOD_MODE mode = is3D ? FMOD_3D : 0;
				mode |= FMOD_OPENMEMORY | (GameSettings::singleton().softwareSound ? FMOD_SOFTWARE : FMOD_HARDWARE);

				FMOD_CREATESOUNDEXINFO info;
				memset(&info, 0, sizeof(FMOD_CREATESOUNDEXINFO));
				info.cbsize = sizeof(FMOD_CREATESOUNDEXINFO);
				info.length = data->size();

				checkFmodResult(system->createSound(data->c_str(), mode, &info, &fmod_sound));
			}
			return fmod_sound;
		}

		SoundId SoundChannel::getSoundId() const
		{
			return soundId;
		}

		Reflection::PropDescriptor<SoundChannel, SoundId> soundIdProperty(
			"SoundId",
			"Data",
			&SoundChannel::getSoundId,
			&SoundChannel::setSoundId,
			Reflection::PropertyDescriptor::STANDARD); // 00977064
		static Reflection::PropDescriptor<SoundChannel, bool> isPlayingProperty(
			"IsPlaying",
			"Data",
			&SoundChannel::isPlaying,
			NULL,
			Reflection::PropertyDescriptor::UI);
		// INFERRED: object name.
		static Reflection::PropDescriptor<SoundChannel, bool> isPausedProperty(
			"IsPaused",
			"Data",
			&SoundChannel::isPaused,
			NULL,
			Reflection::PropertyDescriptor::UI);

		// 005bc610 (INFERRED name, see SoundChannel.h): sound enabled (SoundService::soundDisabled 00976fc9, the channel

		// dedup: RBX::Soundscape::SoundChannel::onServiceProvider defined in client_app_util_Sound.cpp.obj

		// dedup: RBX::Soundscape::SoundChannel::updateLooped defined in client_app_util_Sound.cpp.obj

		// dedup: RBX::Soundscape::SoundChannel::setLooped defined in client_app_util_Sound.cpp.obj

		// dedup: RBX::Soundscape::SoundChannel::play defined in client_app_util_Sound.cpp.obj

		// dedup: RBX::Soundscape::SoundChannel::pause defined in client_app_util_Sound.cpp.obj

		// dedup: RBX::Soundscape::SoundChannel::stop defined in client_app_util_Sound.cpp.obj

		// dedup: RBX::Soundscape::SoundChannel::setPlayCount defined in client_app_util_Sound.cpp.obj

		// dedup: RBX::Soundscape::SoundChannel::onEvent defined in client_app_util_Sound.cpp.obj

	}

	namespace Soundscape
	{
		// dedup: RBX::Soundscape::SoundChannel::updateListenState defined in client_app_util_Sound.cpp.obj

	}
}
