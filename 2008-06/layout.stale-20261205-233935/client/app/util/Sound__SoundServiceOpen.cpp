// =============================================================================
// Sound__SoundServiceOpen.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Sound__SoundServiceOpen.cpp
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
#include "SoundChannel/SoundChannel.h"
#include "util/StandardOut.h"
#include "v8datamodel/GameSettings.h"
#include <stdexcept>

namespace RBX
{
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
