// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/openrbx/Client/fmod/api/inc
// 2008-06 native SoundChannel members of the util/Sound.cpp unit (inactive).
// Declarations: native-headers/SoundChannel/SoundChannel.h, the unit-local redeclaration of util/Sound.h (Sound::get
// takes the context; the extra private member 005bc610; isPaused defined in the class) plus the FMOD Ex API subset.
// Class layout as util/Sound.h, confirmed by the original accesses: Listener<RunService, Heartbeat> base +0x130,
// sound +0x134/+0x138, fmod_channel +0x13c, soundId +0x140, volume +0x160, playOnRemove +0x164, the bit fields at
// +0x165 (is3D bit 0, looped bit 1, soundDisabled bit 2), playCount +0x168, part +0x16c.
// Property descriptors referenced by address: playCountProperty 00977010, loopedProperty 00977118.
// NativeContentProvider.h first: it declares the 2008 ContentProvider (ContentProvider::sub_00562730) and consumes
// the donor util/ContentProvider.h include (ContentId) that SoundChannel.h repeats.
// The FMOD Ex SDK header (as AppUnit5B4SoundReflection.cpp uses it) ahead of SoundChannel.h's API subset: Sound::get
// needs System::createSound and FMOD_CREATESOUNDEXINFO, which the subset does not declare.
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
		// message and throws std::runtime_error. Both are cdecl, one FMOD_RESULT argument (add esp, 4 at every call).
		void logFmodResult(FMOD_RESULT result);   // 005b87a0
		void checkFmodResult(FMOD_RESULT result); // 005b6fe0

		// INFERRED: name. 005bc6c0 is the stdcall FMOD channel callback (ret 0x14) registered by playSound; it reads the
		// channel user data (FMOD_Channel_GetUserData) and forwards to SoundChannel 005bc670.
		FMOD_RESULT F_CALLBACK soundChannelCallback(FMOD_CHANNEL* channel, FMOD_CHANNEL_CALLBACKTYPE type, int command,
			unsigned int commanddata1, unsigned int commanddata2); // 005bc6c0

		extern Reflection::PropDescriptor<SoundChannel, int> playCountProperty; // 00977010
		extern Reflection::PropDescriptor<SoundChannel, bool> loopedProperty;   // 00977118

		// dedup: RBX::Soundscape::SoundChannel::releaseChannel defined in client_app_util_Sound.cpp.obj













		// 005bc6f0 Sound::get(const Instance* context): fmod_sound +0, system +4, id +0xc, is3D +0x2c. The content comes
		// from the context's ContentProvider (create 00465210, 00562730); createSound 0069fc54 result through
		// checkFmodResult 005b6fe0. GameSettings::singleton() 0044bee0 softwareSound +0x139. Shape: openrbx 2007
		// util/Sound.cpp Sound::get (2008 takes the context, see SoundChannel.h difference 1).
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

		Reflection::PropDescriptor<SoundChannel, SoundId> soundIdProperty("SoundId", "Data", &SoundChannel::getSoundId, &SoundChannel::setSoundId, Reflection::PropertyDescriptor::STANDARD); // 00977064
		static Reflection::PropDescriptor<SoundChannel, bool> isPlayingProperty("IsPlaying", "Data", &SoundChannel::isPlaying, NULL, Reflection::PropertyDescriptor::UI);
		// 00977048, initializer 007f5420 (after IsPlaying 007f53f0): "IsPaused" 008383f4 / "Data", getter isPaused 005b6960, no setter, flags 1.
		// INFERRED: object name.
		static Reflection::PropDescriptor<SoundChannel, bool> isPausedProperty("IsPaused", "Data", &SoundChannel::isPaused, NULL, Reflection::PropertyDescriptor::UI);

		// 005bc610 (INFERRED name, see SoundChannel.h): sound enabled (SoundService::soundDisabled 00976fc9, the channel
		// bit, GameSettings::singleton() 0044bee0 soundEnabled +0x138) -> ask the context's ContentProvider (create
		// 00465210) for soundId (00562730); the returned shared_ptr temporary is released at once (00600660).
		// dedup: RBX::Soundscape::SoundChannel::preloadSound defined in client_app_util_Sound.cpp.obj









		// 005bd360: ContentId operator!= 0055bd60, the inline ContentId assignment (string operator= + mimeTypePtr at
		// +0x1c), preloadSound 005bc610, releaseChannel expanded inline, raisePropertyChanged(SoundId 00977064).
		// dedup: RBX::Soundscape::SoundChannel::setSoundId defined in client_app_util_Sound.cpp.obj










		// dedup: RBX::Soundscape::SoundChannel::onServiceProvider defined in client_app_util_Sound.cpp.obj




		// dedup: RBX::Soundscape::SoundChannel::updateLooped defined in client_app_util_Sound.cpp.obj











		// dedup: RBX::Soundscape::SoundChannel::setLooped defined in client_app_util_Sound.cpp.obj









		// dedup: RBX::Soundscape::SoundChannel::play defined in client_app_util_Sound.cpp.obj






		// dedup: RBX::Soundscape::SoundChannel::pause defined in client_app_util_Sound.cpp.obj











		// dedup: RBX::Soundscape::SoundChannel::stop defined in client_app_util_Sound.cpp.obj















		// dedup: RBX::Soundscape::SoundChannel::setPlayCount defined in client_app_util_Sound.cpp.obj













		// dedup: RBX::Soundscape::SoundChannel::onEvent defined in client_app_util_Sound.cpp.obj





		// 005bceb0 + catch funclet 005bd0ad (ends 005bd0e8, returns 005bcf23): 569 bytes, identical with relocations
		// masked; the function table sizes the owner at 511 bytes without the funclet, so the proof finds no candidate.
		// The early soundDisabled test sits before the try state store (mov [ebp-4], 0) and re-reads memory, so it is
		// outside the try. The handler prints e.what() as MESSAGE_ERROR (push 3) with no format string.
		// dedup: RBX::Soundscape::SoundChannel::playSound defined in client_app_util_Sound.cpp.obj

















































		// 005bd890: identical with relocations masked (370 bytes). Original references: findServiceProvider 004898d0,
		// find<RunService> 00452c80 (callDoGetClassIndex<RunService> 00450860), removeListener 005e5a80, stop 005bd590,
		// Instance::onAncestorChanged 0055acc0, __RTDynamicCast to PartInstance, updateListenState 005bc5b0,
		// create<SoundService> 004531e0, preloadSound 005bc610, playSound 005bceb0, find<Workspace> 00490af0,
		// isDescendentOf 00422ae0, releaseChannel 005b97f0. The listener pointer (this ? this+0x130 : 0) is computed
		// before the first oldProvider test, so the disconnect is its own statement through the null-checking
		// ServiceProvider::find<RunService>(const ServiceProvider*).
		// dedup: RBX::Soundscape::SoundChannel::onAncestorChanged defined in client_app_util_Sound.cpp.obj















































	}
}

namespace RBX {
namespace Soundscape {
// dedup: RBX::Soundscape::SoundChannel::updateListenState defined in client_app_util_Sound.cpp.obj
















}
}

