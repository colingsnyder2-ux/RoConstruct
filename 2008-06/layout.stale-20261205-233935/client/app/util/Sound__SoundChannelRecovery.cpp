// =============================================================================
// Sound__SoundChannelRecovery.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Sound__SoundChannelRecovery.cpp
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

#include "SoundChannel/SoundChannel.h"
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
