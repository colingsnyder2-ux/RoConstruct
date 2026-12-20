// =============================================================================
// Sound__AutoRecover_005b87a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/DebugSettings_singleton.cpp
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

#include <string.h>
#include <boost/shared_ptr.hpp>
#include "v8datamodel/DebugSettings.h"
#include "v8tree/Instance.h"
#include "util/Object.h"
#include "util/StandardOut.h"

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
