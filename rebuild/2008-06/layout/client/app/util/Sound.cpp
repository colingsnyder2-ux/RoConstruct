// Sound.cpp
// FMOD sound playback: sound channels, the sound service, cached and stock sounds, stats.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <fmod.hpp>
#include "util/NativeContentProvider.h"
#include "v8datamodel/GameSettings.h"
#include "SoundChannel/SoundChannel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/DebugSettings.h"
#include <fmod_errors.h>
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "util/SoundIdType.h"
#include "v8tree/ServiceFind.h"
#include "v8tree/InstanceAncestry.h"

char sStockSound[] = "StockSound";

class StockSound : public RBX::DescribedCreatable<StockSound, RBX::Soundscape::SoundChannel, sStockSound>
{
public:
	StockSound();
};

namespace RBX
{
	namespace Soundscape
	{
		char sSoundService[] = "SoundService";

		char sSoundChannel[] = "Sound";

		// INFERRED: names. 005b87a0 logs a failed FMOD result through StandardOut (no throw); 005b6fe0 formats the same
		void logFmodResult(FMOD_RESULT result);
		void checkFmodResult(FMOD_RESULT result);

		// INFERRED: name. 005bc6c0 is the stdcall FMOD channel callback (ret 0x14) registered by playSound; it reads
		// the
		FMOD_RESULT F_CALLBACK soundChannelCallback(FMOD_CHANNEL* channel, FMOD_CHANNEL_CALLBACKTYPE type, int command,
		    unsigned int commanddata1, unsigned int commanddata2);

		extern Reflection::PropDescriptor<SoundChannel, int> playCountProperty;
		extern Reflection::PropDescriptor<SoundChannel, bool> loopedProperty;

		// Detaches the FMOD channel and drops the reference to its sound.
		void SoundChannel::releaseChannel()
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

		extern Reflection::PropDescriptor<SoundChannel, SoundId> soundIdProperty;

		// Asks the content provider to fetch the sound file if sound is enabled.
		// INFERRED name, see SoundChannel.h.
		void SoundChannel::preloadSound()
		{
			if (SoundService::soundDisabled || soundDisabled)
				return;
			if (!GameSettings::singleton().soundEnabled)
				return;
			if (ContentProvider* provider = ServiceProvider::create<ContentProvider>(this))
				provider->sub_00562730(soundId);
		}

		// Changes the sound asset, preloads it and drops the old channel.
		void SoundChannel::setSoundId(SoundId value)
		{
			if (soundId != value)
			{
				soundId = value;
				preloadSound();
				releaseChannel();
				raisePropertyChanged(soundIdProperty);
			}
		}

		void SoundChannel::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
		{
			releaseChannel();
		}

		// Applies the looping setting to the live FMOD channel.
		void SoundChannel::updateLooped()
		{
			if (fmod_channel)
			{
				FMOD_MODE mode;
				logFmodResult(fmod_channel->getMode(&mode));
				mode = (mode | (looped ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF)) &
				    (looped ? ~FMOD_LOOP_OFF : ~FMOD_LOOP_NORMAL);
				logFmodResult(fmod_channel->setMode(mode));
				logFmodResult(fmod_channel->setLoopCount(looped ? -1 : 0));
			}
		}

		// Changes looping and announces the property change.
		void SoundChannel::setLooped(bool value)
		{
			if (looped != value)
			{
				looped = value;
				updateLooped();
				raisePropertyChanged(loopedProperty);
			}
		}

		// Plays the sound and bumps the play count.
		void SoundChannel::play()
		{
			playSound(this);
			playCount = std::max(playCount + 1, 1);
			raisePropertyChanged(playCountProperty);
		}

		// Pauses the channel and resets the play count.
		void SoundChannel::pause()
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

		// Stops the channel and marks the play count as stopped.
		void SoundChannel::stop()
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

		// Stops, pauses or plays according to the new play count.
		void SoundChannel::setPlayCount(int value)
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

		void SoundChannel::onEvent(const RunService*, Heartbeat)
		{
			if (!isPaused())
				update3D(fmod_channel);
		}

		// Starts an FMOD channel for this sound, positioned in 3D when attached to a part.
		void SoundChannel::playSound(Instance* context)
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

		// Releases or restarts playback when the sound moves in or out of the game.
		void SoundChannel::onAncestorChanged(const AncestorChanged& event)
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
					if (newWorkspace &&
					    (event.newParent == newWorkspace || event.newParent->isDescendentOf(newWorkspace)))
						return;
					if (playOnRemove)
						playSound(event.oldParent);
					releaseChannel();
				}
			}
		}

		// Listens for heartbeats only while a 3D channel needs its position updated.
		void SoundChannel::updateListenState()
		{
			if (part != 0 && is3D && fmod_channel != 0)
			{
				Listener<RunService, Heartbeat>* self = this;
				RunService* runService = ServiceProvider::find<RunService>(this);
				if (runService)
					runService->Notifier<RunService, Heartbeat>::addListener(self);
			}
			else
			{
				Listener<RunService, Heartbeat>* self = this;
				RunService* runService = ServiceProvider::find<RunService>(this);
				if (runService)
					runService->Notifier<RunService, Heartbeat>::removeListener(self);
			}
		}

		// Creates and configures the FMOD system if sound is enabled.
		void SoundService::openFmod()
		{
			if (soundDisabled || mySoundDisabled || !GameSettings::singleton().soundEnabled)
				return;
			try
			{
				checkFmodResult(FMOD::System_Create(&system));
				checkFmodResult(system->getVersion(&fmod_version));
				// INFERRED: FMOD_VERSION of the 4.14.06 SDK the client linked (cmp [edi], 0x41406 at 005ba0e6);
				// the tree header says 4.08.08.
				if (fmod_version < 0x41406)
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
					StandardOut::singleton()->print(
					    MESSAGE_WARNING, "The acceleration slider in the Sound Control Panel set to 'off'");
					checkFmodResult(system->setDSPBufferSize(1024, 10));
				}
				if (system->init(100, 0, NULL) == FMOD_ERR_OUTPUT_CREATEBUFFER)
				{
					StandardOut::singleton()->print(
					    MESSAGE_WARNING, "The speaker mode selected isn't supported by this soundcard.  Using Stereo");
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

		bool toFmodVector(const G3D::Vector3&, FMOD_VECTOR&);
		void SoundChannel::update3D(FMOD::Channel* channel)
		{
			if (is3D && part)
			{
				FMOD_VECTOR pos;
				if (!toFmodVector(part->getCoordinateFrame().translation, pos))
					return;
				FMOD_VECTOR vel;
				if (!toFmodVector(part->getLinearVelocity(), vel))
					return;
				logFmodResult(channel->set3DAttributes(&pos, &vel));
			}
		}

		bool SoundService::soundDisabled = false;

		SoundChannel::~SoundChannel() {}
		SoundChannel::SoundChannel()
		    : fmod_channel(0),
		      volume(0.5f),
		      playOnRemove(false),
		      is3D(false),
		      looped(false),
		      soundDisabled(false),
		      playCount(-1),
		      part(0)
		{
			setName("Sound");
		}

		// Releases the channel and sound when FMOD reports playback ended.
		void SoundChannel::onChannelEnd()
		{
			if (fmod_channel)
			{
				logFmodResult(fmod_channel->setUserData(0));
				fmod_channel = 0;
			}
			if (sound)
			{
				--sound->refCount;
				sound.reset();
			}
			updateListenState();
		}

		// Reloads the built-in game sounds as children of the service.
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

		Sound::Sound(FMOD::System* system, RBX::Soundscape::SoundId id, bool is3D)
		    : fmod_sound(0), system(system), refCount(0), id(id), is3D(is3D)
		{
		}

		ReverbType SoundService::getAmbientReverb() const
		{
			return ambientReverb;
		}

		void SoundService::playSound(SoundType type)
		{
			std::map<SoundType, boost::shared_ptr<SoundChannel> >::iterator it = stockSounds.find(type);
			if (it != stockSounds.end())
				it->second->play();
		}

		// INFERRED: names. 005b87a0 logs a failed FMOD result through StandardOut (no throw); 005b6fe0 formats the same

		// INFERRED: name. 005bc6c0 is the stdcall FMOD channel callback (ret 0x14) registered by playSound; it reads
		// the
		FMOD_RESULT F_CALLBACK soundChannelCallback(FMOD_CHANNEL* channel, FMOD_CHANNEL_CALLBACKTYPE type, int command,
		    unsigned int commanddata1, unsigned int commanddata2);

		// Creates the FMOD sound from downloaded content on first use.
		FMOD::Sound* Sound::get(const Instance* context)
		{
			if (!fmod_sound)
			{
				boost::shared_ptr<const std::string> data =
				    ServiceProvider::create<ContentProvider>(context)->sub_00562730(id);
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

		bool SoundChannel::askSetParent(const Instance*) const
		{
			return true;
		}

		SoundId SoundChannel::getSoundId() const
		{
			return soundId;
		}

		Reflection::BoundProp<float, 1> SoundService::prop_dopplerscale("DopplerScale", "Data",
		    &SoundService::dopplerscale, &SoundService::on3DSettingChanged, Reflection::PropertyDescriptor::STANDARD);
		Reflection::BoundProp<float, 1> SoundService::prop_distancefactor("DistanceFactor", "Data",
		    &SoundService::distancefactor, &SoundService::on3DSettingChanged, Reflection::PropertyDescriptor::STANDARD);
		Reflection::BoundProp<float, 1> SoundService::prop_rolloffscale("RolloffScale", "Data",
		    &SoundService::rolloffscale, &SoundService::on3DSettingChanged, Reflection::PropertyDescriptor::STANDARD);
		Reflection::EnumPropDescriptor<SoundService, ReverbType> SoundService::prop_AmbientReverb("AmbientReverb",
		    "Data", &SoundService::getAmbientReverb, &SoundService::setAmbientReverb,
		    Reflection::PropertyDescriptor::STANDARD);
		Reflection::PropDescriptor<SoundChannel, SoundId> soundIdProperty("SoundId", "Data", &SoundChannel::getSoundId,
		    &SoundChannel::setSoundId, Reflection::PropertyDescriptor::STANDARD);
		static Reflection::PropDescriptor<SoundChannel, float> sound_desc_Volume("Volume", "Data",
		    &SoundChannel::getVolume, &SoundChannel::setVolume, Reflection::PropertyDescriptor::STANDARD);
		Reflection::PropDescriptor<SoundChannel, int> playCountProperty("PlayCount", "Data",
		    &SoundChannel::getPlayCount, &SoundChannel::setPlayCount, Reflection::PropertyDescriptor::STREAMING);
		Reflection::PropDescriptor<SoundChannel, bool> loopedProperty("Looped", "Behavior", &SoundChannel::getLooped,
		    &SoundChannel::setLooped, Reflection::PropertyDescriptor::STANDARD);
		static Reflection::PropDescriptor<SoundChannel, bool> isPlayingProperty(
		    "IsPlaying", "Data", &SoundChannel::isPlaying, NULL, Reflection::PropertyDescriptor::UI);
		// INFERRED: object name.
		static Reflection::PropDescriptor<SoundChannel, bool> isPausedProperty(
		    "IsPaused", "Data", &SoundChannel::isPaused, NULL, Reflection::PropertyDescriptor::UI);
		Reflection::BoundProp<bool, 1> SoundChannel::sound_desc_playOnRemove(
		    "PlayOnRemove", "Behavior", &SoundChannel::playOnRemove, Reflection::PropertyDescriptor::STANDARD);
		static Reflection::BoundFuncDesc<SoundChannel, void(void), 0> sound_playFunction(
		    &SoundChannel::play, "Play", Reflection::FunctionDescriptor::NeedTrustedCaller);
		static Reflection::BoundFuncDesc<SoundChannel, void(void), 0> pauseFunction(
		    &SoundChannel::pause, "Pause", Reflection::FunctionDescriptor::NeedTrustedCaller);
		static Reflection::BoundFuncDesc<SoundChannel, void(void), 0> sound_stopFunction(
		    &SoundChannel::stop, "Stop", Reflection::FunctionDescriptor::NeedTrustedCaller);

		// 005bc610 (INFERRED name, see SoundChannel.h): sound enabled (SoundService::soundDisabled 00976fc9, the
		// channel

		// Logs and throws if an FMOD call failed.
		// INFERRED name: FMOD_ErrorString.
		void checkFmodResult(FMOD_RESULT result)
		{
			if (result != FMOD_OK)
			{
				std::string message = G3D::format("FMOD %d: %s", result, FMOD_ErrorString(result));
				StandardOut::singleton()->print(MESSAGE_WARNING, message.c_str());
				throw std::runtime_error(message);
			}
		}

		// Logs a warning for a failed FMOD call when sound warnings are enabled.
		// INFERRED name: logFmodResult, as declared by the sibling sound units.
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

		// Converts a vector to FMOD form, zeroing denormals and rejecting invalid values.
		// INFERRED name.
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

		// Releases the FMOD sound if one is loaded.
		// INFERRED: 005ba2e0 expands Sound::release inline: release the FMOD sound, log, null it.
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

		// Releases all sounds and shuts FMOD down.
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

		// Creates one named stock sound from a bundled asset file.
		void SoundService::loadStockSounds(SoundType soundType, std::string file)
		{
			boost::shared_ptr<StockSound> sound = Creatable<Instance>::create<StockSound>();
			sound->setName(Reflection::EnumDesc<SoundType>::singleton().convertToString(soundType));
			sound->setSoundId(SoundId::fromAssets(file));
			sound->setParent(this);
			stockSounds[soundType] = sound;
		}

		// Randomly frees some cached sounds that nothing is using.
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

		// Returns the cached sound for an ID, creating it if needed.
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

		// Changes the ambient reverb preset and applies it.
		void __thiscall SoundService::setAmbientReverb(const ReverbType& value)
		{
			if (value != ambientReverb)
			{
				ambientReverb = value;
				raisePropertyChanged(prop_AmbientReverb);
				updateAmbientReverb();
			}
		}

		// Clamps and applies the volume.
		void SoundChannel::setVolume(float value)
		{
			value = G3D::clamp(value, 0.0f, 1.0f);
			if (volume != value)
			{
				volume = value;
				if (fmod_channel)
					logFmodResult(fmod_channel->setVolume(volume));
				raisePropertyChanged(sound_desc_Volume);
			}
		}

		double gcIntervalSeconds = 5.0;

		// Runs the sound cache cleanup at fixed intervals.
		void SoundService::garbageCollectSounds()
		{
			if (G3D::System::getTick() < nextGarbageCollectTime)
				return;
			gcSounds(loadedSounds);
			gcSounds(loaded3DSounds);
			nextGarbageCollectTime = G3D::System::getTick() + gcIntervalSeconds;
		}

		// Each heartbeat moves the 3D listener to the camera and updates FMOD.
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

	template <>
	template <>
	inline boost::shared_ptr<DHTMLWindowService> Creatable<Instance>::create<DHTMLWindowService>()
	{
		return boost::shared_ptr<DHTMLWindowService>(new DHTMLWindowService(), Deleter());
	}
}

// Counts cached sounds and how many are unused.
void countSounds(const std::map<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> >& sounds,
    size_t& numSounds, size_t& numUnusedSounds)
{
	for (std::map<RBX::Soundscape::SoundId, boost::shared_ptr<RBX::Soundscape::Sound> >::const_iterator iter =
	         sounds.begin();
	    iter != sounds.end(); ++iter)
	{
		++numSounds;
		if (iter->second->refCount == 0)
			++numUnusedSounds;
	}
}

namespace RBX
{
	// SoundService lookup uses the original out-of-line shared_ptr destructor.

	namespace Soundscape
	{
		// FMOD callback that tells the sound object its channel ended.
		FMOD_RESULT F_CALLBACK soundChannelCallback(FMOD_CHANNEL* channel, FMOD_CHANNEL_CALLBACKTYPE type, int command,
		    unsigned int commanddata1, unsigned int commanddata2)
		{
			FMOD_Channel_GetUserData(channel, reinterpret_cast<void**>(&channel));
			SoundChannel* soundChannel = reinterpret_cast<SoundChannel*>(channel);
			if (soundChannel)
				soundChannel->onChannelEnd();
			return FMOD_OK;
		}
	}

	extern const char sSnap[];

	// Registers the stock sound type names.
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

	namespace Soundscape
	{
		// Sends the chosen reverb preset to FMOD.
		void SoundService::updateAmbientReverb()
		{
			if (system)
			{
				switch (ambientReverb)
				{
					case NoReverb:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_OFF;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case GenericReverb:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_GENERIC;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case PaddedCell:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_PADDEDCELL;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case Room:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_PADDEDCELL;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case Bathroom:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_BATHROOM;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case LivingRoom:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_LIVINGROOM;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case StoneRoom:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_STONEROOM;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case Auditorium:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_AUDITORIUM;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case ConcertHall:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_CONCERTHALL;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case Cave:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_CAVE;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case Arena:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_ARENA;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case Hangar:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_HANGAR;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case CarpettedHallway:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_CARPETTEDHALLWAY;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case Hallway:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_HALLWAY;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case StoneCorridor:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_STONECORRIDOR;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case Alley:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_ALLEY;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case Forest:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_FOREST;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case City:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_CITY;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case Mountains:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_MOUNTAINS;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case Quarry:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_QUARRY;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case Plain:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_PLAIN;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case ParkingLot:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_PARKINGLOT;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case SewerPipe:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_SEWERPIPE;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
					case UnderWater:
					{
						FMOD_REVERB_PROPERTIES p = FMOD_PRESET_UNDERWATER;
						logFmodResult(system->setReverbProperties(&p));
						break;
					}
				}
			}
		}
	}
}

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
	namespace Soundscape
	{
		int SoundChannel::getPlayCount() const
		{
			return playCount;
		}

		// Reports whether the channel is currently playing.
		bool SoundChannel::isPlaying() const
		{
			if (!fmod_channel)
				return false;
			bool playing;
			if (fmod_channel->isPlaying(&playing) == FMOD_ERR_INVALID_HANDLE)
				return false;
			return playing;
		}

		float SoundChannel::getVolume() const
		{
			return volume;
		}

		bool SoundChannel::getLooped() const
		{
			return looped;
		}
	}

	// Registers the reverb preset names.
	Reflection::EnumDesc<Soundscape::ReverbType>::EnumDesc()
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

StockSound::StockSound()
{
	propArchivable.setValue(this, false);
}

namespace RBX
{
	// Forces the sound classes to register with reflection.
	void registerSound()
	{
		Soundscape::SoundChannel::classDescriptor();
		StockSound::classDescriptor();
		Soundscape::SoundService::classDescriptor();
	}

	namespace Soundscape
	{
		// Moves listeners, stats item and FMOD when the service changes place.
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

// Builds the sound statistics entry with memory and sound counts.
SoundServiceStatsItem::SoundServiceStatsItem(const RBX::Soundscape::SoundService* service)
    : service(service), currentalloced(0), maxalloced(0)
{
	setName("Sound");
	createBoundMemChildItem("Current", currentalloced);
	createBoundMemChildItem("Max", maxalloced);
	createBoundChildItem("# Sounds", numSounds);
	createBoundChildItem("# Unused", numUnusedSounds);
}

// Refreshes FMOD version, memory use and sound counts.
void SoundServiceStatsItem::update()
{
	if (service->system)
	{
		formatValue(service->fmod_version, "fmod %08x", service->fmod_version);

		int current, max;
		if (FMOD::Memory_GetStats(&current, &max) == FMOD_OK)
		{
			currentalloced = current;
			maxalloced = max;
		}

		size_t& unused = numUnusedSounds;
		size_t& sounds = numSounds;
		const RBX::Soundscape::SoundService* soundService = service;
		unused = 0;
		sounds = 0;
		countSounds(soundService->loadedSounds, sounds, unused);
		countSounds(soundService->loaded3DSounds, sounds, unused);
	}
	else
	{
		std::string disabled("-disabled-");
		val = 0;
		sValue = disabled;
	}
}
