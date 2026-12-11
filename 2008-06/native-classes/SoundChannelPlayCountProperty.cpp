// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/openrbx/Client/fmod/api/inc
// Soundscape::playCountProperty 00977010: PropDescriptor<SoundChannel, int> "PlayCount" / "Data", getter 005b65a0, setter
// 005bda10, flags 4 (STREAMING); constructed by the static initializer at 007f5370 (ctor 005bbb70) and read by
// SoundChannel::play/stop/setPlayCount through raisePropertyChanged. External linkage: SoundChannel.cpp declares it extern.
#include "util/Sound.h"

namespace RBX
{
	namespace Soundscape
	{
		Reflection::PropDescriptor<SoundChannel, int> playCountProperty("PlayCount", "Data", &SoundChannel::getPlayCount, &SoundChannel::setPlayCount, Reflection::PropertyDescriptor::STREAMING);
	}
}
