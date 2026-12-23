// =============================================================================
// SoundChannel.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/SoundChannel.cpp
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

#include "SoundChannel/SoundChannel.h"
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
