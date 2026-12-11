// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/openrbx/Client/fmod/api/inc
// 007f54b0 RBX::pauseFunction dynamic initializer as its own unit (hand-written: 2008 Pause descriptor registers with NeedTrustedCaller (push 0), not NeedTrustedCaller)
#include "util/Sound.h"
namespace RBX {
	static Reflection::BoundFuncDesc<Soundscape::SoundChannel, void(void), 0> pauseFunction(&Soundscape::SoundChannel::pause, "Pause", Reflection::FunctionDescriptor::NeedTrustedCaller);
}
