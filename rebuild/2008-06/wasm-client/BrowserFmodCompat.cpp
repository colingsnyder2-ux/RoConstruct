// Browser audio device for the 2008 client: the FMOD Ex 4.14 API subset the 2008 Soundscape code calls
// (SoundServiceOpen / SoundServiceFmod / SoundServiceEvent / SoundChannel), implemented on WebAudio.
// FMOD's DLL is the platform layer here, like DirectSound under it: the 2008 game code above it is unchanged.
//   System   -> one AudioContext (FMOD_SOFTWARE mixing, 100 virtual channels)
//   Sound    -> decoded AudioBuffer (FMOD_OPENMEMORY: the ContentProvider bytes, decodeAudioData)
//   Channel  -> AudioBufferSourceNode -> GainNode [-> PannerNode for FMOD_3D]
// FMOD semantics kept: playSound starts paused; END callbacks fire from System::update (FMOD calls channel callbacks
// from update, on the game thread); 3D uses FMOD's inverse rolloff with min distance 1 * distancefactor.
#include "../../../tools/rbxgs/Client/fmod/api/inc/fmod.hpp"
#include "G3D/Vector3.h"
#include "util/Sound.h"
#include <emscripten.h>
#include <cstdint>
#include <cmath>
#include <map>

EM_JS(void, rbxfm_init, (), {
	if (Module.rbxfm) return;
	const AC = typeof window !== 'undefined' && (window.AudioContext || window.webkitAudioContext);
	if (!AC) return;
	const ctx = new AC();
	const fm = Module.rbxfm = { ctx, sounds: new Map(), chans: new Map(), ended: [], nextId: 1, ref: 1, rolloff: 1 };
	// Autoplay policy: the context starts suspended until a user gesture.
	const resume = () => { if (ctx.state !== 'running') ctx.resume(); };
	for (const ev of ['pointerdown', 'keydown', 'touchstart']) window.addEventListener(ev, resume, true);
	fm.start = (c) => {
		const buf = fm.sounds.get(c.sound);
		if (!buf || c.src) return;
		const src = ctx.createBufferSource();
		src.buffer = buf;
		src.loop = c.loop;
		src.connect(c.gain);
		src.onended = () => {
			if (c.src !== src) return;   // stopped or paused, not a natural end
			c.src = null;
			if (c.remaining > 0) { c.remaining--; c.offset = 0; fm.start(c); return; }
			fm.chans.delete(c.id);
			fm.ended.push(c.id);
		};
		const off = buf.duration > 0 ? c.offset % buf.duration : 0;
		c.startedAt = ctx.currentTime - off;
		src.start(0, off);
		c.src = src;
	};
	fm.halt = (c) => {
		if (!c.src) return;
		const s = c.src; c.src = null;
		c.offset = ctx.currentTime - c.startedAt;
		try { s.stop(); } catch (e) {}
		s.disconnect();
	};
});

EM_JS(int, rbxfm_create, (const void* data, int len), {
	const fm = Module.rbxfm;
	if (!fm) return 0;
	const id = fm.nextId++;
	const bytes = HEAPU8.slice(data, data + len).buffer;
	fm.ctx.decodeAudioData(bytes).then((buf) => {
		fm.sounds.set(id, buf);
		for (const c of fm.chans.values()) if (c.sound === id && !c.paused) fm.start(c);
	}, () => { fm.sounds.set(id, null); });
	fm.sounds.set(id, undefined);
	return id;
});

EM_JS(void, rbxfm_release, (int id), {
	const fm = Module.rbxfm;
	if (fm) fm.sounds.delete(id);
});

EM_JS(int, rbxfm_play, (int sound, int is3D), {
	const fm = Module.rbxfm;
	if (!fm || !fm.sounds.has(sound)) return 0;
	const ctx = fm.ctx;
	const c = { id: fm.nextId++, sound, paused: true, loop: false, remaining: 0, offset: 0, src: null };
	c.gain = ctx.createGain();
	if (is3D) {
		c.panner = ctx.createPanner();
		c.panner.panningModel = 'equalpower';
		c.panner.distanceModel = 'inverse';
		c.panner.refDistance = fm.ref;
		c.panner.maxDistance = 10000 * fm.ref;
		c.panner.rolloffFactor = fm.rolloff;
		c.gain.connect(c.panner);
		c.panner.connect(ctx.destination);
	} else {
		c.gain.connect(ctx.destination);
	}
	fm.chans.set(c.id, c);
	return c.id;
});

EM_JS(int, rbxfm_paused, (int ch, int set, int value), {
	const c = Module.rbxfm && Module.rbxfm.chans.get(ch);
	if (!c) return -1;
	if (set && !!value !== c.paused) {
		c.paused = !!value;
		if (c.paused) Module.rbxfm.halt(c); else Module.rbxfm.start(c);
	}
	return c.paused ? 1 : 0;
});

EM_JS(void, rbxfm_stop, (int ch), {
	const fm = Module.rbxfm;
	const c = fm && fm.chans.get(ch);
	if (!c) return;
	fm.halt(c);
	fm.chans.delete(ch);
	if (c.panner) c.panner.disconnect();
	c.gain.disconnect();
});

EM_JS(int, rbxfm_alive, (int ch), {
	return Module.rbxfm && Module.rbxfm.chans.has(ch) ? 1 : 0;
});

EM_JS(void, rbxfm_volume, (int ch, float v), {
	const c = Module.rbxfm && Module.rbxfm.chans.get(ch);
	if (c) c.gain.gain.value = v;
});

EM_JS(void, rbxfm_loop, (int ch, int loop, int count), {
	const c = Module.rbxfm && Module.rbxfm.chans.get(ch);
	if (!c) return;
	c.loop = !!loop && count < 0;
	c.remaining = loop && count > 0 ? count : 0;
	if (c.src) c.src.loop = c.loop;
});

// FMOD vectors are left-handed (convert() negates z); WebAudio is right-handed: negate z back.
EM_JS(void, rbxfm_pos, (int ch, float x, float y, float z), {
	const c = Module.rbxfm && Module.rbxfm.chans.get(ch);
	if (c && c.panner) { c.panner.positionX.value = x; c.panner.positionY.value = y; c.panner.positionZ.value = -z; }
});

EM_JS(void, rbxfm_listener, (float px, float py, float pz, float fx, float fy, float fz, float ux, float uy, float uz), {
	const fm = Module.rbxfm;
	if (!fm) return;
	const l = fm.ctx.listener;
	if (l.positionX) {
		l.positionX.value = px; l.positionY.value = py; l.positionZ.value = -pz;
		l.forwardX.value = fx; l.forwardY.value = fy; l.forwardZ.value = -fz;
		l.upX.value = ux; l.upY.value = uy; l.upZ.value = -uz;
	} else {
		l.setPosition(px, py, -pz);
		l.setOrientation(fx, fy, -fz, ux, uy, -uz);
	}
});

EM_JS(void, rbxfm_settings, (float distancefactor, float rolloffscale), {
	const fm = Module.rbxfm;
	if (!fm) return;
	fm.ref = distancefactor > 0 ? distancefactor : 1;
	fm.rolloff = rolloffscale;
	for (const c of fm.chans.values()) if (c.panner) {
		c.panner.refDistance = fm.ref; c.panner.maxDistance = 10000 * fm.ref; c.panner.rolloffFactor = fm.rolloff;
	}
});

EM_JS(int, rbxfm_next_ended, (), {
	const fm = Module.rbxfm;
	return fm && fm.ended.length ? fm.ended.shift() : 0;
});

namespace {
// Real FMOD rejects non-finite vectors with FMOD_ERR_INVALID_FLOAT; WebAudio setters throw TypeError on them (a flung part's
// NaN position reached SoundChannel::update3D and killed the frame).
bool finiteVec(const FMOD_VECTOR* v) { return v && std::isfinite(v->x) && std::isfinite(v->y) && std::isfinite(v->z); }
struct ChannelState {
	void* userData = 0;
	FMOD_CHANNEL_CALLBACK endCallback = 0;
	FMOD_MODE mode = 0;
	int loopCount = 0;
};
std::map<int, ChannelState> gChannels;
std::map<int, FMOD_MODE> gSoundModes;
char gSystemObject;   // FMOD::System is opaque: any unique non-null handle

int handleId(const void* p) { return (int)(intptr_t)p; }
ChannelState* channelState(const void* p) {
	std::map<int, ChannelState>::iterator it = gChannels.find(handleId(p));
	return it == gChannels.end() ? 0 : &it->second;
}
void applyLoop(int id, const ChannelState& s) {
	rbxfm_loop(id, (s.mode & FMOD_LOOP_NORMAL) && !(s.mode & FMOD_LOOP_OFF) ? 1 : 0, s.loopCount);
}
}

extern "C" {
FMOD_RESULT F_API FMOD_System_Create(FMOD_SYSTEM** system) {
	if (!system) return FMOD_ERR_INVALID_PARAM;
	*system = reinterpret_cast<FMOD_SYSTEM*>(&gSystemObject);
	return FMOD_OK;
}

FMOD_RESULT F_API FMOD_Channel_SetUserData(FMOD_CHANNEL* channel, void* userdata) {
	ChannelState* s = channelState(channel);
	if (!s) return FMOD_ERR_INVALID_HANDLE;
	s->userData = userdata;
	return FMOD_OK;
}

FMOD_RESULT F_API FMOD_Channel_GetUserData(FMOD_CHANNEL* channel, void** userdata) {
	ChannelState* s = channelState(channel);
	if (!userdata) return FMOD_ERR_INVALID_PARAM;
	*userdata = s ? s->userData : 0;
	return s ? FMOD_OK : FMOD_ERR_INVALID_HANDLE;
}

FMOD_RESULT F_API FMOD_Memory_GetStats(int* currentalloced, int* maxalloced) {
	if (currentalloced) *currentalloced = 0;
	if (maxalloced) *maxalloced = 0;
	return FMOD_OK;
}
}

namespace FMOD {
FMOD_RESULT F_API System::release() { return FMOD_OK; }
FMOD_RESULT F_API System::getVersion(unsigned int* version) {
	if (version) *version = 0x00041406;   // the FMOD Ex 4.14.06 DLL the 2008 client shipped (SoundService::openFmod check)
	return FMOD_OK;
}
FMOD_RESULT F_API System::getDriver(int* driver) {
	if (driver) *driver = 0;
	return FMOD_OK;
}
FMOD_RESULT F_API System::getDriverCaps(int, FMOD_CAPS* caps, int* minfreq, int* maxfreq, FMOD_SPEAKERMODE* controlpanelspeakermode) {
	if (caps) *caps = 0;
	if (minfreq) *minfreq = 44100;
	if (maxfreq) *maxfreq = 48000;
	if (controlpanelspeakermode) *controlpanelspeakermode = FMOD_SPEAKERMODE_STEREO;
	return FMOD_OK;
}
FMOD_RESULT F_API System::setSpeakerMode(FMOD_SPEAKERMODE) { return FMOD_OK; }
FMOD_RESULT F_API System::setDSPBufferSize(unsigned int, int) { return FMOD_OK; }
FMOD_RESULT F_API System::init(int, FMOD_INITFLAGS, void*) {
	rbxfm_init();
	return EM_ASM_INT({ return Module.rbxfm ? 1 : 0; }) ? FMOD_OK : FMOD_ERR_OUTPUT_INIT;
}
FMOD_RESULT F_API System::set3DSettings(float, float distancefactor, float rolloffscale) {
	rbxfm_settings(distancefactor, rolloffscale);
	return FMOD_OK;
}
FMOD_RESULT F_API System::set3DListenerAttributes(int, const FMOD_VECTOR* pos, const FMOD_VECTOR*, const FMOD_VECTOR* forward, const FMOD_VECTOR* up) {
	if (pos && forward && up) {
		if (!finiteVec(pos) || !finiteVec(forward) || !finiteVec(up)) return FMOD_ERR_INVALID_FLOAT;
		rbxfm_listener(pos->x, pos->y, pos->z, forward->x, forward->y, forward->z, up->x, up->y, up->z);
	}
	return FMOD_OK;
}
// ponytail: no WebAudio reverb (FMOD's I3DL2 environment presets); add a ConvolverNode if ambient reverb is wanted.
FMOD_RESULT F_API System::setReverbProperties(const FMOD_REVERB_PROPERTIES*) { return FMOD_OK; }
FMOD_RESULT F_API System::update() {
	while (int id = rbxfm_next_ended()) {
		std::map<int, ChannelState>::iterator it = gChannels.find(id);
		if (it == gChannels.end()) continue;
		FMOD_CHANNEL_CALLBACK cb = it->second.endCallback;
		if (cb) cb(reinterpret_cast<FMOD_CHANNEL*>((intptr_t)id), FMOD_CHANNEL_CALLBACKTYPE_END, 0, 0, 0);
		gChannels.erase(id);
	}
	return FMOD_OK;
}
FMOD_RESULT F_API System::createSound(const char* data, FMOD_MODE mode, FMOD_CREATESOUNDEXINFO* exinfo, Sound** sound) {
	if (!sound) return FMOD_ERR_INVALID_PARAM;
	*sound = 0;
	if (!(mode & FMOD_OPENMEMORY) || !exinfo || !data) return FMOD_ERR_UNSUPPORTED;   // 2008 only opens from memory
	int id = rbxfm_create(data, (int)exinfo->length);
	if (!id) return FMOD_ERR_OUTPUT_INIT;
	gSoundModes[id] = mode;
	*sound = reinterpret_cast<Sound*>((intptr_t)id);
	return FMOD_OK;
}
FMOD_RESULT F_API System::playSound(FMOD_CHANNELINDEX, Sound* sound, bool paused, Channel** channel) {
	if (!channel) return FMOD_ERR_INVALID_PARAM;
	*channel = 0;
	std::map<int, FMOD_MODE>::iterator sm = gSoundModes.find(handleId(sound));
	if (sm == gSoundModes.end()) return FMOD_ERR_INVALID_HANDLE;
	int id = rbxfm_play(sm->first, (sm->second & FMOD_3D) ? 1 : 0);
	if (!id) return FMOD_ERR_INVALID_HANDLE;
	ChannelState& s = gChannels[id];
	s.mode = sm->second;
	applyLoop(id, s);
	if (!paused) rbxfm_paused(id, 1, 0);
	*channel = reinterpret_cast<Channel*>((intptr_t)id);
	return FMOD_OK;
}

FMOD_RESULT F_API Sound::release() {
	gSoundModes.erase(handleId(this));
	rbxfm_release(handleId(this));
	return FMOD_OK;
}

FMOD_RESULT F_API Channel::stop() {
	if (!channelState(this)) return FMOD_ERR_INVALID_HANDLE;
	rbxfm_stop(handleId(this));
	gChannels.erase(handleId(this));
	return FMOD_OK;
}
FMOD_RESULT F_API Channel::setPaused(bool paused) {
	return channelState(this) && rbxfm_paused(handleId(this), 1, paused) >= 0 ? FMOD_OK : FMOD_ERR_INVALID_HANDLE;
}
FMOD_RESULT F_API Channel::getPaused(bool* paused) {
	int r = channelState(this) ? rbxfm_paused(handleId(this), 0, 0) : -1;
	if (paused) *paused = r == 1;
	return r < 0 ? FMOD_ERR_INVALID_HANDLE : FMOD_OK;
}
FMOD_RESULT F_API Channel::setVolume(float volume) {
	if (!channelState(this)) return FMOD_ERR_INVALID_HANDLE;
	rbxfm_volume(handleId(this), volume);
	return FMOD_OK;
}
FMOD_RESULT F_API Channel::isPlaying(bool* isplaying) {
	bool alive = channelState(this) && rbxfm_alive(handleId(this));
	if (isplaying) *isplaying = alive;
	return alive ? FMOD_OK : FMOD_ERR_INVALID_HANDLE;
}
FMOD_RESULT F_API Channel::set3DAttributes(const FMOD_VECTOR* pos, const FMOD_VECTOR*) {
	if (!channelState(this)) return FMOD_ERR_INVALID_HANDLE;
	if (pos && !finiteVec(pos)) return FMOD_ERR_INVALID_FLOAT;
	if (pos) rbxfm_pos(handleId(this), pos->x, pos->y, pos->z);
	return FMOD_OK;
}
FMOD_RESULT F_API Channel::setMode(FMOD_MODE mode) {
	ChannelState* s = channelState(this);
	if (!s) return FMOD_ERR_INVALID_HANDLE;
	s->mode = mode;
	applyLoop(handleId(this), *s);
	return FMOD_OK;
}
FMOD_RESULT F_API Channel::getMode(FMOD_MODE* mode) {
	ChannelState* s = channelState(this);
	if (mode) *mode = s ? s->mode : 0;
	return s ? FMOD_OK : FMOD_ERR_INVALID_HANDLE;
}
FMOD_RESULT F_API Channel::setLoopCount(int loopcount) {
	ChannelState* s = channelState(this);
	if (!s) return FMOD_ERR_INVALID_HANDLE;
	s->loopCount = loopcount;
	applyLoop(handleId(this), *s);
	return FMOD_OK;
}
FMOD_RESULT F_API Channel::setUserData(void* userdata) {
	return FMOD_Channel_SetUserData(reinterpret_cast<FMOD_CHANNEL*>(this), userdata);
}
FMOD_RESULT F_API Channel::setCallback(FMOD_CHANNEL_CALLBACKTYPE type, FMOD_CHANNEL_CALLBACK callback, int) {
	ChannelState* s = channelState(this);
	if (!s) return FMOD_ERR_INVALID_HANDLE;
	if (type == FMOD_CHANNEL_CALLBACKTYPE_END) s->endCallback = callback;
	return FMOD_OK;
}
} // namespace FMOD

// openrbx util/Sound.cpp `convert` is 005b70c0, recovered as RBX::Soundscape::toFmodVector (SoundServiceFmod.cpp):
// SoundChannelSessionExtra / SoundServiceEvent call it under the global name.
namespace RBX { namespace Soundscape { bool toFmodVector(const G3D::Vector3& src, FMOD_VECTOR& dst); } }
bool convert(const G3D::Vector3& src, FMOD_VECTOR& dst) {
	return RBX::Soundscape::toFmodVector(src, dst);
}

extern "C" void _ZN3RBX10Soundscape12SoundChannel12onChannelEndEv(void* channel);

namespace RBX {
namespace Soundscape {
// 005bc6c0 (native-classes/Inferred_005bc6c0.cpp under its placeholder name): the END callback playSound registers.
FMOD_RESULT F_CALLBACK soundChannelCallback(FMOD_CHANNEL* channel, FMOD_CHANNEL_CALLBACKTYPE, int, unsigned int, unsigned int) {
	void* soundChannel = 0;
	FMOD_Channel_GetUserData(channel, &soundChannel);
	if (soundChannel)
		_ZN3RBX10Soundscape12SoundChannel12onChannelEndEv(soundChannel);
	return FMOD_OK;
}
} // namespace Soundscape
} // namespace RBX

extern "C" bool _ZNK3RBX10Soundscape12SoundChannel12askSetParentEPKNS_8InstanceE(const void*, const void*) {
	return true;
}
