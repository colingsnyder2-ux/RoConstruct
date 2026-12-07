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

// removed: dead (OPT:REF), no original identity: SoundChannel::releaseChannel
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

		extern Reflection::PropDescriptor<SoundChannel, SoundId> soundIdProperty; // 00977064

// removed: dead (OPT:REF), no original identity: SoundChannel::setPlayCount
// removed: dead (OPT:REF), no original identity: SoundChannel::onAncestorChanged
	}
}

namespace RBX {
namespace Soundscape {
// removed: dead (OPT:REF), no original identity: SoundChannel::updateListenState
}
}

#include "util/StandardOut.h"

namespace RBX {
namespace Soundscape {

void logFmodResult(FMOD_RESULT result);   // 005b87a0 (non-throwing check)
void checkFmodResult(FMOD_RESULT result); // 005b6fe0 (throwing check)

void SoundService::openFmod()
{
	if (soundDisabled || mySoundDisabled || !GameSettings::singleton().soundEnabled)
		return;
	try
	{
		checkFmodResult(FMOD::System_Create(&system));
		checkFmodResult(system->getVersion(&fmod_version));
		if (fmod_version < 0x41406) // INFERRED: FMOD_VERSION of the 4.14.06 SDK the client linked (cmp [edi], 0x41406 at 005ba0e6); the tree header says 4.08.08
			throw std::runtime_error("Incorrect FMODEX DLL version");
		int driver = -1;
		logFmodResult(system->getDriver(&driver));
		if (driver < 0)
			StandardOut::singleton()->print(MESSAGE_WARNING, "No active sound driver detected");
		FMOD_CAPS caps;
		FMOD_SPEAKERMODE speakerMode;
		checkFmodResult(system->getDriverCaps(0, &caps, NULL, NULL, &speakerMode));
		checkFmodResult(system->setSpeakerMode(speakerMode));
		if ((caps & FMOD_CAPS_HARDWARE_EMULATED) != 0)
		{
			StandardOut::singleton()->print(MESSAGE_WARNING, "The acceleration slider in the Sound Control Panel set to 'off'");
			checkFmodResult(system->setDSPBufferSize(1024, 10));
		}
		if (system->init(100, 0, NULL) == FMOD_ERR_OUTPUT_CREATEBUFFER)
		{
			StandardOut::singleton()->print(MESSAGE_WARNING, "The speaker mode selected isn't supported by this soundcard.  Using Stereo");
			checkFmodResult(system->setSpeakerMode(FMOD_SPEAKERMODE_STEREO));
			checkFmodResult(system->init(100, 0, NULL));
		}
		update3DSettings();
		if (ambientReverb != NoReverb)
			updateAmbientReverb();
	}
	catch (std::exception&)
	{
		if (system)
		{
			logFmodResult(system->release());
			system = NULL;
		}
	}
}

}
}

#include "fmod.hpp"

bool convert(const G3D::Vector3&, FMOD_VECTOR&);
namespace RBX { namespace Soundscape {
void logFmodResult(FMOD_RESULT);
// SoundChannel ctor 005bc480, dtor 005b7680 and onChannelEnd 005bc670 are exact in SoundChannelRecovery.cpp;
// they are not repeated here.
// 005b9920
void SoundChannel::update3D(FMOD::Channel* channel) {
    if (is3D && part) {
        FMOD_VECTOR pos;
        if (!convert(part->getCoordinateFrame().translation, pos)) return;
        FMOD_VECTOR vel;
        if (!convert(part->getVelocity().linear, vel)) return;
        logFmodResult(channel->set3DAttributes(&pos, &vel));
    }
}
}}

// 2008-06 native Soundscape::SoundService::soundDisabled (inactive): bool 00976fc9 (.bss, 0; openFmod 005ba060 tests it).

namespace RBX
{
	namespace Soundscape
	{
		bool SoundService::soundDisabled = false;
	}
}

namespace RBX { namespace Soundscape {
void logFmodResult(FMOD_RESULT);
SoundChannel::~SoundChannel() {}
SoundChannel::SoundChannel()
    : fmod_channel(0), volume(0.5f), playOnRemove(false), is3D(false), looped(false),
      soundDisabled(false), playCount(-1), part(0)
{
    setName("Sound");
}
void SoundChannel::onChannelEnd()
{
    if (fmod_channel) {
        logFmodResult(fmod_channel->setUserData(0));
        fmod_channel = 0;
    }
    if (sound) {
        --sound->refCount;
        sound.reset();
    }
    updateListenState();
}
}}

#include "axis-vector-negation/G3D/Vector3.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/Stats.h"
#include <g3d/system.h>

namespace RBX {
namespace Soundscape {
void SoundService::loadStockSounds()
		{
			stockSounds.clear();
			removeAllChildren();
			loadStockSounds(BOING_SOUND, "Sounds\\bass.wav");
			loadStockSounds(BOMB_SOUND, "Sounds\\collide.wav");
			loadStockSounds(BREAK_SOUND, "Sounds\\glassbreak.wav");
			loadStockSounds(CLICK_SOUND, "Sounds\\switch.wav");
			loadStockSounds(CLOCK_SOUND, "Sounds\\clickfast.wav");
			loadStockSounds(RUBBERBAND_SOUND, "Sounds\\Rubber band sling shot.wav");
			loadStockSounds(PAGE_SOUND, "Sounds\\pageturn.wav");
			loadStockSounds(PING_SOUND, "Sounds\\electronicpingshort.wav");
			loadStockSounds(SNAP_SOUND, "Sounds\\snap.wav");
			loadStockSounds(SPLAT_SOUND, "Sounds\\splat.wav");
			loadStockSounds(STEP_SOUND, "Sounds\\SWITCH3.wav");
			loadStockSounds(STEP_ON_SOUND, "Sounds\\flashbulb.wav");
			loadStockSounds(SWOOSH_SOUND, "Sounds\\swoosh.wav");
			loadStockSounds(VICTORY_SOUND, "Sounds\\victory.wav");
		}
}
}

// 2008-06 template members of the util/Sound.cpp / reflection run (inactive):
//   Name::callDoDeclare<sDebugSettings>() 005b83c0 (5 B jmp to doDeclare 005b7800);
//   BoundFuncDesc<SoundChannel, void(), 0>::execute 005bc100 and BoundFuncDesc<ChangeHistoryService, void(), 0>::execute
//   0058b090 (both: dynamic_cast the instance, call the stored member-function pointer).
#include "reflection/reflection.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/DebugSettings.h"

template void RBX::Name::callDoDeclare<RBX::sDebugSettings>();
template class RBX::Reflection::BoundFuncDesc<RBX::Soundscape::SoundChannel, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::ChangeHistoryService, void(), 0>;
