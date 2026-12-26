// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <fmod.hpp>
#include "util/NativeContentProvider.h"
#include "v8datamodel/GameSettings.h"
#include "SoundChannel/SoundChannel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/DebugSettings.h"
#include <fmod_errors.h>
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "reflection/Metadata.h"
#include "v8tree/Service.inl"
#include "reflection/type.inl"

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

		void SoundChannel::releaseChannel() // 005b97f0
		{
			if (fmod_channel)
			{
				logFmodResult(fmod_channel->setUserData(0));
				fmod_channel = 0;
			}
			if (sound)
			{
				sound->refCount--;
				sound.reset();
			}
		}

		extern Reflection::PropDescriptor<SoundChannel, SoundId> soundIdProperty; // 00977064

		// 005bc610 (INFERRED name, see SoundChannel.h): sound enabled (SoundService::soundDisabled 00976fc9, the channel
		void SoundChannel::preloadSound() // 005bc610
		{
			if (SoundService::soundDisabled || soundDisabled)
				return;
			if (!GameSettings::singleton().soundEnabled)
				return;
			if (ContentProvider* provider = ServiceProvider::create<ContentProvider>(this))
				provider->sub_00562730(soundId);
		}

		void SoundChannel::setSoundId(SoundId value) // 005bd360
		{
			if (soundId != value)
			{
				soundId = value;
				preloadSound();
				releaseChannel();
				raisePropertyChanged(soundIdProperty);
			}
		}

		void SoundChannel::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider) // 005b9840
		{
			releaseChannel();
		}

		void SoundChannel::updateLooped() // 005b9890
		{
			if (fmod_channel)
			{
				FMOD_MODE mode;
				logFmodResult(fmod_channel->getMode(&mode));
				mode = (mode | (looped ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF)) & (looped ? ~FMOD_LOOP_OFF : ~FMOD_LOOP_NORMAL);
				logFmodResult(fmod_channel->setMode(mode));
				logFmodResult(fmod_channel->setLoopCount(looped ? -1 : 0));
			}
		}

		void SoundChannel::setLooped(bool value) // 005bd4b0
		{
			if (looped != value)
			{
				looped = value;
				updateLooped();
				raisePropertyChanged(loopedProperty);
			}
		}

		void SoundChannel::play() // 005bd4f0
		{
			playSound(this);
			playCount = std::max(playCount + 1, 1);
			raisePropertyChanged(playCountProperty);
		}

		void SoundChannel::pause() // 005bd540
		{
			if (fmod_channel)
				logFmodResult(fmod_channel->setPaused(true));
			updateListenState();
			if (playCount != 0)
			{
				playCount = 0;
				raisePropertyChanged(playCountProperty);
			}
		}

		void SoundChannel::stop() // 005bd590
		{
			if (fmod_channel)
			{
				logFmodResult(fmod_channel->setUserData(0));
				logFmodResult(fmod_channel->stop());
				fmod_channel = 0;
			}
			updateListenState();
			if (playCount != -1)
			{
				playCount = -1;
				raisePropertyChanged(playCountProperty);
			}
		}

		void SoundChannel::setPlayCount(int value) // 005bda10
		{
			if (value == -1)
				stop();
			else if (value == 0)
				pause();
			else if (value > playCount)
			{
				playSound(this);
				playCount = value;
				raisePropertyChanged(playCountProperty);
			}
		}

		void SoundChannel::onEvent(const RunService*, Heartbeat) // 005ba3d0
		{
			if (!isPaused())
				update3D(fmod_channel);
		}

		void SoundChannel::playSound(Instance* context) // 005bceb0
		{
			if (soundDisabled)
				return;

			try
			{
				if (looped && fmod_channel)
				{
					bool playing;
					if (fmod_channel->isPlaying(&playing) != FMOD_ERR_INVALID_HANDLE && playing)
					{
						checkFmodResult(fmod_channel->setPaused(false));
						return;
					}
				}

				SoundService* service = ServiceProvider::create<SoundService>(context);
				if (!service)
					return;
				if (!service->system)
				{
					soundDisabled = true;
					return;
				}

				releaseChannel();
				is3D = part != NULL;
				sound = service->loadSound(soundId, is3D);
				sound->refCount++;

				FMOD::Sound* fmodSound = sound->get(context);
				if (!fmodSound)
					return;

				checkFmodResult(service->system->playSound(FMOD_CHANNEL_FREE, fmodSound, true, &fmod_channel));
				updateLooped();
				update3D(fmod_channel);
				checkFmodResult(fmod_channel->setVolume(volume));
				checkFmodResult(fmod_channel->setUserData(this));
				checkFmodResult(fmod_channel->setCallback(FMOD_CHANNEL_CALLBACKTYPE_END, soundChannelCallback, 0));
				checkFmodResult(fmod_channel->setPaused(false));
				updateListenState();
			}
			catch (std::exception& e)
			{
				StandardOut::singleton()->print(MESSAGE_ERROR, e.what());
			}
		}

		void SoundChannel::onAncestorChanged(const AncestorChanged& event) // 005bd890
		{
			const ServiceProvider* oldProvider = ServiceProvider::findServiceProvider(event.oldParent);
			const ServiceProvider* newProvider = ServiceProvider::findServiceProvider(event.newParent);

			Notifier<RunService, Heartbeat>::disconnect(ServiceProvider::find<RunService>(oldProvider), this);
			if (oldProvider)
			{
				if (looped)
					stop();
				releaseChannel();
			}

			Instance::onAncestorChanged(event);

			if (event.child == this)
			{
				part = dynamic_cast<PartInstance*>(event.newParent);
				updateListenState();
			}

			if (newProvider)
			{
				SoundService* service = newProvider->create<SoundService>();
				if (service && service->system)
				{
					soundDisabled = false;
					preloadSound();
					updateListenState();
					if (playCount > 0)
						playSound(this);
				}
			}

			if (oldProvider)
			{
				Workspace* oldWorkspace = oldProvider->find<Workspace>();
				if (oldWorkspace && (event.oldParent == oldWorkspace || event.oldParent->isDescendentOf(oldWorkspace)))
				{
					Workspace* newWorkspace = ServiceProvider::find<Workspace>(newProvider);
					if (newWorkspace && (event.newParent == newWorkspace || event.newParent->isDescendentOf(newWorkspace)))
						return;
					if (playOnRemove)
						playSound(event.oldParent);
					releaseChannel();
				}
			}
		}
	}

	namespace Soundscape
	{
		void SoundChannel::updateListenState()
		{
			if (part != 0 && is3D && fmod_channel != 0)
			{
				Listener<RunService, Heartbeat>* self = this;
				RunService* runService = ServiceProvider::create<RunService>(this);
				if (runService)
					runService->Notifier<RunService, Heartbeat>::addListener(self);
			}
			else
			{
				Listener<RunService, Heartbeat>* self = this;
				RunService* runService = ServiceProvider::create<RunService>(this);
				if (runService)
					runService->Notifier<RunService, Heartbeat>::removeListener(self);
			}
		}
	}

	namespace Soundscape
	{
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

bool convert(const G3D::Vector3&, FMOD_VECTOR&);
namespace RBX { namespace Soundscape {
		void logFmodResult(FMOD_RESULT);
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

namespace RBX
{
	namespace Soundscape
	{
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

namespace RBX
{
namespace Soundscape
{
Sound::Sound(FMOD::System* system, RBX::Soundscape::SoundId id, bool is3D)
    : fmod_sound(0),
      system(system),
      refCount(0),
      id(id),
      is3D(is3D)
{
}
}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void RBX::Name::callDoDeclare<RBX::sDebugSettings>();
template class RBX::Reflection::BoundFuncDesc<RBX::Soundscape::SoundChannel, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::ChangeHistoryService, void(), 0>;

namespace RBX
{
	namespace Soundscape
	{
		void logFmodResult(FMOD_RESULT result);   // 005b87a0 (non-throwing check)

		ReverbType SoundService::getAmbientReverb() const
		{
			return ambientReverb;
		}

	}
}

namespace RBX { namespace Soundscape {
void SoundService::playSound(SoundType type) {
    std::map<SoundType, boost::shared_ptr<SoundChannel> >::iterator it = stockSounds.find(type);
    if (it != stockSounds.end()) it->second->play();
}
} }

template class boost::shared_ptr<RBX::Soundscape::SoundChannel>;
template class std::_Tree<std::_Tmap_traits<enum RBX::SoundType,boost::shared_ptr<RBX::Soundscape::SoundChannel>,std::less<enum RBX::SoundType>,std::allocator<std::pair<enum RBX::SoundType const ,boost::shared_ptr<RBX::Soundscape::SoundChannel> > >,0> >;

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

	}

}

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

	if (Math::isInvalidVector3(filter))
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

namespace RBX
{
namespace Soundscape
{
void __thiscall SoundService::setAmbientReverb(const ReverbType& value)
{
	if (value != ambientReverb)
	{
		ambientReverb = value;
		raisePropertyChanged(prop_AmbientReverb);
		updateAmbientReverb();
	}
}

}
}

namespace RBX { namespace Soundscape {
void logFmodResult(FMOD_RESULT);
static Reflection::PropDescriptor<SoundChannel, float> sound_desc_Volume(
    "Volume",
    "Data",
    &SoundChannel::getVolume,
    &SoundChannel::setVolume,
    Reflection::PropertyDescriptor::STANDARD);
void SoundChannel::setVolume(float value)
{
    value = G3D::clamp(value, 0.0f, 1.0f);
    if (volume != value) {
        volume = value;
        if (fmod_channel)
            logFmodResult(fmod_channel->setVolume(volume));
        raisePropertyChanged(sound_desc_Volume);
    }
}
}}

namespace RBX { namespace Reflection {
template<> Soundscape::SoundId& Value::genericConvert<Soundscape::SoundId>() {
    Soundscape::SoundId* id = boost::any_cast<Soundscape::SoundId>(&value);
    if (id) return *id;
    if (isType<std::string>()) {
        Soundscape::SoundId v;
        if (StringConverter<Soundscape::SoundId>::convertToValue(*boost::any_cast<std::string>(&value),v)) {
            value = v;
            _type = &Type::singleton<Soundscape::SoundId>();
            return *boost::any_cast<Soundscape::SoundId>(&value);
        }
    }
    const Type& dst = Type::singleton<Soundscape::SoundId>(); throw std::runtime_error(G3D::format("Unable to cast %s to %s", _type->tag.c_str(), dst.tag.c_str()));
}

}}

template std::_Tree_nod<std::_Tmap_traits<RBX::Soundscape::SoundId,boost::shared_ptr<RBX::Soundscape::Sound>,std::less<RBX::Soundscape::SoundId>,std::allocator<std::pair<RBX::Soundscape::SoundId const ,boost::shared_ptr<RBX::Soundscape::Sound> > >,0> >::_Node * std::_Tree<std::_Tmap_traits<RBX::Soundscape::SoundId,boost::shared_ptr<RBX::Soundscape::Sound>,std::less<RBX::Soundscape::SoundId>,std::allocator<std::pair<RBX::Soundscape::SoundId const ,boost::shared_ptr<RBX::Soundscape::Sound> > >,0> >::_Buynode(
	std::_Tree_nod<std::_Tmap_traits<RBX::Soundscape::SoundId,boost::shared_ptr<RBX::Soundscape::Sound>,std::less<RBX::Soundscape::SoundId>,std::allocator<std::pair<RBX::Soundscape::SoundId const ,boost::shared_ptr<RBX::Soundscape::Sound> > >,0> >::_Node *,
	std::_Tree_nod<std::_Tmap_traits<RBX::Soundscape::SoundId,boost::shared_ptr<RBX::Soundscape::Sound>,std::less<RBX::Soundscape::SoundId>,std::allocator<std::pair<RBX::Soundscape::SoundId const ,boost::shared_ptr<RBX::Soundscape::Sound> > >,0> >::_Node *,
	std::_Tree_nod<std::_Tmap_traits<RBX::Soundscape::SoundId,boost::shared_ptr<RBX::Soundscape::Sound>,std::less<RBX::Soundscape::SoundId>,std::allocator<std::pair<RBX::Soundscape::SoundId const ,boost::shared_ptr<RBX::Soundscape::Sound> > >,0> >::_Node *,
	std::pair<RBX::Soundscape::SoundId const ,boost::shared_ptr<RBX::Soundscape::Sound> > const &,
	char);

namespace RBX
{
	namespace Soundscape
	{
		double gcIntervalSeconds = 5.0;

		void logFmodResult(FMOD_RESULT result);
		bool toFmodVector(const G3D::Vector3& value, FMOD_VECTOR& out);

		void SoundService::garbageCollectSounds()
		{
			if (G3D::System::getTick() < nextGarbageCollectTime)
				return;
			gcSounds(loadedSounds);
			gcSounds(loaded3DSounds);
			nextGarbageCollectTime = G3D::System::getTick() + gcIntervalSeconds;
		}

		void SoundService::onEvent(const RunService*, Heartbeat)
		{
			if (system)
			{
				if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
				{
					if (Camera* camera = workspace->getCamera())
					{
						G3D::CoordinateFrame cf = camera->getCameraCoordinateFrame();
						FMOD_VECTOR pos;
						if (toFmodVector(cf.translation, pos))
						{
							FMOD_VECTOR forward;
							if (toFmodVector(-cf.lookVector(), forward))
							{
								FMOD_VECTOR up;
								if (toFmodVector(cf.upVector(), up))
								{
									FMOD_VECTOR vel;
									vel.x = vel.y = vel.z = 0;
									if (PVInstance* pv = dynamic_cast<PVInstance*>(camera->getCameraSubjectInstance()))
									{
										if (PartInstance* part = pv->getPrimaryPart())
											toFmodVector(part->getLinearVelocity(), vel);
									}
									logFmodResult(system->set3DListenerAttributes(0, &pos, &vel, &forward, &up));
								}
							}
						}
					}
				}

				garbageCollectSounds();
				logFmodResult(system->update());
			}
		}

	}
}

namespace RBX { namespace Reflection {
// 005863e0
}}

// 0040d290

namespace RBX {
template<> template<>
inline boost::shared_ptr<DHTMLWindowService> Creatable<Instance>::create<DHTMLWindowService>() // dnr: inline (select-any) so the header-side implicit copies and this one fold (LNK4006 dup cut)
{
	return boost::shared_ptr<DHTMLWindowService>(new DHTMLWindowService(), Deleter());
}

}

// 0040d390

namespace RBX {
namespace Reflection {
template ContentId Value::get<ContentId>() const;
}
}
namespace RBX {
template boost::shared_ptr<Reflection::Metadata::Events> Creatable<Instance>::create<Reflection::Metadata::Events>();
}
template class RBX::Reflection::BoundFuncDesc<class RBX::Soundscape::SoundChannel,void __cdecl(void),0>;
template class RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>;
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(char const*, char const*, RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)() const, void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(char const*, char const*, RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)() const, void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(char const*, char const*, RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)(), void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(char const*, char const*, RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)(), void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType const&), RBX::Reflection::PropertyDescriptor::Functionality);

void countSounds(const std::map<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> >& sounds,
                 size_t& numSounds, size_t& numUnusedSounds)
{
	for (std::map<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> >::const_iterator iter = sounds.begin();
	     iter != sounds.end(); ++iter)
	{
		++numSounds;
		if (iter->second->refCount == 0)
			++numUnusedSounds;
	}
}

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Soundscape::SoundService, RBX::Instance,
    RBX::Soundscape::sSoundService>::Creator::create() const;

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Soundscape::SoundChannel, RBX::Instance,
    RBX::Soundscape::sSoundChannel>::Creator::create() const;

namespace RBX { namespace Reflection {
template<class T> bool TypedPropertyDescriptor<T>::isWriteOnly() const { return getset->isWriteOnly(); }
template<class T> void TypedPropertyDescriptor<T>::getVariant(const DescribedBase* instance, Value& value) const { value = getset->getValue(instance); }
template<class T> void TypedPropertyDescriptor<T>::setVariant(DescribedBase* instance, const Value& value) const { getset->setValue(instance, value.get<T>()); }
#define INSTANTIATE(T) template bool TypedPropertyDescriptor<T>::isWriteOnly() const; template void TypedPropertyDescriptor<T>::getVariant(const DescribedBase*,Value&) const; template void TypedPropertyDescriptor<T>::setVariant(DescribedBase*,const Value&) const;
INSTANTIATE(bool)
INSTANTIATE(float)
INSTANTIATE(int)
INSTANTIATE(Soundscape::SoundId)
#undef INSTANTIATE
}}

namespace RBX
{
template<class Class, class Derived, const char* Name>
const RBX::Name& FactoryProduct<Class, Derived, Name>::className() { return RBX::Name::declare<Name>(); }
template<class Class> Class* ServiceProvider::create(const Instance* context) { while (context) { if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context)) return provider->create<Class>(); context = context->getParent(); } return NULL; }
}

namespace RBX {
template Soundscape::SoundService* ServiceProvider::create<Soundscape::SoundService>() const;
template Soundscape::SoundService* ServiceProvider::create<Soundscape::SoundService>(const Instance*);
}

namespace RBX
{
	template Soundscape::SoundService* ServiceProvider::find<Soundscape::SoundService>() const;
}

// SoundService lookup uses the original out-of-line shared_ptr destructor.

namespace RBX
{
	namespace Soundscape
	{
		FMOD_RESULT F_CALLBACK sub_005bc6c0(FMOD_CHANNEL* channel, FMOD_CHANNEL_CALLBACKTYPE type, int command,
		    unsigned int commanddata1, unsigned int commanddata2)
		{
			FMOD_Channel_GetUserData(channel, reinterpret_cast<void**>(&channel));
			SoundChannel* soundChannel = reinterpret_cast<SoundChannel*>(channel);
			if (soundChannel)
				soundChannel->onChannelEnd();
			return FMOD_OK;
		}
	}
}

namespace RBX
{
	extern const char sSnap[];
}

namespace RBX
{
	extern const char sSnap[];

	Reflection::EnumDesc<SoundType>::EnumDesc() : EnumDescriptor("SoundType", typeid(SoundType))
	{
		addPair(NO_SOUND, "NoSound");
		addPair(BOING_SOUND, "Boing");
		addPair(BOMB_SOUND, "Bomb");
		addPair(BREAK_SOUND, "Break");
		addPair(CLICK_SOUND, "Click");
		addPair(CLOCK_SOUND, "Clock");
		addPair(RUBBERBAND_SOUND, "Slingshot");
		addPair(PAGE_SOUND, "Page");
		addPair(PING_SOUND, "Ping");
		addPair(SNAP_SOUND, RBX::sSnap);
		addPair(SPLAT_SOUND, "Splat");
		addPair(STEP_SOUND, "Step");
		addPair(STEP_ON_SOUND, "StepOn");
		addPair(SWOOSH_SOUND, "Swoosh");
		addPair(VICTORY_SOUND, "Victory");
	}
}

template class RBX::Reflection::EnumDesc<enum RBX::SoundType>;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::SoundType> >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, enum RBX::SoundType> > >;
template class std::_Tmap_traits<RBX::Name const*, enum RBX::SoundType, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::SoundType> >, 0>;
template class std::_Tree<std::_Tmap_traits<RBX::Name const*, enum RBX::SoundType, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::SoundType> >, 0> >;
template class std::_Vector_const_iterator<enum RBX::SoundType, std::allocator<enum RBX::SoundType> >;
template class std::_Vector_iterator<enum RBX::SoundType, std::allocator<enum RBX::SoundType> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const*, enum RBX::SoundType,
    std::less<RBX::Name const*>, std::allocator<std::pair<RBX::Name const* const, enum RBX::SoundType> >, 0> >::_Node*>;
template class std::allocator<std::pair<RBX::Name const* const, enum RBX::SoundType> >;
template class std::vector<enum RBX::SoundType, std::allocator<enum RBX::SoundType> >;

#undef _RELEASEASSERT

namespace RBX
{
	// 005cbec0: -pi [0083a318] / pi [0081e378] range test, then floor((rad + pi) * (1 / twoPi) [0083a314]) rounded by
	float Math::radWrap(float rad)
	{
		if (rad >= -pi() && rad < pi())
			return rad;

		float rot = 1 / twoPi();
		float f = floor((rad + pi()) * rot);
		return rad - Math::iRound(f) * twoPi();
	}
}

static inline bool isNullName(const RBX::Name* name)
{
	return !name || name == &RBX::Name::getNullName();
}

int RBX::Name::compare(Name& first, Name& second)
{
	if (isNullName(&first))
		return isNullName(&second) ? 0 : -1;
	if (isNullName(&second))
		return isNullName(&first) ? 0 : 1;
	if (&first == &second)
		return 0;
	return first.toString().compare(second.toString());
}

namespace RBX
{
	void RunService::stop()
	{
		if (runThread)
			runThread->join();
	}

	namespace Soundscape
	{
		void logFmodResult(FMOD_RESULT result); // 005b87a0 (non-throwing check)

		void SoundService::updateAmbientReverb()
		{
			if (system)
			{
				switch (ambientReverb)
				{
				case NoReverb: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_OFF;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case GenericReverb: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_GENERIC;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case PaddedCell: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_PADDEDCELL;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Room: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_PADDEDCELL;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Bathroom: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_BATHROOM;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case LivingRoom: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_LIVINGROOM;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case StoneRoom: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_STONEROOM;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Auditorium: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_AUDITORIUM;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case ConcertHall: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_CONCERTHALL;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Cave: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_CAVE;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Arena: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_ARENA;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Hangar: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_HANGAR;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case CarpettedHallway: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_CARPETTEDHALLWAY;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Hallway: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_HALLWAY;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case StoneCorridor: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_STONECORRIDOR;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Alley: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_ALLEY;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Forest: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_FOREST;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case City: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_CITY;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Mountains: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_MOUNTAINS;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Quarry: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_QUARRY;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case Plain: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_PLAIN;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case ParkingLot: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_PARKINGLOT;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case SewerPipe: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_SEWERPIPE;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				case UnderWater: {
					FMOD_REVERB_PROPERTIES p = FMOD_PRESET_UNDERWATER;
					logFmodResult(system->setReverbProperties(&p));
					break;
				}
				}
			}
		}

	}
}


extern char sStockSound[];
class StockSound : public RBX::DescribedCreatable<StockSound, RBX::Soundscape::SoundChannel, sStockSound>
{
public:
	StockSound();
};

#include "v8datamodel/Stats.h"
class SoundServiceStatsItem : public RBX::Stats::Item
{
public:
	const RBX::Soundscape::SoundService* service;
	size_t currentalloced;
	size_t maxalloced;
	size_t numSounds;
	size_t numUnusedSounds;
public:
	SoundServiceStatsItem(const RBX::Soundscape::SoundService*);
	virtual void update();
};

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::FactoryProduct() {}
	template<typename Class, typename DerivedClass, const char* ClassName>
	const Name& FactoryProduct<Class, DerivedClass, ClassName>::getClassName() const { return className(); }
	template<typename Class, typename DerivedClass, const char* ClassName>
	DescribedCreatable<Class, DerivedClass, ClassName>::DescribedCreatable() {}
}

// ---- merged from SoundReflection.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// [dedup] #include "util/Sound.h"
// [dedup] #include <fmod.hpp>
// [dedup] #include "reflection/Metadata.h"
// [dedup] #include "reflection/reflection.inl"

namespace RBX
{
	namespace Soundscape
	{
		int SoundChannel::getPlayCount() const // 005b65a0
		{
			return playCount;
		}

		bool SoundChannel::isPlaying() const // 005b6990
		{
			if (!fmod_channel)
				return false;
			bool playing;
			if (fmod_channel->isPlaying(&playing) == FMOD_ERR_INVALID_HANDLE)
				return false;
			return playing;
		}

		float SoundChannel::getVolume() const // 005b69c0
		{
			return volume;
		}

		bool SoundChannel::getLooped() const // 005b69d0
		{
			return looped;
		}
	}

	Reflection::EnumDesc<Soundscape::ReverbType>::EnumDesc() // 005bb330
	    : EnumDescriptor("ReverbType", typeid(Soundscape::ReverbType))
	{
		addPair(Soundscape::NoReverb, "NoReverb");
		addPair(Soundscape::GenericReverb, "GenericReverb");
		addPair(Soundscape::PaddedCell, "PaddedCell");
		addPair(Soundscape::Room, "Room");
		addPair(Soundscape::Bathroom, "Bathroom");
		addPair(Soundscape::LivingRoom, "LivingRoom");
		addPair(Soundscape::StoneRoom, "StoneRoom");
		addPair(Soundscape::Auditorium, "Auditorium");
		addPair(Soundscape::ConcertHall, "ConcertHall");
		addPair(Soundscape::Cave, "Cave");
		addPair(Soundscape::Arena, "Arena");
		addPair(Soundscape::Hangar, "Hangar");
		addPair(Soundscape::CarpettedHallway, "CarpettedHallway");
		addPair(Soundscape::Hallway, "Hallway");
		addPair(Soundscape::StoneCorridor, "StoneCorridor");
		addPair(Soundscape::Alley, "Alley");
		addPair(Soundscape::Forest, "Forest");
		addPair(Soundscape::City, "City");
		addPair(Soundscape::Mountains, "Mountains");
		addPair(Soundscape::Quarry, "Quarry");
		addPair(Soundscape::Plain, "Plain");
		addPair(Soundscape::ParkingLot, "ParkingLot");
		addPair(Soundscape::SewerPipe, "SewerPipe");
		addPair(Soundscape::UnderWater, "UnderWater");
	}
}

namespace S = RBX::Soundscape;
namespace R = RBX::Reflection;
typedef R::PropertyDescriptor::Functionality F;

template R::ClassDescriptor& R::Described<S::SoundService, S::sSoundService,
    RBX::FactoryProduct<S::SoundService, RBX::Instance, S::sSoundService> >::classDescriptor();
template R::ClassDescriptor& R::Described<S::SoundChannel, S::sSoundChannel,
    RBX::FactoryProduct<S::SoundChannel, RBX::Instance, S::sSoundChannel> >::classDescriptor();
template R::ClassDescriptor& R::Described<StockSound, sStockSound,
    RBX::FactoryProduct<StockSound, S::SoundChannel, sStockSound> >::classDescriptor();

template boost::shared_ptr<SoundServiceStatsItem> RBX::Creatable<RBX::Instance>::create<SoundServiceStatsItem,
    const S::SoundService*>(const S::SoundService*);
template boost::shared_ptr<RBX::Stats::TypedStatsItem<unsigned> > RBX::Creatable<RBX::Instance>::create<
    RBX::Stats::TypedStatsItem<unsigned>, const unsigned*>(const unsigned*);

template R::PropDescriptor<S::SoundChannel, S::SoundId>::PropDescriptor(
    const char*, const char*, S::SoundId (S::SoundChannel::*)() const, void (S::SoundChannel::*)(S::SoundId), F);
template R::PropDescriptor<S::SoundChannel, float>::PropDescriptor(
    const char*, const char*, float (S::SoundChannel::*)() const, void (S::SoundChannel::*)(float), F);
template R::PropDescriptor<S::SoundChannel, int>::PropDescriptor(
    const char*, const char*, int (S::SoundChannel::*)() const, void (S::SoundChannel::*)(int), F);
template R::PropDescriptor<S::SoundChannel, bool>::PropDescriptor(
    const char*, const char*, bool (S::SoundChannel::*)() const, void (S::SoundChannel::*)(bool), F);
template R::PropDescriptor<S::SoundChannel, bool>::PropDescriptor(
    const char*, const char*, bool (S::SoundChannel::*)() const, int, F);
template R::BoundProp<float, 1>::BoundProp(
    const char*, const char*, float S::SoundService::*, void (S::SoundService::*)(const R::PropertyDescriptor&), F);
template std::auto_ptr<R::TypedPropertyDescriptor<S::ReverbType>::GetSet> R::PropDescriptor<S::SoundService,
    S::ReverbType>::getset(S::ReverbType (S::SoundService::*)() const, void (S::SoundService::*)(const S::ReverbType&));

StockSound::StockSound()
{
	propArchivable.setValue(this, false);
}

namespace RBX
{
	void registerSound()
	{
		Soundscape::SoundChannel::classDescriptor();
		StockSound::classDescriptor();
		Soundscape::SoundService::classDescriptor();
	}

	namespace Soundscape
	{
		inline void SoundService::onServiceProvider(
		    const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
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

		SoundService::~SoundService() {}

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

template RBX::FactoryProduct<S::SoundService, RBX::Instance, S::sSoundService>::FactoryProduct();
template RBX::FactoryProduct<S::SoundChannel, RBX::Instance, S::sSoundChannel>::FactoryProduct();
template RBX::FactoryProduct<StockSound, S::SoundChannel, sStockSound>::FactoryProduct();
template RBX::DescribedCreatable<S::SoundService, RBX::Instance, S::sSoundService>::DescribedCreatable();
template RBX::DescribedCreatable<S::SoundChannel, RBX::Instance, S::sSoundChannel>::DescribedCreatable();
template const RBX::Name& RBX::Name::declare<S::sSoundService>();
template const RBX::Name& RBX::Name::declare<S::sSoundChannel>();
template const RBX::Name& RBX::Name::declare<sStockSound>();
template boost::shared_ptr<StockSound> RBX::Creatable<RBX::Instance>::create<StockSound>();
template R::BoundProp<bool, 1>::BoundProp(const char*, const char*, bool S::SoundChannel::*, F);
template const R::EnumDesc<S::ReverbType>& R::EnumDesc<S::ReverbType>::singleton();
template const R::EnumDesc<RBX::SoundType>& R::EnumDesc<RBX::SoundType>::singleton();
template class boost::any::holder<S::SoundId>;
template S::SoundId* boost::any_cast<S::SoundId>(boost::any*);
template class RBX::Reflection::BoundFuncDesc<RBX::RunService, void(void), 0>;
template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sFunctions>();

namespace RBX
{
	template DescribedCreatable<Soundscape::SoundService, Instance, Soundscape::sSoundService>::DescribedCreatable();
	template DescribedCreatable<Soundscape::SoundChannel, Instance, Soundscape::sSoundChannel>::DescribedCreatable();
	template DescribedCreatable<StockSound, Soundscape::SoundChannel, sStockSound>::DescribedCreatable();
}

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

