// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/openrbx/Client/fmod/api/inc
// Soundscape::loopedProperty 00977118: PropDescriptor<SoundChannel, bool> "Looped" / "Behavior", getter 005b69d0, setter
// 005bd4b0, flags 5 (STANDARD); static initializer 007f53b0 (ctor 005bbc20). External linkage: SoundChannel.cpp declares it extern.
#include "util/Sound.h"

namespace RBX
{
	namespace Soundscape
	{
		Reflection::PropDescriptor<SoundChannel, bool> loopedProperty("Looped", "Behavior", &SoundChannel::getLooped, &SoundChannel::setLooped, Reflection::PropertyDescriptor::STANDARD);
	}
}
