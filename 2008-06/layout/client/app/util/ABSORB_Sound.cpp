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

// 005a4bd0: explicit instantiation of the class the body at 005a4bd0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "stats/Stats.h"

template class RBX::Stats::TypedStatsItem<float>;
template boost::shared_ptr<RBX::Stats::TypedStatsItem<float>> RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<float>, boost::function0<float, std::allocator<boost::function_base> >>(boost::function0<float, std::allocator<boost::function_base> >);

// 005a4cb0: explicit instantiation of the class the body at 005a4cb0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Stats::TypedStatsItem<int>;
template boost::shared_ptr<RBX::Stats::TypedStatsItem<int>> RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<int>, boost::function0<int, std::allocator<boost::function_base> >>(boost::function0<int, std::allocator<boost::function_base> >);

#include <string.h>
#include <boost/shared_ptr.hpp>
#include "v8tree/Instance.h"
#include "util/Object.h"

#include <fmod.h>
#include <fmod_errors.h>   // static FMOD_ErrorString: the original passes errcode in eax (file-local copy)

// INFERRED: this is the ERRCHECK(FMOD_RESULT) helper from the FMOD vendor code.
// INFERRED: the settings class is DebugSettings. Its flag byte at +0x133 is read by raw offset.
extern "C" void fn_005b87a0(FMOD_RESULT result)
{
    if (result != FMOD_OK)
    {
        char* settings = reinterpret_cast<char*>(&RBX::DebugSettings::singleton());
        if (settings[0x133])
        {
            char buf[512];
            strncpy(buf, FMOD_ErrorString(result), 512);
            RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, "FMOD %d: %s", result, buf);
        }
    }
}

#include <stdlib.h>

// INFERRED: func_0045ecc0 is the Script ctor (thiscall, one stack arg); returns this.
extern "C" void* __fastcall fn_0045ecc0(void* self, int unusedEdx, int arg);

// INFERRED: boost::shared_ptr<Script>::shared_ptr(Script*, Creatable<Instance>::Deleter)
// at 0x45c250; thiscall, ecx = shared_ptr out, stack = (ptr, empty-deleter dword).
extern "C" void* __fastcall fn_0045c250(void* self, int unusedEdx, void* ptr, int deleter);

// INFERRED: cdecl; arg0 = shared_ptr<Script>* out (returned), arg1 = Script ctor arg.
// Equivalent to Creatable<Instance>::create<Script>(arg).
extern "C" void* fn_0045f020(void* out, int arg)
{
    void* mem = malloc(0x178);
    void* s = 0;
    if (mem)
        s = fn_0045ecc0(mem, 0, arg);
    fn_0045c250(out, 0, s, 0);
    return out;
}

// INFERRED: raw-offset constructor; sub-object vtables written directly (types unknown)
extern "C" {
void* __fastcall fn_0045ebe0(void* self, int unusedEdx);
void* __fastcall fn_0045f120(void* self, int unusedEdx, const char* name, void* val);
void* __fastcall fn_0045f230(void* self, int unusedEdx, const char* name, void* val);
void* __fastcall fn_005c9c70(void* self, int unusedEdx, const char* name);
void* __fastcall fn_0045f340(void* self, int unusedEdx, char* arg);
}

#define F(o) (*(void**)((char*)self + (o)))
#define VT(o, a) (*(unsigned*)((char*)self + (o)) = (a))

void* __fastcall fn_0045f340(void* self, int unusedEdx, char* arg)
{
    fn_0045ebe0(self, 0);
    VT(0x00, 0x81a32c);
    VT(0x10, 0x81a31c);
    VT(0x14, 0x81a314);
    VT(0x20, 0x81a30c);
    VT(0x24, 0x81a2fc);
    VT(0x44, 0x81a2ec);
    VT(0x64, 0x81a2dc);
    VT(0x84, 0x81a2cc);
    VT(0xa4, 0x81a2bc);
    VT(0xc4, 0x81a2ac);
    F(0x170) = arg;

    fn_0045f120(self, 0, "2D CPU Render", arg);
    void* t = fn_0045f120(self, 0, "3D CPU Total", arg + 0x108);
    t = fn_0045f120(t, 0, "CPU Shadow", arg + 0x160);
    fn_0045f120(t, 0, "computeProxyArrays", arg + 0x1b8);
    fn_0045f120(t, 0, "Sort", arg + 0xb0);
    fn_0045f230(t, 0, "Proxy count", arg + 0x220);
    t = fn_0045f230(t, 0, "Total Triangles", arg + 0x228);
    fn_0045f230(t, 0, "Ambient + Unshadowed", arg + 0x234);
    fn_0045f230(t, 0, "Mark Shadows", arg + 0x22c);
    fn_0045f230(t, 0, "Shadowed Light", arg + 0x230);
    fn_0045f120(self, 0, "SwapBuffer", arg + 0x58);

    void* agg = fn_005c9c70(self, 0, "Aggregation");
    F(0x158) = agg;
    fn_0045f230(agg, 0, "Total Chunks", (void*)0x97288c);
    fn_0045f230(F(0x158), 0, "Aggregated Chunks", (void*)0x972890);
    fn_0045f230(F(0x158), 0, "AggregateChunks", (void*)0x972894);

    void* mem = fn_005c9c70(self, 0, "Memory");
    F(0x15c) = fn_005c9c70(mem, 0, "Tex");
    F(0x160) = fn_005c9c70(mem, 0, "VAR");
    F(0x164) = fn_005c9c70(mem, 0, "Video");

    void* sc = fn_005c9c70(self, 0, "State Changes");
    F(0x168) = fn_005c9c70(sc, 0, "Major");
    F(0x16c) = fn_005c9c70(sc, 0, "Minor");
    return self;
}

// INFERRED: std::map<unsigned, T> hint insert (iterator insert(const_iterator where, const value_type& v)),
// compiled with checked iterators; node layout: left +0, parent +4, right +8, key +0xc, isnil +0x19.
// INFERRED: tree layout: proxy +0, head +0x18, size +0x1c.

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    unsigned key;
    unsigned pad;
    unsigned pad2;
    char color;
    char isnil;
};

struct TreeIter {
    void* proxy;
    TreeNode* node;
};

struct Tree {
    void* proxy;
    unsigned pad[5];
    TreeNode* head;
    unsigned size;
};

extern "C" int __fastcall fn_004af270(void* self, int unusedEdx, int a1, int a2);
extern "C" void __fastcall fn_004ae370(Tree* self, int unusedEdx, TreeIter* ret, int addLeft, TreeNode* where, const unsigned* val);
extern "C" void __fastcall fn_004abf40(TreeIter* self);
extern "C" void __fastcall fn_005b7250(TreeIter* self);
extern "C" bool __fastcall fn_005ecca0(TreeIter* self, int unusedEdx, TreeIter* other);
extern "C" void __cdecl _invalid_parameter_noinfo();

extern "C" TreeIter* __fastcall fn_00592350(Tree* self, int unusedEdx, TreeIter* ret,
                                            void* whereProxy, TreeNode* whereNode, const unsigned* val)
{
    if (self->size == 0) {
        fn_004ae370(self, 0, ret, 1, self->head, val);
        return ret;
    }
    if (!whereProxy || whereProxy != self->proxy)
        _invalid_parameter_noinfo();

    if (whereNode == self->head->left) {
        if (*val < whereNode->key) {
            fn_004ae370(self, 0, ret, 1, whereNode, val);
            return ret;
        }
    } else {
        if (!whereProxy || whereProxy != self->proxy)
            _invalid_parameter_noinfo();
        if (whereNode == self->head) {
            TreeNode* last = self->head->right;
            if (last->key < *val) {
                fn_004ae370(self, 0, ret, 0, last, val);
                return ret;
            }
        } else if (*val < whereNode->key) {
            TreeIter prev = { whereProxy, whereNode };
            fn_004abf40(&prev);
            if (prev.node->key < *val) {
                if (prev.node->right->isnil)
                    fn_004ae370(self, 0, ret, 0, prev.node, val);
                else
                    fn_004ae370(self, 0, ret, 1, whereNode, val);
                return ret;
            }
        } else if (whereNode->key < *val) {
            TreeIter next = { whereProxy, whereNode };
            TreeIter endIt = { self->proxy, self->head };
            fn_005b7250(&next);
            if (fn_005ecca0(&next, 0, &endIt) || *val < next.node->key) {
                if (whereNode->right->isnil)
                    fn_004ae370(self, 0, ret, 0, whereNode, val);
                else
                    fn_004ae370(self, 0, ret, 1, next.node, val);
                return ret;
            }
        }
    }

    TreeIter tmp;
    TreeIter* r = (TreeIter*)(long)fn_004af270(self, 0, (int)&tmp, (int)val);
    ret->proxy = r->proxy;
    ret->node = r->node;
    return ret;
}

#include "CPropGrid.h"

BEGIN_MESSAGE_MAP(CPropGrid, CXTPPropertyGrid)
    ON_WM_CREATE()
    ON_MESSAGE(WM_USER + 101, OnUpdate)
END_MESSAGE_MAP()

int CPropGrid::OnCreate(LPCREATESTRUCT)
{
    if (Default() == -1) return -1;
    SetTheme((XTPPropertyGridPaintTheme)6);
    XTPImageManager()->InternalAddRef();
    SetImageManager(XTPImageManager());
    return 0;
}

#include "util/Sound.h"

namespace RBX {
namespace Soundscape {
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

// 005a4af0: explicit instantiation of the class the body at 005a4af0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Stats::TypedStatsItem<double>;
template boost::shared_ptr<RBX::Stats::TypedStatsItem<double>> RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<double>, boost::function0<double, std::allocator<boost::function_base> >>(boost::function0<double, std::allocator<boost::function_base> >);
