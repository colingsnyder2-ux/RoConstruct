// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/openrbx/Client/fmod/api/inc /I{headers}/../../../tools/openrbx/Client/fmod/api/inc
#include "util/Sound.h"
#include <G3D/System.h>
#include <fmod.hpp>
#include <stdlib.h>

namespace RBX {
namespace Soundscape {

void logFmodResult(FMOD_RESULT result);   // 005b87a0 (non-throwing check)

// 005b6590 (ICF-folded with Player::getCharacter: mov eax, [ecx+0x170]; ret): AmbientReverb getter
ReverbType SoundService::getAmbientReverb() const
{
	return ambientReverb;
}

// dedup: SoundService::updateAmbientReverb defined in client_app_util_UtilMiscB.cpp.obj
}
}
