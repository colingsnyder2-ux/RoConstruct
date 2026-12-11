// =============================================================================
// Soundscape.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Soundscape.cpp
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

// INFERRED: sub_005bc6c0 (placeholder name for 005bc6c0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"
#include "SoundChannel/SoundChannel.h"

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
